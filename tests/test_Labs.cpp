#include "handbook/StudyGuide.hpp"
#include <set>
#include "fluids/Flow.hpp"
#include "gravity/Orbit.hpp"
#include "handbook/TopicRegistry.hpp"
#include "thermal/IdealGas.hpp"
#include <gtest/gtest.h>
using namespace majorana;

TEST(Gravity, InverseSquare) {
    using namespace gravity;
    Body a{2, {}, {}}, b{3, {2, 0}, {}};
    EXPECT_DOUBLE_EQ(force(a, b).x, 1.5 * G);
    EXPECT_EQ(force(a, b), -force(b, a));
    b.position.x = 4;
    EXPECT_DOUBLE_EQ(force(a, b).x, 0.375 * G);
}
TEST(Gravity, EarthOrbit) {
    using namespace gravity;
    double mu = 3.986004418e14;
    EXPECT_NEAR(circularSpeed(mu, 6371000), 7910, 1);
    EXPECT_NEAR(escapeSpeed(mu, 6371000), 11186, 1);
    EXPECT_NEAR(period(mu, 42164000), 86164, 2);
    EXPECT_DOUBLE_EQ(visViva(1, 0.5, 1), std::sqrt(3.));
}
TEST(Gravity, KeplerEllipseReturnsAfterPeriod) {
    using namespace gravity;
    std::vector<Body> pair = {{0.5, {-0.25, 0}, {0, -std::sqrt(3.) / 2}},
                              {0.5, {0.25, 0}, {0, std::sqrt(3.) / 2}}};
    auto initial = pair;
    for (int i = 1; i <= 20000; i++) {
        step(pair, period(1, 1) / 20000, 1);
        if (i == 10000)
            EXPECT_NEAR(pair[0].position.distanceTo(pair[1].position), 1.5, 1e-5);
    }
    EXPECT_LT(pair[0].position.distanceTo(initial[0].position), 1e-5);
}
TEST(Gravity, ThreeBodyInvariants) {
    using namespace gravity;
    std::vector<Body> b = {{1, {}, {0, -0.01}}, {0.02, {1, 0}, {0, 1}}, {0.02, {-3, 0}, {0, -0.5}}};
    double e = energy(b, 1);
    for (int i = 0; i < 5000; i++)
        step(b, 0.001, 1);
    Vec2 p{};
    double angular = 0;
    for (auto body : b) {
        p += body.velocity * body.mass;
        angular += body.mass * body.position.cross(body.velocity);
    }
    EXPECT_LT(p.magnitude(), 1e-12);
    EXPECT_NEAR(angular, 0.05, 1e-12);
    EXPECT_NEAR(energy(b, 1), e, 1e-8);
}
TEST(Gravity, RejectsSingularities) {
    using namespace gravity;
    std::vector<Body> pair = {{1, {}, {}}, {1, {}, {}}};
    EXPECT_THROW(step(pair, 1), std::domain_error);
    EXPECT_THROW(visViva(1, 3, 1), std::domain_error);
}
using namespace thermal;
TEST(Gas, IsothermalExpansion) {
    IdealGas gas(2);
    auto b = gas.process({300, 1}, Process::Isothermal, 2);
    EXPECT_DOUBLE_EQ(b.work, 600 * R * std::log(2));
    EXPECT_DOUBLE_EQ(b.work, b.heat);
    EXPECT_NEAR(b.entropy, b.heat / 300, 1e-12);
}
TEST(Gas, AdiabaticCompression) {
    auto b = IdealGas(1).process({300, 1}, Process::Adiabatic, 0.125);
    EXPECT_NEAR(b.finalState.temperature, 1200, 1e-9);
    EXPECT_NEAR(b.entropy, 0, 1e-12);
    EXPECT_DOUBLE_EQ(b.heat, 0);
    EXPECT_LT(b.work, 0);
}
TEST(Gas, HeatCapacities) {
    IdealGas gas(1);
    State a{300, 0.1};
    auto p = gas.process(a, Process::Isobaric, 2);
    auto v = gas.process(a, Process::Isochoric, 2);
    EXPECT_DOUBLE_EQ(gas.pressure(p.finalState), gas.pressure(a));
    EXPECT_DOUBLE_EQ(v.work, 0);
    EXPECT_NEAR(p.heat - v.heat, 300 * R, 1e-9);
    EXPECT_THROW(gas.process(a, Process::Isothermal, 0), std::domain_error);
}
TEST(Flow, Venturi) {
    using namespace fluids;
    double q = std::numbers::pi;
    EXPECT_DOUBLE_EQ(speed(q, {0.5, 0}), 4);
    EXPECT_DOUBLE_EQ(bernoulli(1000, q, {1, 0}, {0.5, 0}, 100000), 92500);
    EXPECT_NEAR(bernoulli(1000, 0, {1, 1}, {1, 0}, 0), 9806.65, 1e-8);
}
TEST(Flow, Viscosity) {
    using namespace fluids;
    EXPECT_DOUBLE_EQ(reynolds(1000, -0.1, 0.01, 0.001), 1000);
    EXPECT_DOUBLE_EQ(poiseuille(1, 2, 1, 1), 2 * std::numbers::pi);
    EXPECT_THROW(speed(1, {0, 0}), std::domain_error);
    EXPECT_THROW(reynolds(1, 1, 1, 0), std::domain_error);
}
TEST(Handbook, LabTopics) {
    handbook::TopicRegistry registry;
    for (auto id : {"gravity", "kepler", "nbody", "ideal_gas", "entropy", "venturi", "viscosity"}) {
        auto t = registry.find(id);
        ASSERT_NE(t, nullptr);
        EXPECT_FALSE(t->formulas.empty());
        EXPECT_FALSE(t->demo_binary.empty());
    }
}

TEST(Handbook, EveryDemoHasAStudyGuide) {
    handbook::TopicRegistry registry;
    std::set<std::string_view> binaries;
    for (const auto& chapter : registry.chapters()) {
        for (const auto& topic : chapter.topics) {
            if (topic.demo_binary.empty()) continue;
            auto guide = study::find(topic.demo_binary);
            ASSERT_NE(guide, nullptr) << topic.id;
            binaries.insert(guide->binary);
            EXPECT_FALSE(guide->equation.empty());
            EXPECT_FALSE(guide->explanation.empty());
            EXPECT_FALSE(guide->experiment.empty());
            for (const auto& row : guide->parameters) {
                EXPECT_FALSE(row.symbol.empty());
                EXPECT_FALSE(row.meaning.empty());
                EXPECT_FALSE(row.unit.empty());
            }
        }
    }
    EXPECT_EQ(binaries.size(), std::size(study::all));
}

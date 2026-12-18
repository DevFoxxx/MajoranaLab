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
        if (i == 10000) {
            EXPECT_NEAR(pair[0].position.distanceTo(pair[1].position), 1.5, 1e-5);
        }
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

TEST(Handbook, FamousExperimentsHaveDedicatedPages) {
    handbook::TopicRegistry book;
    const auto results = book.search("EXTRA");
    EXPECT_EQ(results, book.search("famous experiments"));
    std::set<std::string> ids;
    for (const auto& ch : book.chapters()) {
        if (!ch.extra)
            continue;
        for (const auto& t : ch.topics) {
            EXPECT_NE(std::find(results.begin(), results.end(), &t), results.end());
            EXPECT_EQ(t.demo_binary, "demos/Labs/" + t.id + "_demo");
            auto guide = study::forTopic(t.demo_binary, t.id);
            ASSERT_NE(guide, nullptr);
            EXPECT_EQ(guide->binary, t.id + "_demo");
            ids.insert(t.id);
        }
    }
    EXPECT_EQ(ids, (std::set<std::string>{"young", "foucault", "rutherford", "stern_gerlach"}));
    EXPECT_EQ(ids.size(), results.size());
    ASSERT_NE(book.find("young"), nullptr);
    ASSERT_NE(book.find("interference"), nullptr);
    EXPECT_NE(book.find("young")->demo_binary, book.find("interference")->demo_binary);
}

TEST(Handbook, EveryDemoHasAStudyGuide) {
    handbook::TopicRegistry registry;
    std::set<std::string_view> binaries;
    for (const auto& chapter : registry.chapters()) {
        for (const auto& topic : chapter.topics) {
            if (topic.demo_binary.empty())
                continue;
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

TEST(Gravity, EllipseAtApsidesAndCircularLimit) {
    using namespace gravity;
    double periodSeconds = period(1, 2);
    EXPECT_NEAR(keplerPosition(1, 2, .75, 0).x, .5, 1e-12);
    EXPECT_NEAR(keplerPosition(1, 2, .75, periodSeconds / 2).x, -3.5, 1e-12);
    EXPECT_NEAR(keplerPosition(1, 2, 0, -periodSeconds / 4).y, -2, 1e-12);
    EXPECT_THROW(keplerPosition(1, 2, 1, 0), std::domain_error);
}
TEST(Gravity, VerletConvergenceAndAngularMomentum) {
    using namespace gravity;
    auto error = [](int n) {
        const double h = period(1, 1) / n;
        std::vector<Body> pair = {{.5, {-.25, 0}, {0, -std::sqrt(3.) / 2}},
                                  {.5, {.25, 0}, {0, std::sqrt(3.) / 2}}};
        const double L = angularMomentum(pair);
        for (int i = 0; i < n; ++i)
            step(pair, h, 1);
        EXPECT_NEAR(angularMomentum(pair), L, 1e-13);
        return (pair[1].position - pair[0].position).distanceTo(keplerPosition(1, 1, .5, n * h));
    };
    EXPECT_NEAR(error(512) / error(1024), 4, .05);
}
TEST(Thermal, FreeExpansionAndReversiblePathShareEndStates) {
    using namespace thermal;
    IdealGas gas(1, 1.5 * R);
    State a{300, .025};
    auto isolated = gas.freeExpansion(a, 2);
    auto reversible = gas.process(a, Process::Isothermal, 2);
    EXPECT_EQ(isolated.work, 0);
    EXPECT_EQ(isolated.heat, 0);
    EXPECT_DOUBLE_EQ(isolated.entropy, R * std::log(2.));
    EXPECT_DOUBLE_EQ(isolated.entropy, reversible.entropy);
    EXPECT_GT(reversible.work, 0);
    EXPECT_THROW(gas.freeExpansion(a, .5), std::domain_error);
}
TEST(Thermal, WorkQuadratureConvergesForCompressionAndExpansion) {
    using namespace thermal;
    IdealGas gas(2, 2.5 * R);
    State a{350, .02};
    for (auto path : {Process::Isothermal, Process::Adiabatic}) {
        for (double ratio : {.5, 2.}) {
            double exact = gas.process(a, path, ratio).work;
            auto error = [&](int n) { return gas.trapezoidalWork(a, path, ratio, n) - exact; };
            EXPECT_NEAR(error(32) / error(64), 4, .01);
        }
    }
    EXPECT_THROW(gas.trapezoidalWork(a, Process::Isobaric, 2, 0), std::domain_error);
}
TEST(Flow, NoSlipFluxAndRadiusScaling) {
    using namespace fluids;
    const double q = poiseuille(50, .002, 1, .001);
    EXPECT_EQ(pipeVelocity(50, .002, 1, .001, .002), 0);
    EXPECT_NEAR(pipeVelocity(50, .002, 1, .001, 0), 2 * speed(q, {.002, 0}), 1e-14);
    EXPECT_DOUBLE_EQ(poiseuille(50, .004, 1, .001), 16 * q);
    auto error = [&](int n) { return integratedFlow(50, .002, 1, .001, n) / q - 1; };
    EXPECT_NEAR(error(16) / error(32), 4, 1e-9);
    EXPECT_THROW(pipeVelocity(50, .002, 1, .001, .003), std::domain_error);
    EXPECT_THROW(integratedFlow(50, .002, 1, .001, 0), std::domain_error);
}

TEST(Handbook, AllLessonsAreReachableAndCrossReferenced) {
    handbook::TopicRegistry book;
    std::set<std::string> ids;
    for (const auto& chapter : book.chapters()) {
        ASSERT_FALSE(chapter.topics.empty());
        for (const auto& t : chapter.topics) {
            SCOPED_TRACE(t.id);
            EXPECT_TRUE(ids.insert(t.id).second);
            EXPECT_EQ(book.find(t.id), &t);
            EXPECT_FALSE(t.example.empty());
            EXPECT_FALSE(t.reference.empty());
            EXPECT_FALSE(t.summary.empty());
            EXPECT_FALSE(t.formulas.empty());
            EXPECT_NE(study::find(t.demo_binary), nullptr);
            EXPECT_FALSE(t.related.empty());
            for (auto& related : t.related) {
                EXPECT_NE(t.id, related);
                EXPECT_NE(book.find(related), nullptr) << related;
            }
            for (const auto& formula : t.formulas) {
                EXPECT_FALSE(formula.name.empty());
                EXPECT_FALSE(formula.expression.empty());
                EXPECT_FALSE(formula.units.empty());
                EXPECT_FALSE(formula.derivation.empty());
            }
        }
    }
    EXPECT_EQ(book.search("").size(), ids.size());
    ASSERT_EQ(book.search("SCHRODINGER").size(), 1u);
    EXPECT_EQ(book.search("SCHRODINGER").front()->id, "schrodinger");
    EXPECT_TRUE(book.search("nonexistent topic").empty());
}

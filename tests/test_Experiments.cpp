#include "dynamics/Foucault.hpp"
#include "modern/Relativity.hpp"
#include "modern/Rutherford.hpp"
#include "modern/SternGerlach.hpp"
#include "optics/Light.hpp"
#include <gtest/gtest.h>
#include <limits>

using namespace majorana;
using namespace majorana::modern;
using dynamics::FoucaultPendulum;
using std::numbers::pi;

TEST(Young, ShuttersRetainTheSameIntensityReference) {
    auto centre = [](optics::SlitIllumination light) {
        return optics::slitIntensity(500e-9, 50e-6, 0, 5e-6, light);
    };
    EXPECT_DOUBLE_EQ(centre({}), 1);
    EXPECT_DOUBLE_EQ(centre({true, false}), .25);
    EXPECT_DOUBLE_EQ(centre({false, true}), .25);
    EXPECT_DOUBLE_EQ(centre({false, false}), 0);
    EXPECT_DOUBLE_EQ(centre({true, true, false, pi}), .5);
    EXPECT_NEAR(centre({true, true, true, pi}), 0, 1e-30);
    EXPECT_THROW(centre({true, true, true, std::numeric_limits<double>::quiet_NaN()}),
                 std::domain_error);
}

TEST(Young, PhaseShiftAndIncoherentAverage) {
    const double angle = std::asin(.005); // Half a wavelength of path difference.
    const auto intensity = [&](double phase, bool coherent = true) {
        return optics::slitIntensity(500e-9, 50e-6, angle, 25e-6, {true, true, coherent, phase});
    };
    EXPECT_NEAR(intensity(0), 0, 1e-28);
    EXPECT_NEAR(intensity(pi), 8 / (pi * pi), 1e-14);
    double average = 0;
    for (int i = 0; i < 32; ++i)
        average += intensity(2 * pi * i / 32) / 32;
    EXPECT_NEAR(intensity(0, false), average, 1e-14);
}

TEST(Foucault, LatitudeAndPeriod) {
    const FoucaultPendulum equator(67, 0, 2), pole(67, pi / 2, 2), paris(67, 48.86 * pi / 180, 2);
    EXPECT_DOUBLE_EQ(equator.precessionRate(), 0);
    EXPECT_NEAR(equator.swingPeriod(), 16.42036, 1e-5);
    EXPECT_NEAR(equator.position(equator.swingPeriod() / 2).x, -2, 1e-12);
    EXPECT_NEAR(pole.precessionRate() * FoucaultPendulum::siderealDay, -2 * pi, 1e-14);
    EXPECT_NEAR(paris.precessionRate() * 3600 * 180 / pi, -11.32749, 1e-5);
    EXPECT_THROW(FoucaultPendulum(10, pi, .2), std::domain_error);
    EXPECT_THROW(FoucaultPendulum(10, 0, 2), std::domain_error);
    EXPECT_THROW(FoucaultPendulum(0, 0, 0), std::domain_error);
}

TEST(Foucault, ReleaseFromRestAndMirroredHemispheres) {
    const FoucaultPendulum north(30, pi / 3, 1), south(30, -pi / 3, 1);
    EXPECT_EQ(north.position(0), Vec2(1, 0));
    EXPECT_LT((north.position(.001) - north.position(-.001)).magnitude() / .002, 1e-10);
    for (double t : {3., 3600., 86400.}) {
        EXPECT_DOUBLE_EQ(north.position(t).x, south.position(t).x);
        EXPECT_DOUBLE_EQ(north.position(t).y, -south.position(t).y);
        EXPECT_LE(north.position(t).magnitude(), 1);
    }
    const auto turn = north.position(north.swingPeriod());
    EXPECT_NEAR(turn.angle(), north.precessionRate() * north.swingPeriod(), 1e-14);
}

TEST(Rutherford, GoldAndHeadOnLimit) {
    const RutherfordOrbit gold(79, 5e6 * electronVolt, 30e-15), direct(79, 5e6 * electronVolt, 0);
    EXPECT_NEAR(gold.deflection() * 180 / pi, 74.352, .001);
    EXPECT_NEAR(gold.closestApproach() * 1e15, 60.40284, .0001);
    EXPECT_DOUBLE_EQ(direct.deflection(), pi);
    EXPECT_NEAR(direct.closestApproach() * 1e15, 45.50288, .0001);
    EXPECT_EQ(direct.atTime(0).velocity, Vec2::zero());
    EXPECT_LT(direct.atTime(0).position.x, 0);
    EXPECT_THROW(RutherfordOrbit(0, 1, 1), std::domain_error);
    EXPECT_THROW(RutherfordOrbit(79, 0, 1), std::domain_error);
    EXPECT_THROW(gold.anomalyAtRadius(10e-15), std::domain_error);
    EXPECT_NEAR(gold.atAnomaly(gold.anomalyAtRadius(200e-15)).position.magnitude() * 1e15, 200,
                1e-12);
    EXPECT_THROW(gold.atTime(std::numeric_limits<double>::infinity()), std::domain_error);
    EXPECT_THROW(gold.atAnomaly(std::numeric_limits<double>::quiet_NaN()), std::domain_error);
    EXPECT_THROW(gold.atAnomaly(1000), std::overflow_error);
}

TEST(Rutherford, TimeInversionAsymptotesAndConservation) {
    constexpr double E = 5e6 * electronVolt, m = RutherfordOrbit::alphaMass;
    for (double b : {-80e-15, 0., 30e-15}) {
        const RutherfordOrbit orbit(79, E, b);
        EXPECT_NEAR(orbit.atAnomaly(-20).position.y, b, 1e-21);
        EXPECT_NEAR(std::abs(orbit.atAnomaly(20).velocity.angle()), std::abs(orbit.deflection()),
                    1e-12);
        for (double u : {-3., -1., 0., .5, 2.}) {
            auto [r, v, t] = orbit.atAnomaly(u);
            EXPECT_LT((orbit.atTime(t).position - r).magnitude(), 1e-26);
            const double potential =
                em::k * 2 * 79 * em::elementaryCharge * em::elementaryCharge / r.magnitude();
            EXPECT_NEAR((.5 * m * v.magnitudeSquared() + potential) / E, 1, 1e-13);
            EXPECT_NEAR(r.cross(v) / std::sqrt(2 * E / m), -b, 1e-26);
        }
    }
}

TEST(SternGerlach, AnIntermediateMeasurementChangesTheFinalState) {
    auto bypass = sternGerlach(pi / 2, SpinFilter::Bypass);
    EXPECT_DOUBLE_EQ(bypass.positive, 1);
    auto both = sternGerlach(pi / 2, SpinFilter::Both);
    EXPECT_NEAR(both.positive, .5, 1e-14);
    EXPECT_NEAR(both.negative, .5, 1e-14);
    auto selected = sternGerlach(pi / 2, SpinFilter::Plus);
    EXPECT_NEAR(selected.positive, .25, 1e-14);
    EXPECT_NEAR(selected.negative, .25, 1e-14);
    EXPECT_NEAR(selected.blocked, .5, 1e-14);
    EXPECT_EQ(sternGerlach(0, SpinFilter::Minus).blocked, 1);
    EXPECT_EQ(sternGerlach(pi, SpinFilter::Minus).positive, 1);
    EXPECT_THROW(sternGerlach(-.1, SpinFilter::Both), std::domain_error);
}

TEST(SternGerlach, BranchesAddAndTotalProbabilityIsOne) {
    for (int i = 0; i <= 36; ++i) {
        const double theta = (i / 36.) * pi;
        auto both = sternGerlach(theta, SpinFilter::Both);
        auto plus = sternGerlach(theta, SpinFilter::Plus);
        auto minus = sternGerlach(theta, SpinFilter::Minus);
        EXPECT_NEAR(both.negative, .5 * std::pow(std::sin(theta), 2), 1e-14);
        EXPECT_NEAR(both.positive, plus.positive + minus.positive, 1e-14);
        for (auto out : {plus, minus, both})
            EXPECT_NEAR(out.positive + out.negative + out.blocked, 1, 1e-14);
    }
}

#include "electromagnetism/YeeWave.hpp"
#include "electromagnetism/Fields.hpp"
#include "optics/Light.hpp"
#include <gtest/gtest.h>
using namespace majorana;

TEST(Electrostatics, PointSourceSI) {
    auto e = em::electricField(1e-9, {1, 0});
    EXPECT_NEAR(e.x, 8.98755, 1e-5);
    EXPECT_EQ(e.y, 0);
    EXPECT_DOUBLE_EQ(em::electricField(-1e-9, {2, 0}).x, -e.x / 4);
}
TEST(Electrostatics, FieldIsNegativePotentialGradient) {
    double h = 1e-5;
    auto v = [](double x) { return em::potential(1e-9, {x, 1}); };
    EXPECT_NEAR((v(1 - h) - v(1 + h)) / (2 * h), em::electricField(1e-9, {1, 1}).x, 1e-8);
}
TEST(Electrostatics, DipoleMidpoint) {
    EXPECT_EQ(em::potential(1, {1, 0}) + em::potential(-1, {-1, 0}), 0);
    EXPECT_GT((em::electricField(1, {1, 0}) + em::electricField(-1, {-1, 0})).x, 0);
}
TEST(Magnetostatics, RightHandRule) {
    auto b = em::wireField(1, {0.1, 0});
    EXPECT_NEAR(b.y, 2e-6, 1e-14);
    EXPECT_EQ(b.x, 0);
    EXPECT_EQ(em::wireField(-1, {0.1, 0}), -b);
    EXPECT_NEAR(em::wireField(1, {0, 0.2}).x, -b.y / 2, 1e-15);
}
TEST(Fields, SingularSources) {
    EXPECT_THROW(em::wireField(1, {}), std::domain_error);
    EXPECT_THROW(em::electricField(1, {}), std::domain_error);
    EXPECT_THROW(em::potential(1, {}), std::domain_error);
}
TEST(Maxwell, FluxAndCirculation) {
    double r = 2;
    EXPECT_NEAR(4 * em::pi * r * r * em::electricField(1e-9, {r, 0}).x, em::electricFlux(1e-9),
                1e-12);
    EXPECT_NEAR(2 * em::pi * r * em::wireField(3, {r, 0}).y, em::magneticCirculation(3, 0), 1e-18);
    EXPECT_NEAR(em::magneticCirculation(0, 3 / em::epsilon0), em::magneticCirculation(3, 0), 1e-18);
    EXPECT_EQ(em::inducedEmf(-.5), .5);
}
TEST(Maxwell, PropagationAndPower) {
    for (int sign : {-1, 1}) {
        em::PlaneWave w(50, 300e6, sign);
        EXPECT_NEAR(w.wavelength(), .999308193, 1e-9);
        EXPECT_NEAR(w.electric(sign * em::c * 1e-9, 1e-9), 50, 1e-10);
        EXPECT_NEAR(w.electric(0, 1 / (4 * w.frequency)), 0, 1e-12);
        EXPECT_NEAR(w.magnetic(0, 0) * em::c, sign * 50, 1e-12);
        EXPECT_NEAR(w.meanIntensity(), 3.318, 0.001);
    }
}
TEST(Maxwell, DifferentialCurlLaws) {
    for (int sign : {1, -1}) {
        em::PlaneWave w(1, em::c, sign);
        double h = 1e-5, dt = h / em::c, x = .25;
        double dEdx = (w.electric(x + h, 0) - w.electric(x - h, 0)) / (2 * h);
        double dBdt = (w.magnetic(x, dt) - w.magnetic(x, -dt)) / (2 * dt);
        double dBdx = (w.magnetic(x + h, 0) - w.magnetic(x - h, 0)) / (2 * h);
        double dEdt = (w.electric(x, dt) - w.electric(x, -dt)) / (2 * dt);
        EXPECT_NEAR(dEdx, -dBdt, 1e-8);
        EXPECT_NEAR(-dBdx, em::mu0 * em::epsilon0 * dEdt, 1e-16);
    }
}
TEST(Maxwell, InvalidWave) {
    EXPECT_THROW(em::PlaneWave(1, 0), std::domain_error);
    EXPECT_THROW(em::PlaneWave(1, 1, 0), std::domain_error);
}
TEST(Optics, SnellAndReversibility) {
    auto out = optics::refraction(1, 1.5, em::pi / 6);
    ASSERT_TRUE(out);
    EXPECT_NEAR(std::sin(*out), 1. / 3, 1e-12);
    auto back = optics::refraction(1.5, 1, *out);
    ASSERT_TRUE(back);
    EXPECT_NEAR(*back, em::pi / 6, 1e-12);
}
TEST(Optics, TotalInternalReflection) {
    EXPECT_FALSE(optics::criticalAngle(1, 1.5));
    auto angle = optics::criticalAngle(1.5, 1);
    ASSERT_TRUE(angle);
    EXPECT_NEAR(*angle * 180 / em::pi, 41.8103, .0001);
    EXPECT_FALSE(optics::refraction(1.5, 1, em::pi / 4));
    EXPECT_TRUE(optics::refraction(1.5, 1, *angle - 1e-6));
}
TEST(Optics, InterferenceExtrema) {
    double l = 500e-9, d = 25e-6;
    EXPECT_DOUBLE_EQ(optics::doubleSlit(l, d, 0), 1);
    EXPECT_NEAR(optics::doubleSlit(l, d, std::asin(l / (2 * d))), 0, 1e-15);
    EXPECT_NEAR(optics::doubleSlit(l, d, std::asin(-l / d)), 1, 1e-15);
}
TEST(Optics, InvalidInputs) {
    EXPECT_THROW(optics::refraction(0, 1, 0), std::domain_error);
    EXPECT_THROW(optics::refraction(1, 1, 2), std::domain_error);
    EXPECT_THROW(optics::doubleSlit(0, 1, 0), std::domain_error);
}

TEST(Maxwell, YeeWaveConvergesInBothDirections) {
    for (int sign : {-1, 1}) {
        em::PlaneWave reference(1, 3e8, sign);
        auto error = [&](int cells, double courant) {
            em::YeeWave grid(reference, cells, courant);
            for (int i = 0; i < cells; ++i)
                grid.step();
            double square = 0;
            for (int j = 0; j < cells; ++j) {
                double expected = reference.electric(j * grid.spacing(), cells * grid.stepTime());
                square += std::pow(grid.electric()[j] - expected, 2);
            }
            return std::sqrt(square / cells);
        };
        EXPECT_NEAR(error(32, .5) / error(64, .5), 4, .05);
        EXPECT_LT(error(50, 1), 1e-12);
        EXPECT_THROW(em::YeeWave(reference, 2), std::domain_error);
        EXPECT_THROW(em::YeeWave(reference, 20, 1.01), std::domain_error);
    }
}
TEST(Optics, FresnelLimitsAndBrewsterAngle) {
    using namespace optics;
    EXPECT_NEAR(fresnel(1, 1.5, 0).unpolarized(), .04, 1e-14);
    EXPECT_NEAR(fresnel(1, 1.5, std::atan(1.5)).p, 0, 1e-25);
    EXPECT_EQ(fresnel(1.5, 1, std::numbers::pi / 4).unpolarized(), 1);
    EXPECT_EQ(fresnel(1, 1, halfPi).unpolarized(), 0);
}
TEST(Optics, DiffractionEnvelopeRemovesFringeOrder) {
    using namespace optics;
    double a = std::asin(.05);
    EXPECT_NEAR(doubleSlit(500e-9, 20e-6, a), 1, 1e-14);
    EXPECT_NEAR(doubleSlit(500e-9, 20e-6, a, 10e-6), 0, 1e-25);
    EXPECT_THROW(doubleSlit(1, 1, 0, 2), std::domain_error);
}

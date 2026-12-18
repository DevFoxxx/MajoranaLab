// =============================================================
//  MajoranaLab :: tests/test_PlaneMotion.cpp
//
//  Unit tests for core/kinematics/PlaneMotion.hpp
//  Every formula in the handbook chapter has a test here.
// =============================================================

#include <gtest/gtest.h>
#include <cmath>
#include "core/kinematics/PlaneMotion.hpp"
#include "core/kinematics/Particle.hpp"
#include "core/kinematics/Integrator.hpp"

using namespace majorana;
const double EPS = 1e-9;
const double EPS_SIM = 2e-3; // tolerance for numerical integration

// ─────────────────────────────────────────────────────────────
//  URM
// ─────────────────────────────────────────────────────────────
TEST(URM, PositionAtTime) {
    Vec2 r0{0.0, 0.0};
    Vec2 v0{3.0, 4.0};
    Vec2 r = urm::position(r0, v0, 2.0);
    EXPECT_NEAR(r.x, 6.0, EPS);
    EXPECT_NEAR(r.y, 8.0, EPS);
}

TEST(URM, TimeToReachX) {
    double t = urm::timeToReachX(0.0, 5.0, 20.0);
    EXPECT_NEAR(t, 4.0, EPS);
}

// ─────────────────────────────────────────────────────────────
//  UAM
// ─────────────────────────────────────────────────────────────
TEST(UAM, VelocityAtTime) {
    Vec2 v0{0.0, 0.0};
    Vec2 a{2.0, 0.0};
    Vec2 v = uam::velocity(v0, a, 3.0);
    EXPECT_NEAR(v.x, 6.0, EPS);
    EXPECT_NEAR(v.y, 0.0, EPS);
}

TEST(UAM, PositionAtTime) {
    Vec2 r0{0.0, 0.0};
    Vec2 v0{0.0, 0.0};
    Vec2 a{0.0, -9.81};
    Vec2 r = uam::position(r0, v0, a, 2.0);
    EXPECT_NEAR(r.x, 0.0, EPS);
    EXPECT_NEAR(r.y, -0.5 * 9.81 * 4.0, EPS);  // free fall
}

TEST(UAM, SpeedSquared) {
    // v² = v₀² + 2·a·Δx
    double v2 = uam::speedSquared(0.0, 9.81, 10.0);
    EXPECT_NEAR(v2, 2.0 * 9.81 * 10.0, EPS);
}

// ─────────────────────────────────────────────────────────────
//  Projectile Motion
// ─────────────────────────────────────────────────────────────
TEST(Projectile, FlightTime) {
    // v₀=20 m/s, θ=45°
    double v0 = 20.0;
    double theta = std::numbers::pi / 4.0;
    double T = projectile::flightTime(v0, theta);
    double expected = 2.0 * v0 * std::sin(theta) / 9.81;
    EXPECT_NEAR(T, expected, EPS);
}

TEST(Projectile, Range45Degrees) {
    // Maximum range at 45°: R = v₀²/g
    double v0 = 20.0;
    double theta = std::numbers::pi / 4.0;
    double R = projectile::range(v0, theta);
    EXPECT_NEAR(R, v0 * v0 / 9.81, 1e-6);
}

TEST(Projectile, MaxHeight) {
    double v0 = 20.0;
    double theta = std::numbers::pi / 2.0; // 90° → max height
    double H = projectile::maxHeight(v0, theta);
    EXPECT_NEAR(H, v0 * v0 / (2.0 * 9.81), EPS);
}

TEST(Projectile, LandsAtSameHeight) {
    // y(T) should be 0 when launched from y=0
    double v0 = 15.0;
    double theta = std::numbers::pi / 6.0; // 30°
    double T = projectile::flightTime(v0, theta);
    Vec2 r = projectile::position({0,0}, v0, theta, T);
    EXPECT_NEAR(r.y, 0.0, 1e-9);
}

TEST(Projectile, OptimalAngleIs45) {
    EXPECT_NEAR(projectile::optimalAngle(),
                std::numbers::pi / 4.0, EPS);
}

TEST(Projectile, RangeSymmetry) {
    // R(θ) == R(90° - θ)
    double v0 = 25.0;
    double theta = std::numbers::pi / 6.0;        // 30°
    double theta2 = std::numbers::pi / 2.0 - theta; // 60°
    EXPECT_NEAR(projectile::range(v0, theta),
                projectile::range(v0, theta2), 1e-9);
}

// ─────────────────────────────────────────────────────────────
//  Uniform Circular Motion
// ─────────────────────────────────────────────────────────────
TEST(UCM, SpeedIsConstant) {
    double R = 5.0, omega = 2.0;
    double s = ucm::speed(R, omega);
    // Verify at multiple time steps
    for (double t : {0.0, 0.5, 1.0, 2.3}) {
        Vec2 v = ucm::velocity(R, omega, 0.0, t);
        EXPECT_NEAR(v.magnitude(), s, EPS);
    }
}

TEST(UCM, AccelerationPointsToCenter) {
    double R = 3.0, omega = 1.5;
    for (double t : {0.0, 0.7, 1.4, 2.1}) {
        Vec2 r = ucm::position(R, omega, 0.0, t);
        Vec2 a = ucm::acceleration(R, omega, 0.0, t);
        // a should be antiparallel to r (toward center)
        Vec2 r_norm = r.normalized();
        Vec2 a_norm = a.normalized();
        EXPECT_NEAR(r_norm.dot(a_norm), -1.0, 1e-9);
    }
}

TEST(UCM, CentripetalAccMagnitude) {
    double R = 4.0, omega = 3.0;
    double expected = omega * omega * R;
    EXPECT_NEAR(ucm::centripetalAcc(R, omega), expected, EPS);
}

TEST(UCM, PeriodAndFrequency) {
    double omega = 2.0 * std::numbers::pi; // 1 Hz
    EXPECT_NEAR(ucm::period(omega), 1.0, EPS);
    EXPECT_NEAR(ucm::frequency(omega), 1.0, EPS);
}

TEST(UCM, VelocityPerpendicularToPosition) {
    double R = 5.0, omega = 1.0;
    for (double t : {0.0, 0.3, 1.0, 2.5}) {
        Vec2 r = ucm::position(R, omega, 0.0, t);
        Vec2 v = ucm::velocity(R, omega, 0.0, t);
        EXPECT_NEAR(r.dot(v), 0.0, 1e-9);
    }
}

// ─────────────────────────────────────────────────────────────
//  UACM
// ─────────────────────────────────────────────────────────────
TEST(UACM, AngularVelocity) {
    double omega = uacm::omega(0.0, 2.0, 3.0);
    EXPECT_NEAR(omega, 6.0, EPS);
}

TEST(UACM, TotalAcceleration) {
    double R = 2.0, alpha = 3.0, omega_t = 4.0;
    double at = R * alpha;
    double an = omega_t * omega_t * R;
    double expected = std::sqrt(at*at + an*an);
    EXPECT_NEAR(uacm::totalAcceleration(R, alpha, omega_t), expected, EPS);
}

// ─────────────────────────────────────────────────────────────
//  Particle + Integrator
// ─────────────────────────────────────────────────────────────
TEST(Particle, KineticEnergy) {
    Particle p(2.0, Vec2::zero(), {3.0, 4.0});
    // Ek = ½·m·v² = ½·2·25 = 25 J
    EXPECT_NEAR(p.kineticEnergy(), 25.0, EPS);
}

TEST(Particle, TangentialAcceleration) {
    // v along x, a along x → all tangential
    Particle p(1.0, Vec2::zero(), {1.0, 0.0}, {2.0, 0.0});
    EXPECT_NEAR(p.tangentialAcceleration(), 2.0, EPS);
    EXPECT_NEAR(p.normalAcceleration(), 0.0, EPS);
}

TEST(Particle, NormalAcceleration) {
    // v along x, a along y → all centripetal
    Particle p(1.0, Vec2::zero(), {1.0, 0.0}, {0.0, 3.0});
    EXPECT_NEAR(p.tangentialAcceleration(), 0.0, EPS);
    EXPECT_NEAR(p.normalAcceleration(), 3.0, EPS);
}

TEST(Integrator, ProjectileNumericalVsAnalytical) {
    // Simulate projectile with symplectic Euler, compare to analytical
    double v0 = 20.0, theta = std::numbers::pi / 4.0;
    Particle p = projectile::makeParticle({0,0}, v0, theta);

    double dt = 1e-4;
    double T = projectile::flightTime(v0, theta);
    int steps = static_cast<int>(T / dt);

    for (int i = 0; i < steps; ++i)
        integrateSymplecticEuler(p, dt);

    Vec2 analytical = projectile::position({0,0}, v0, theta, steps * dt);
    EXPECT_NEAR(p.position.x, analytical.x, EPS_SIM);
    EXPECT_NEAR(p.position.y, analytical.y, EPS_SIM);
}
TEST(PlaneMotion, InverseProblemsRejectDegenerateInputs) {
    EXPECT_THROW(urm::timeToReachX(1., 0., 2.), std::domain_error);
    EXPECT_THROW(uam::timeToSpeed(1., 0., 2.), std::domain_error);
    EXPECT_THROW(uam::fallTime(-1., 0., 9.81), std::domain_error);
    EXPECT_THROW(ucm::period(0.), std::domain_error);
    EXPECT_THROW(ucm::omegaFromPeriod(-1.), std::domain_error);
    EXPECT_THROW(ucm::speed(-1., 2.), std::domain_error);
    EXPECT_THROW(projectile::range(20., 0.5, 0.), std::domain_error);
    EXPECT_THROW(projectile::makeParticle({}, 20., 0.5, 0.), std::domain_error);
}

TEST(UAM, ImpactTimeReturnsExactGroundCrossing) {
    for (double g : {0.1, 1.62, 9.81, 274., 1e12}) {
        for (double v0 : {-3., 0., 100.}) {
            double t = uam::fallTime(130., v0, g);
            EXPECT_GT(t, 0.);
            EXPECT_NEAR(v0*t + g*t*t/2, 130., EPS);
            double impact = v0 + g*t;
            EXPECT_NEAR(impact, std::sqrt(uam::speedSquared(v0, g, 130.)), impact * 1e-12);
        }
    }
    EXPECT_NEAR(uam::fallTime(1., 1e10, 9.81), 1e-10, 1e-19);
}

TEST(UCM, ClockwiseAngularVelocityKeepsPositiveSpeedAndPeriod) {
    EXPECT_DOUBLE_EQ(ucm::speed(5., -4.), 20.);
    EXPECT_DOUBLE_EQ(ucm::frequency(-4.), ucm::frequency(4.));
    EXPECT_DOUBLE_EQ(ucm::period(-4.), ucm::period(4.));
    EXPECT_EQ(ucm::velocity(5., -4., 0., 0.), Vec2(0., -20.));
}

TEST(UACM, PhaseConsistentAcrossTimePartitions) {
    double omega = 1., theta = .1;
    for (double h : {.01, .05, .94}) {
        theta = uacm::theta(theta, omega, 2., h);
        omega = uacm::omega(omega, 2., h);
    }
    EXPECT_NEAR(theta, 2.1, EPS);
    EXPECT_NEAR(omega, 3., EPS);
}

TEST(Particle, NormalComponentSurvivesLargeParallelAcceleration) {
    Particle p(1., {}, {1., 0.}, {1e16, .01});
    EXPECT_DOUBLE_EQ(p.normalAcceleration(), .01);
    p.velocity = {};
    EXPECT_THROW(p.normalAcceleration(), std::runtime_error);
    EXPECT_THROW(p.radiusOfCurvature(), std::runtime_error);
}

TEST(Vec2, ScaleInvariantDirectionAndProjection) {
    for (double scale : {1e-240, 1., 1e240}) {
        Vec2 axis{3*scale, 4*scale};
        EXPECT_NEAR(axis.normalized().x, .6, EPS);
        EXPECT_NEAR(Vec2(5., 0.).projectedOnto(axis).y, 2.4, EPS);
    }
}

TEST(Integrator, BallisticGlobalErrorHasPredictedSignAndRate) {
    constexpr double g = 9.81;
    const auto initial = projectile::makeParticle({}, 25., .3);
    const auto exact = projectile::position({}, 25., .3, 1.);
    for (double h : {.1, .05, .01}) {
        auto forward = initial, symplectic = initial, rk4 = initial;
        for (int i = 0; i < std::lround(1./h); ++i) {
            integrateEuler(forward, h);
            integrateSymplecticEuler(symplectic, h);
            integrateRK4(rk4, h);
        }
        EXPECT_NEAR(forward.position.y - exact.y, g*h/2, EPS);
        EXPECT_NEAR(symplectic.position.y - exact.y, -g*h/2, EPS);
        EXPECT_NEAR(rk4.position.distanceTo(exact), 0., EPS);
    }
}

TEST(Integrator, RK4OscillatorConvergesAtFourthOrder) {
    auto error = [](int steps) {
        Particle p(1., {1., 0.});
        const double h = 1./steps;
        for (int i = 0; i < steps; ++i)
            integrateRK4(p, h, i*h, [](double, Vec2 r, Vec2) { return -r; });
        EXPECT_EQ(p.acceleration, -p.position);
        return std::hypot(p.position.x - std::cos(1.), p.velocity.x + std::sin(1.));
    };
    EXPECT_NEAR(error(8) / error(16), 16., .05);
}

TEST(Integrator, RK4TimedDragAndRejectedStep) {
    Particle p;
    // v' = t - v, v(0) = 0, v(t) = t - 1 + exp(-t).
    for (int i = 0; i < 100; ++i)
        integrateRK4(p, .01, i*.01, [](double t, Vec2, Vec2 v) { return Vec2{t-v.x, 0.}; });
    EXPECT_NEAR(p.velocity.x, std::exp(-1.), EPS);
    EXPECT_NEAR(p.position.x, .5 - std::exp(-1.), EPS);
    EXPECT_THROW(integrateEuler(p, -1.), std::domain_error);
    EXPECT_THROW(integrateRK4(p, std::numeric_limits<double>::infinity()), std::domain_error);
}

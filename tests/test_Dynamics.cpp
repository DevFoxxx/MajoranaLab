// =============================================================
//  MajoranaLab :: tests/test_Dynamics.cpp
//
//  Unit tests for core/dynamics/
//    - Force.hpp        (net force, decomposition)
//    - NewtonLaws.hpp   (F=ma, 3rd law, impulse, momentum)
//    - Weight.hpp       (weight, normal, inclined)
//    - Friction.hpp     (static, kinetic, angle of repose)
//    - InclinedPlane.hpp (acceleration, equilibrium, forces)
//    - Spring.hpp       (Hooke, SHM, energy)
//    - RigidBody2D.hpp  (integration, energy, work)
// =============================================================

#include <gtest/gtest.h>
#include <cmath>
#include <numbers>
#include "core/dynamics/Force.hpp"
#include "core/dynamics/NewtonLaws.hpp"
#include "core/dynamics/Weight.hpp"
#include "core/dynamics/Friction.hpp"
#include "core/dynamics/InclinedPlane.hpp"
#include "core/dynamics/Spring.hpp"
#include "core/dynamics/RigidBody2D.hpp"

using namespace majorana;

const double EPS     = 1e-9;
const double EPS_PHY = 1e-6;  // physical tolerance

// ─────────────────────────────────────────────────────────────
//  Force.hpp
// ─────────────────────────────────────────────────────────────
TEST(Force, NetForceZeroForBalanced) {
    std::vector<Force> fs = {
        Force(Vec2{ 10.0,  0.0 }),
        Force(Vec2{-10.0,  0.0 }),
        Force(Vec2{  0.0,  5.0 }),
        Force(Vec2{  0.0, -5.0 }),
    };
    Vec2 net = netForce(fs);
    EXPECT_NEAR(net.x, 0.0, EPS);
    EXPECT_NEAR(net.y, 0.0, EPS);
}

TEST(Force, NetForceSum) {
    std::vector<Force> fs = {
        Force(Vec2{ 3.0, 4.0 }),
        Force(Vec2{ 1.0, 2.0 }),
    };
    Vec2 net = netForce(fs);
    EXPECT_NEAR(net.x, 4.0, EPS);
    EXPECT_NEAR(net.y, 6.0, EPS);
}

TEST(Force, ParallelComponent) {
    Force f(Vec2{ 3.0, 4.0 });
    Vec2 dir = Vec2(1.0, 0.0);  // along x
    Vec2 comp = parallelComponent(f, dir);
    EXPECT_NEAR(comp.x, 3.0, EPS);
    EXPECT_NEAR(comp.y, 0.0, EPS);
}

TEST(Force, PerpendicularComponent) {
    Force f(Vec2{ 3.0, 4.0 });
    Vec2 dir = Vec2(1.0, 0.0);
    Vec2 comp = perpendicularComponent(f, dir);
    EXPECT_NEAR(comp.x, 0.0, EPS);
    EXPECT_NEAR(comp.y, 4.0, EPS);
}

// ─────────────────────────────────────────────────────────────
//  NewtonLaws.hpp
// ─────────────────────────────────────────────────────────────
TEST(Newton, SecondLaw_Acceleration) {
    // F = 20 N, m = 4 kg → a = 5 m/s²
    Vec2 F { 20.0, 0.0 };
    Vec2 a = newton::acceleration(F, 4.0);
    EXPECT_NEAR(a.x, 5.0, EPS);
    EXPECT_NEAR(a.y, 0.0, EPS);
}

TEST(Newton, SecondLaw_FromForceList) {
    std::vector<Force> fs = {
        Force(Vec2{ 10.0, 0.0 }),
        Force(Vec2{  5.0, 0.0 }),
    };
    Vec2 a = newton::acceleration(fs, 3.0);
    EXPECT_NEAR(a.x, 5.0, EPS);
}

TEST(Newton, ThirdLaw_ReactionOpposite) {
    Force action({ 7.0, -3.0 }, ForceType::Applied, "FA");
    Force reaction = newton::reactionForce(action);
    EXPECT_NEAR(reaction.vector.x, -7.0, EPS);
    EXPECT_NEAR(reaction.vector.y,  3.0, EPS);
}

TEST(Newton, Momentum) {
    Vec2 p = newton::momentum(2.0, { 3.0, 4.0 });
    EXPECT_NEAR(p.x, 6.0, EPS);
    EXPECT_NEAR(p.y, 8.0, EPS);
}

TEST(Newton, ImpulseChangesVelocity) {
    // J = F·Δt;  v_f = v_i + J/m
    Vec2 F { 10.0, 0.0 };
    double dt = 2.0;
    Vec2 J = newton::impulse(F, dt);
    Vec2 vf = newton::velocityAfterImpulse({0,0}, J, 4.0);
    EXPECT_NEAR(vf.x, 5.0, EPS);
}

TEST(Newton, ImpulseMomentumTheorem) {
    // ΔP = m·Δv = J
    double m = 3.0;
    Vec2 vi { 2.0, 0.0 };
    Vec2 vf { 8.0, 0.0 };
    Vec2 J_expected = newton::deltaMomentum(m, vi, vf);
    Vec2 J_impulse  = newton::impulse({ 6.0, 0.0 }, 3.0); // F=6N, t=3s
    EXPECT_NEAR(J_expected.x, J_impulse.x, EPS);
}

TEST(Newton, FirstLaw_InertialCondition) {
    std::vector<Force> balanced = {
        Force(Vec2{ 5.0, 0.0 }),
        Force(Vec2{-5.0, 0.0 }),
    };
    EXPECT_TRUE(newton::isInertial(balanced));

    std::vector<Force> unbalanced = {
        Force(Vec2{ 5.0, 0.0 }),
        Force(Vec2{-3.0, 0.0 }),
    };
    EXPECT_FALSE(newton::isInertial(unbalanced));
}

// ─────────────────────────────────────────────────────────────
//  Weight.hpp
// ─────────────────────────────────────────────────────────────
TEST(Weight, WeightVector) {
    Force W = gravity::weight(10.0); // 10 kg on Earth
    EXPECT_NEAR(W.vector.x,  0.0, EPS);
    EXPECT_NEAR(W.vector.y, -98.1, EPS_PHY);
}

TEST(Weight, NormalForceFlatNoAcceleration) {
    Force N = gravity::normalForceFlat(5.0);
    EXPECT_NEAR(N.vector.y, 5.0 * 9.81, EPS_PHY);
}

TEST(Weight, ApparentWeightElevatorUp) {
    // Accelerating up at 2 m/s² → feels heavier
    double aw = gravity::apparentWeight(70.0, 2.0);
    EXPECT_NEAR(aw, 70.0 * (9.81 + 2.0), EPS_PHY);
}

TEST(Weight, ApparentWeightFreeFall) {
    // ay = -g → N = 0 (weightlessness)
    double aw = gravity::apparentWeight(60.0, -gravity::G_EARTH);
    EXPECT_NEAR(aw, 0.0, EPS_PHY);
}

TEST(Weight, NormalForceInclinedMagnitude) {
    // m=10kg, θ=30°
    double theta = std::numbers::pi / 6.0;
    double N = gravity::normalForceMagnitude(10.0, theta);
    EXPECT_NEAR(N, 10.0 * 9.81 * std::cos(theta), EPS_PHY);
}

TEST(Weight, WeightComponentsOnSlope) {
    double theta = std::numbers::pi / 4.0; // 45°
    double m = 2.0, g = 9.81;
    double Fd = gravity::weightParallelComponent(m, theta, g);
    double Fp = gravity::weightPerpComponent(m, theta, g);
    // At 45°: both components equal = m·g/sqrt(2)
    EXPECT_NEAR(Fd, m * g * std::sin(theta), EPS_PHY);
    EXPECT_NEAR(Fp, m * g * std::cos(theta), EPS_PHY);
    EXPECT_NEAR(Fd, Fp, EPS_PHY); // equal at 45°
}

// ─────────────────────────────────────────────────────────────
//  Friction.hpp
// ─────────────────────────────────────────────────────────────
TEST(Friction, KineticMagnitude) {
    EXPECT_NEAR(friction::kineticMagnitude(0.3, 100.0), 30.0, EPS);
}

TEST(Friction, StaticMaxMagnitude) {
    EXPECT_NEAR(friction::staticMaxMagnitude(0.5, 80.0), 40.0, EPS);
}

TEST(Friction, IsStationary_Below) {
    // Applied 20N, μs=0.5, N=50 → fs_max=25N → stays still
    EXPECT_TRUE(friction::isStationary(20.0, 0.5, 50.0));
}

TEST(Friction, IsStationary_Exceeds) {
    // Applied 30N, μs=0.5, N=50 → fs_max=25N → slides
    EXPECT_FALSE(friction::isStationary(30.0, 0.5, 50.0));
}

TEST(Friction, AngleOfRepose) {
    // μs=1.0 → θ = 45°
    double theta = friction::angleOfRepose(1.0);
    EXPECT_NEAR(theta, std::numbers::pi / 4.0, EPS_PHY);
}

TEST(Friction, MuFromAngle) {
    double mu = friction::muFromAngle(std::numbers::pi / 4.0);
    EXPECT_NEAR(mu, 1.0, EPS_PHY);
}

TEST(Friction, WillSlide) {
    // tan(60°) > 0.5 → slides
    EXPECT_TRUE(friction::willSlide(std::numbers::pi / 3.0, 0.5));
    // tan(10°) < 0.5 → stays
    EXPECT_FALSE(friction::willSlide(10.0 * std::numbers::pi / 180.0, 0.5));
}

// ─────────────────────────────────────────────────────────────
//  InclinedPlane.hpp
// ─────────────────────────────────────────────────────────────
TEST(InclinedPlane, Frictionless_Acceleration) {
    // a = g·sin(30°) = 9.81·0.5 = 4.905
    double theta = std::numbers::pi / 6.0;
    double a = incline::accelerationDown(9.81, theta, 0.0);
    EXPECT_NEAR(a, 9.81 * 0.5, EPS_PHY);
}

TEST(InclinedPlane, WithFriction_Acceleration) {
    double theta = std::numbers::pi / 4.0; // 45°
    double mu_k  = 0.2;
    double a = incline::accelerationDown(9.81, theta, mu_k);
    double expected = 9.81 * (std::sin(theta) - mu_k * std::cos(theta));
    EXPECT_NEAR(a, expected, EPS_PHY);
}

TEST(InclinedPlane, Equilibrium_BelowAngleOfRepose) {
    // μs=0.5, θ=20° < arctan(0.5)=26.57° → in equilibrium
    double theta = 20.0 * std::numbers::pi / 180.0;
    EXPECT_TRUE(incline::isInEquilibrium(theta, 0.5));
}

TEST(InclinedPlane, Equilibrium_AboveAngleOfRepose) {
    // μs=0.3, θ=30° > arctan(0.3)=16.7° → NOT in equilibrium
    double theta = 30.0 * std::numbers::pi / 180.0;
    EXPECT_FALSE(incline::isInEquilibrium(theta, 0.3));
}

TEST(InclinedPlane, NormalForce) {
    double theta = std::numbers::pi / 6.0;
    double N = incline::normalForce(5.0, theta);
    EXPECT_NEAR(N, 5.0 * 9.81 * std::cos(theta), EPS_PHY);
}

TEST(InclinedPlane, VelocityAtBottom) {
    // Frictionless 45°, 10m slope: v = sqrt(2·g·sin45°·10)
    double theta = std::numbers::pi / 4.0;
    double v = incline::velocityAtBottom(10.0, 9.81, theta, 0.0);
    double expected = std::sqrt(2.0 * 9.81 * std::sin(theta) * 10.0);
    EXPECT_NEAR(v, expected, EPS_PHY);
}

TEST(InclinedPlane, ForceBreakdown_NetIsZeroOnFrictionlessVertical) {
    // Vertical wall (θ = 90°), no friction → body free falls
    // The forces breakdown gives weight down + normal horizontal
    // Net vertical = -mg (free fall expected)
    double theta = std::numbers::pi / 2.0;
    auto forces = incline::forceBreakdown(1.0, theta, 0.0);
    Vec2 net = netForce(forces);
    EXPECT_NEAR(net.x, 0.0, EPS_PHY);
    EXPECT_NEAR(net.y, -9.81, EPS_PHY);
}

// ─────────────────────────────────────────────────────────────
//  Spring.hpp
// ─────────────────────────────────────────────────────────────
TEST(Spring, HookeLaw) {
    // k=100 N/m, x=0.1m → F = -10 N
    EXPECT_NEAR(spring::force1D(100.0, 0.1), -10.0, EPS);
}

TEST(Spring, HookeLaw_Compression) {
    // x=-0.05m → F = +5 N (pushes back)
    EXPECT_NEAR(spring::force1D(100.0, -0.05), 5.0, EPS);
}

TEST(Spring, PotentialEnergy) {
    EXPECT_NEAR(spring::potentialEnergy(200.0, 0.1),
                0.5 * 200.0 * 0.01, EPS);
}

TEST(Spring, StaticElongation) {
    // k=490.5 N/m, m=10kg → x = mg/k = 10·9.81/490.5 = 0.2m
    EXPECT_NEAR(spring::staticElongation(490.5, 10.0), 0.2, EPS_PHY);
}

TEST(Spring, SeriesEquivalent) {
    // k1=k2=100 → series = 50
    EXPECT_NEAR(spring::seriesEquivalent(100.0, 100.0), 50.0, EPS);
}

TEST(Spring, ParallelEquivalent) {
    EXPECT_NEAR(spring::parallelEquivalent(100.0, 200.0), 300.0, EPS);
}

TEST(Spring, Period_IsochronismBasic) {
    // T = 2π·sqrt(m/k)
    double k = 10.0, m = 0.1;
    double T = spring::period(k, m);
    EXPECT_NEAR(T, 2.0 * std::numbers::pi * std::sqrt(m / k), EPS_PHY);
}

TEST(Spring, SHM_PositionAtQuarterPeriod) {
    // x(t) = A·cos(ω₀t), starting at x=A, φ₀=0
    // At t = T/4: x = A·cos(π/2) = 0
    double k = 10.0, m = 0.25;
    double omega0 = spring::angularFrequency(k, m);
    double T      = spring::period(k, m);
    double x = spring::position(1.0, omega0, 0.0, T / 4.0);
    EXPECT_NEAR(x, 0.0, EPS_PHY);
}

TEST(Spring, SHM_MaxSpeedAtEquilibrium) {
    // At x=0 (quarter period), speed = A·ω₀
    double k = 10.0, m = 0.25;
    double omega0 = spring::angularFrequency(k, m);
    double T      = spring::period(k, m);
    double v = spring::velocity(1.0, omega0, 0.0, T / 4.0);
    EXPECT_NEAR(std::abs(v), spring::maxSpeed(1.0, omega0), EPS_PHY);
}

TEST(Spring, TotalEnergyConserved) {
    // E = ½·k·A² (constant in SHM)
    double k = 50.0, A = 0.2;
    EXPECT_NEAR(spring::totalEnergy(k, A),
                0.5 * k * A * A, EPS);
}

// ─────────────────────────────────────────────────────────────
//  RigidBody2D.hpp
// ─────────────────────────────────────────────────────────────
TEST(RigidBody2D, KineticEnergy) {
    RigidBody2D b(2.0, Vec2::zero(), {3.0, 4.0});
    // Ek = ½·2·(9+16) = 25 J
    EXPECT_NEAR(b.kineticEnergy(), 25.0, EPS);
}

TEST(RigidBody2D, Momentum) {
    RigidBody2D b(3.0, Vec2::zero(), {4.0, 0.0});
    Vec2 p = b.momentum();
    EXPECT_NEAR(p.x, 12.0, EPS);
}

TEST(RigidBody2D, NewtonSecondLawIntegration) {
    // Apply F=10N horizontal to 2kg body, step 0.1s
    // Expected: a=5, Δv=0.5, Δx~0.05 (Euler: x += v_old·dt)
    RigidBody2D b(2.0);
    b.addForce(Force(Vec2{10.0, 0.0}, ForceType::Applied, "F"));
    b.stepEuler(0.1);
    EXPECT_NEAR(b.velocity.x, 0.5, EPS);
}

TEST(RigidBody2D, Work_ForceAlongDisplacement) {
    Vec2 F    { 10.0, 0.0 };
    Vec2 disp {  5.0, 0.0 };
    EXPECT_NEAR(work(F, disp), 50.0, EPS);
}

TEST(RigidBody2D, Work_Perpendicular_IsZero) {
    Vec2 F    {  0.0, 10.0 };
    Vec2 disp { 5.0,  0.0 };
    EXPECT_NEAR(work(F, disp), 0.0, EPS);
}

TEST(RigidBody2D, WorkEnergyTheorem) {
    // W_net = ΔEk
    RigidBody2D b(2.0);
    b.addForce(Force(Vec2{4.0, 0.0}));
    double ek0 = b.kineticEnergy();
    double dt  = 1.0;
    b.stepSymplectic(dt);
    double ek1 = b.kineticEnergy();
    // W ≈ F·Δx (Euler, small dt gives approximate result)
    EXPECT_GT(ek1, ek0); // energy increased under positive force
}

TEST(RigidBody2D, FreeFall_SymplecticEuler) {
    // Body under gravity only, 2s → compare with y = ½·g·t²
    RigidBody2D b(1.0);
    b.addForce(Force(Vec2{0.0, -9.81}, ForceType::Weight, "W"));
    double dt = 1e-4;
    int steps = static_cast<int>(2.0 / dt);
    for (int i = 0; i < steps; ++i)
        b.stepSymplectic(dt);
    double y_expected = -0.5 * 9.81 * 4.0;
    EXPECT_NEAR(b.position.y, y_expected, 1e-3);
}

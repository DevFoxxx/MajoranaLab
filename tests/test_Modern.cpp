#include "modern/Duality.hpp"
#include "modern/QuantumWell.hpp"
#include <gtest/gtest.h>
#include <limits>

using namespace majorana::modern;

TEST(Relativity, IntervalAndInverseBoost) {
    auto interval = [](Event e) { return std::pow(c * e.time, 2) - e.position * e.position; };
    for (double beta : {-0.9, 0., 0.8}) {
        for (auto event : {Event{5e-9, 3}, Event{8e-9, 1}, Event{1e-9, c * 1e-9}}) {
            auto transformed = boost(event, beta * c);
            EXPECT_NEAR(interval(transformed), interval(event), 1e-13);
            auto original = boost(transformed, -beta * c);
            EXPECT_NEAR(original.position, event.position, 1e-13);
            EXPECT_NEAR(original.time, event.time, 1e-22);
        }
    }
    EXPECT_NEAR(lorentzFactor(.8 * c), 5. / 3, 1e-14);
}

TEST(Relativity, MassShellAndClassicalLimit) {
    EXPECT_NEAR(motion(2, 1).kinetic, 1, 1e-14);
    for (double beta : {-.8, 0., .99}) {
        auto m = motion(electronMass, beta * c);
        const double rest = electronMass * c * c;
        EXPECT_NEAR((m.total * m.total - std::pow(m.momentum * c, 2)) / (rest * rest), 1, 1e-13);
        EXPECT_NEAR((m.total - m.kinetic) / rest, 1, 1e-14);
    }
    EXPECT_THROW(lorentzFactor(c), std::domain_error);
    EXPECT_THROW(lorentzFactor(-c), std::domain_error);
    EXPECT_THROW(motion(0, 0), std::domain_error);
}

TEST(Duality, MatterWaveAndRelativisticMomentum) {
    EXPECT_NEAR(matterWavelength(electronMass, 100 * electronVolt) * 1e12, 122.64, .01);
    auto m = motion(electronMass, .95 * c);
    EXPECT_NEAR(matterWavelength(electronMass, m.kinetic) * m.momentum / planck, 1, 1e-14);
    EXPECT_THROW(matterWavelength(1, 0), std::domain_error);
}

TEST(Duality, PhotonCutoffIsDistinctFromZeroKineticEnergy) {
    auto energy = photoelectronEnergy(400e-9, 2.3 * electronVolt);
    ASSERT_TRUE(energy);
    EXPECT_NEAR(*energy / electronVolt, .799605, .00001);
    EXPECT_FALSE(photoelectronEnergy(600e-9, 2.3 * electronVolt));
    EXPECT_EQ(photoelectronEnergy(400e-9, photonEnergy(400e-9)), 0.);
    EXPECT_THROW(photonEnergy(-1), std::domain_error);
}

TEST(Duality, IntegratedFringesAndWhichPathRecord) {
    EXPECT_DOUBLE_EQ(fringeWeight(0, 1, 1, false), 1);
    EXPECT_NEAR(fringeWeight(.5, 1e-5, 1, false), 0, 1e-9);
    EXPECT_NEAR(fringeWeight(0, 1e-5, 1, false), 2, 1e-9);
    double sum = 0;
    for (int j = 0; j < 20; ++j) {
        double x = (j + .5) / 20;
        sum += fringeWeight(x, 1. / 20, 1, false);
        EXPECT_DOUBLE_EQ(fringeWeight(x, .05, 1, true), 1);
    }
    EXPECT_NEAR(sum, 20, 1e-13);
    EXPECT_THROW(fringeWeight(0, 0, 1, false), std::domain_error);
}

TEST(QuantumWell, EnergyAndBeatRecurrence) {
    WellState state(1e-9, electronMass, 1, .5, .3);
    EXPECT_NEAR(state.energy(1) / electronVolt, .37603, 1e-5);
    EXPECT_DOUBLE_EQ(state.energy(2), 4 * state.energy(1));
    EXPECT_NEAR(state.meanEnergy() / state.energy(1), 2.5, 1e-14);
    EXPECT_NEAR(state.beatPeriod() * 1e15, 3.666, .001);
    for (int j = 0; j <= 32; ++j) {
        const double x = state.width() * j / 32;
        EXPECT_NEAR(std::norm(state.exact(x, state.beatPeriod())) * state.width(),
                    std::norm(state.exact(x, 0)) * state.width(), 1e-13);
    }
}

TEST(QuantumWell, CrankNicolsonPreservesNormEnergyAndWalls) {
    WellSolver solver({1e-9, electronMass, 3, .75, -.4}, 128);
    const double energy = solver.meanEnergy();
    for (int j = 0; j < 4096; ++j)
        solver.advance(solver.state().beatPeriod() / 1024);
    EXPECT_NEAR(solver.probability(), 1, 1e-11);
    EXPECT_NEAR(solver.meanEnergy() / energy, 1, 1e-11);
    EXPECT_EQ(std::abs(solver.sample(0)), 0);
    EXPECT_EQ(std::abs(solver.sample(128)), 0);
}

TEST(QuantumWell, ComplexWaveFunctionConvergesAtSecondOrder) {
    auto error = [](int n) {
        WellState state(2e-9, electronMass, 1, .5, .5);
        WellSolver solver(state, n);
        for (int j = 0; j < 8 * n; ++j)
            solver.advance(state.beatPeriod() / (8 * n));
        double square = 0;
        for (int j = 1; j < n; ++j)
            square +=
                solver.spacing() *
                std::norm(solver.sample(j) - state.exact(j * solver.spacing(), solver.time()));
        return std::sqrt(square);
    };
    EXPECT_NEAR(error(32) / error(64), 4, .1);
    EXPECT_LT(error(128), .002);
}

TEST(QuantumWell, RejectsInvalidPreparationOrIntegration) {
    EXPECT_THROW(WellState(0, 1, 1, .5, 0), std::domain_error);
    EXPECT_THROW(WellState(1, 1, 0, .5, 0), std::domain_error);
    EXPECT_THROW(WellState(1, 1, 1, 1.1, 0), std::domain_error);
    WellState state(1, 1, 1, .5, 0);
    EXPECT_THROW(WellSolver(state, 2), std::domain_error);
    WellSolver solver(state, 64);
    EXPECT_THROW(solver.advance(std::numeric_limits<double>::quiet_NaN()), std::domain_error);
}

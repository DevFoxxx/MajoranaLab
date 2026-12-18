#include "demos/Playback.hpp"
#include <gtest/gtest.h>

TEST(Playback, SingleStepLeavesTheSimulationPaused) {
    ui::Playback play;
    auto unused = [](int) { FAIL(); };
    EXPECT_TRUE(play.handle(sf::Keyboard::P, unused));
    EXPECT_EQ(play.advance(.01f), 0);
    play.handle(sf::Keyboard::RBracket, unused);
    play.handle(sf::Keyboard::Period, unused);
    EXPECT_FLOAT_EQ(play.advance(.01f), 1.f / 60);
    EXPECT_EQ(play.advance(.01f), 0);
    play.handle(sf::Keyboard::P, unused);
    EXPECT_FLOAT_EQ(play.advance(.01f), .015f);
}

TEST(Playback, SpeedLimitsAndPresetCycle) {
    ui::Playback play;
    int selected = -1;
    auto preset = [&](int i) { selected = i; };
    for (int i = 0; i < 10; ++i)
        play.handle(sf::Keyboard::LBracket, preset);
    EXPECT_FLOAT_EQ(play.advance(2), .0125f);
    for (int i = 0; i < 10; ++i)
        play.handle(sf::Keyboard::RBracket, preset);
    EXPECT_FLOAT_EQ(play.advance(.02f), .04f);
    for (int i = 0; i < 5; ++i) {
        play.handle(sf::Keyboard::F2, preset);
        EXPECT_EQ(selected, i % 3);
    }
    EXPECT_FALSE(play.handle(sf::Keyboard::Up, preset));
}

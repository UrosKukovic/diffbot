#include "diffbot_core/angles.hpp"

#include <cmath>
#include <gtest/gtest.h>
#include <numbers>

TEST(AnglesTest, AlreadyInRangeUnchanged) {
    const auto angle1 = diffbot_core::normalize_angle(0.5);
    const auto angle2 = diffbot_core::normalize_angle(-0.5);

    EXPECT_NEAR(angle1, 0.5, 1e-12);
    EXPECT_NEAR(angle2, -0.5, 1e-12);
}

TEST(AnglesTest, PastPIFlipsToNegative) {
    const auto angle = diffbot_core::normalize_angle(std::numbers::pi + 0.1);

    EXPECT_NEAR(angle, -std::numbers::pi + 0.1, 1e-12);
}

TEST(AnglesTest, ThreeQuartersInNegativeFlipsPositive) {
    const auto angle = diffbot_core::normalize_angle(-3*std::numbers::pi/2);

    EXPECT_NEAR(angle, std::numbers::pi / 2, 1e-12);
}

TEST(AnglesTest, FullCircleWrapsToZero) {
    const auto angle = diffbot_core::normalize_angle(2*std::numbers::pi);

    EXPECT_NEAR(angle, 0, 1e-12);
}

TEST(AnglesTest, BoundaryStaysAtPi) {
    const auto angle = diffbot_core::normalize_angle(std::numbers::pi);

    EXPECT_NEAR(std::abs(angle), std::numbers::pi, 1e-12);
}

TEST(AnglesTest, ManyTurnsWrap) {
    const auto angle = diffbot_core::normalize_angle(100*2*std::numbers::pi+0.3);

    EXPECT_NEAR(angle, 0.3, 1e-12);
}

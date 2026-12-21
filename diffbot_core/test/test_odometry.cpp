#include "diffbot_core/odometry.hpp"

#include <gtest/gtest.h>
#include <numbers>
#include <cstddef>

TEST(OdometryTest, ZeroMotionKeepsPose) {
    const diffbot_core::Pose2D pose{1, -2, 0.7};
    const diffbot_core::BodyMotion motion{};

    const auto pose_new = diffbot_core::integrate_euler(pose, motion);

    EXPECT_NEAR(pose_new.x, pose.x, 1e-12);
    EXPECT_NEAR(pose_new.y, pose.y, 1e-12);
    EXPECT_NEAR(pose_new.heading, pose.heading , 1e-12);
}

TEST(OdometryTest, DrivesDiagonally) {
    const diffbot_core::Pose2D pose{1, 2, std::numbers::pi/3};
    const diffbot_core::BodyMotion motion{2, 0};

    const auto pose_new = diffbot_core::integrate_euler(pose, motion);

    EXPECT_NEAR(pose_new.x, 2, 1e-12);
    EXPECT_NEAR(pose_new.y, 2+std::numbers::sqrt3, 1e-12);
    EXPECT_NEAR(pose_new.heading, std::numbers::pi/3 , 1e-12);
}

TEST(OdometryTest, NegativeDistanceDrivesBackwards) {
    const diffbot_core::Pose2D pose{0, 0, std::numbers::pi/2};
    const diffbot_core::BodyMotion motion{-1, 0};

    const auto pose_new = diffbot_core::integrate_euler(pose, motion);

    EXPECT_NEAR(pose_new.x, 0, 1e-12);
    EXPECT_NEAR(pose_new.y, -1, 1e-12);
    EXPECT_NEAR(pose_new.heading, std::numbers::pi/2 , 1e-12);
}

TEST(OdometryTest, EulerIntegrationUsesStartHeading) {
    const diffbot_core::Pose2D pose{};
    const diffbot_core::BodyMotion motion{1, std::numbers::pi/2};

    const auto pose_new = diffbot_core::integrate_euler(pose, motion);

    EXPECT_NEAR(pose_new.x, 1, 1e-12);
    EXPECT_NEAR(pose_new.y, 0, 1e-12);
    EXPECT_NEAR(pose_new.heading, std::numbers::pi/2 , 1e-12);
}

TEST(OdometryTest, FourQuarterTurnsCloseSquare) {
    diffbot_core::Pose2D pose{};
    const diffbot_core::BodyMotion motion{1, std::numbers::pi/2};

    for (std::size_t i=0;i<4;i++) {
        pose = diffbot_core::integrate_euler(pose, motion);
    }

    EXPECT_NEAR(pose.x, 0, 1e-12);
    EXPECT_NEAR(pose.y, 0, 1e-12);
    EXPECT_NEAR(pose.heading, 0 , 1e-12);
}

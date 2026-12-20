#include "diffbot_core/diff_drive.hpp"

#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

TEST(DiffDriveTest, EqualWheelRotationDrivesStraight) {
    const diffbot_core::DiffDriveGeometry geometry{0.1, 0.5};
    const auto motion = diffbot_core::compute_motion(geometry, 1.0, 1.0);

    EXPECT_NEAR(motion.distance, 0.1, 1e-12);
    EXPECT_NEAR(motion.rotation, 0.0, 1e-12);
}

TEST(DiffDriveTest, OppositeWheelRotationTurnsInPlace) {
    const diffbot_core::DiffDriveGeometry geometry{0.1, 0.5};
    const auto motion = diffbot_core::compute_motion(geometry, -1.0, 1.0);

    EXPECT_NEAR(motion.distance, 0.0, 1e-12);
    EXPECT_NEAR(motion.rotation, 0.4, 1e-12);
}

TEST(DiffDriveTest, SingleWheelRotationDrivesArc) {
    const diffbot_core::DiffDriveGeometry geometry{0.1, 0.5};
    const auto motion = diffbot_core::compute_motion(geometry, 0.0, 1.0);

    EXPECT_NEAR(motion.distance, 0.05, 1e-12);
    EXPECT_NEAR(motion.rotation, 0.2, 1e-12);
}

TEST(DiffDriveTest, ZeroWheelSeparationThrows) {
    EXPECT_THROW(diffbot_core::DiffDriveGeometry(0.1, 0.0), std::invalid_argument);
}

TEST(DiffDriveTest, NegativeWheelRadiusThrows) {
    EXPECT_THROW(diffbot_core::DiffDriveGeometry(-0.1, 0.5), std::invalid_argument);
}

TEST(DiffDriveTest, NanWheelSeparationThrows) {
    EXPECT_THROW(diffbot_core::DiffDriveGeometry(0.1, std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
}

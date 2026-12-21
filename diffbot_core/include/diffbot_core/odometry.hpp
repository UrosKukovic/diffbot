#ifndef DIFFBOT_CORE__ODOMETRY_HPP_
#define DIFFBOT_CORE__ODOMETRY_HPP_

#include "diffbot_core/diff_drive.hpp"

namespace diffbot_core {

struct Pose2D {
    double x{}; // [m]
    double y{}; // [m]
    double heading{}; // [rad]
};

// Computes new x, y and heading based on BodyMotion and previous Pose2D.
// Assumes straight-line motion at the start-of-tick heading.
// Returns a new pose.
Pose2D integrate_euler(Pose2D pose, BodyMotion motion);

// Computes new x, y and heading based on BodyMotion and previous Pose2D.
// Assumes a constant-curvature arc (constant wheel speeds during the tick).
// Falls back to straight-line integration when |rotation| is near zero.
// Returns a new pose.
Pose2D integrate_exact_arc(Pose2D pose, BodyMotion motion);

} // namespace diffbot_core

#endif // DIFFBOT_CORE__ODOMETRY_HPP_

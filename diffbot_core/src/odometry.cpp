#include "diffbot_core/odometry.hpp"
#include "diffbot_core/angles.hpp"

#include <cmath>

namespace {
// Below this |rotation| [rad] the arc radius s/rotation blows up and loses precision;
// straight-line (Euler) is exact at 0 and off by ~s*|rotation|/2 just below it.
constexpr double kArcEpsilon = 1e-6;
static_assert(kArcEpsilon > 0.0, "kArcEpsilon must be positive");
} // namespace

namespace diffbot_core {

Pose2D integrate_euler(Pose2D pose, BodyMotion motion) {
    const double x_new = pose.x + motion.distance * std::cos(pose.heading);
    const double y_new = pose.y + motion.distance * std::sin(pose.heading);
    const double heading_new = normalize_angle(pose.heading + motion.rotation);

    return {x_new, y_new, heading_new};
}

Pose2D integrate_exact_arc(Pose2D pose, BodyMotion motion) {
    // Assume straight line as a fallback to avoid division by small angles
    if (std::abs(motion.rotation) < kArcEpsilon) {
        return integrate_euler(pose, motion);
    }

    const double radius = motion.distance / motion.rotation;
    const double heading_end = pose.heading + motion.rotation;

    const double x_new = pose.x + radius * ( std::sin(heading_end) - std::sin(pose.heading) );
    const double y_new = pose.y - radius * ( std::cos(heading_end) - std::cos(pose.heading) );

    return {x_new, y_new, normalize_angle(heading_end)};
}

} // namespace diffbot_core

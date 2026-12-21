#include "diffbot_core/odometry.hpp"
#include "diffbot_core/angles.hpp"

#include <cmath>

namespace diffbot_core {

Pose2D integrate_euler(Pose2D pose, BodyMotion motion) {
    const double x_new = pose.x + motion.distance * std::cos(pose.heading);
    const double y_new = pose.y + motion.distance * std::sin(pose.heading);
    const double heading_new = normalize_angle(pose.heading + motion.rotation);

    return {x_new, y_new, heading_new};
}

} // namespace diffbot_core

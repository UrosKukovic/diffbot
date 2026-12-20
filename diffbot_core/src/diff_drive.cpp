#include "diffbot_core/diff_drive.hpp"

#include <cmath>
#include <stdexcept>

namespace diffbot_core {

DiffDriveGeometry::DiffDriveGeometry(double wheel_radius, double wheel_separation)
    : wheel_radius_(wheel_radius), wheel_separation_(wheel_separation)
{
    if (!std::isfinite(wheel_separation) || wheel_separation <= 0)
        throw std::invalid_argument("Wheel separation must be finite and greater than zero");

    if (!std::isfinite(wheel_radius) || wheel_radius <= 0)
        throw std::invalid_argument("Wheel radius must be finite and greater than zero");
}

double DiffDriveGeometry::wheel_radius() const {
    return wheel_radius_;
}

double DiffDriveGeometry::wheel_separation() const {
    return wheel_separation_;
}

BodyMotion compute_motion(const DiffDriveGeometry& geometry, double delta_angle_left, double delta_angle_right) {
    const double distance = geometry.wheel_radius() / 2 * (delta_angle_left + delta_angle_right);
    const double rotation = geometry.wheel_radius() / geometry.wheel_separation() * (delta_angle_right - delta_angle_left);

    return {distance, rotation};
}

} // namespace diffbot_core

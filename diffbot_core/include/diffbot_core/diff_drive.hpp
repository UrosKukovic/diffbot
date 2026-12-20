#ifndef DIFFBOT_CORE__DIFF_DRIVE_HPP_
#define DIFFBOT_CORE__DIFF_DRIVE_HPP_

namespace diffbot_core {

class DiffDriveGeometry {
public:
    // Throws std::invalid_argument if either dimension is not finite and positive.
    DiffDriveGeometry(double wheel_radius, double wheel_separation);
    double wheel_radius() const;
    double wheel_separation() const;
private:
    double wheel_radius_{}; // [m]
    double wheel_separation_{}; // [m]
};

struct BodyMotion {
    double distance{}; // [m]
    double rotation{}; // [rad]
};

// Computes distance and rotation based on geometry and wheel angle deltas. CCW defined as positive rotation.
BodyMotion compute_motion(const DiffDriveGeometry& geometry, double delta_angle_left, double delta_angle_right);

} // namespace diffbot_core

#endif // DIFFBOT_CORE__DIFF_DRIVE_HPP_

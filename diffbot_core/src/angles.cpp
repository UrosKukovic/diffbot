#include "diffbot_core/angles.hpp"

#include <cmath>
#include <numbers>

namespace diffbot_core {

double normalize_angle(double angle) {
    return std::remainder(angle, 2*std::numbers::pi);
}

} // namespace diffbot_core

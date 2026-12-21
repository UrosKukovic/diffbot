#ifndef DIFFBOT_CORE__ANGLES_HPP_
#define DIFFBOT_CORE__ANGLES_HPP_

namespace diffbot_core {

// Normalizes angle [rad] to a range [-pi, pi].
// +-pi can result with either + or - sign.
double normalize_angle(double angle);

} // namespace diffbot_core

#endif // DIFFBOT_CORE__ANGLES_HPP_

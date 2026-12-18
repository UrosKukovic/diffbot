# diffbot

A ~€50 differential-drive robot (ESP32, wheel encoders, IMU) with a ROS 2 / C++20 software stack:
odometry, EKF sensor fusion, navigation and docking, first in Gazebo and then on real hardware.

> **Status:** early development. The workspace skeleton exists; nothing runnable yet.

## The question

> How accurately and reliably can a ~€50 robot with cheap sensors localize, navigate and dock,
> and which estimation and design choices actually matter?

The robot is the test bench; the measured experiments are the point. Each experiment states its
hypothesis before it is run, changes one variable against a baseline, and is evaluated offline on
recorded rosbags.

| # | Experiment | What is compared |
|---|------------|------------------|
| E1 | Odometry integration | Euler vs exact-arc integration; error vs speed |
| E2 | State estimation | Own EKF vs raw odometry vs `robot_localization` (ATE/RPE, NEES/NIS, Q/R sweep, IMU on/off) |
| E3 | Real robot | Calibration, camera rate and dropouts, outlier gating, latency compensation, sim-to-real gap |
| E4 | Docking | Classical controller vs learned policy under added noise and latency |

Ground truth: Gazebo in simulation; an overhead camera with an ArUco marker on the real robot.

## Stack

- ROS 2 Lyrical, Gazebo Jetty (`ros_gz`)
- C++20, CMake / ament_cmake, GoogleTest
- Python + [evo](https://github.com/MichaelGrupp/evo) for trajectory analysis

## Layout

| Package | Purpose |
|---------|---------|
| `diffbot_core` | Header-only C++ library: ROS-independent, unit-tested building blocks |

More packages are added as the project grows.

## Build

```bash
source /opt/ros/lyrical/setup.bash
mkdir -p ~/diffbot_ws/src && cd ~/diffbot_ws/src
git clone <this-repo-url> diffbot
cd ~/diffbot_ws
colcon build --symlink-install
colcon test && colcon test-result --verbose
```

## License

Apache-2.0, see [LICENSE](LICENSE).

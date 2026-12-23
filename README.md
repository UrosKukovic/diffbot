# diffbot

[![CI](https://github.com/UrosKukovic/diffbot/actions/workflows/ci.yml/badge.svg)](https://github.com/UrosKukovic/diffbot/actions/workflows/ci.yml)

A ~€50 differential-drive robot (ESP32, wheel encoders, IMU) with a ROS 2 / C++20 software stack:
odometry, EKF sensor fusion, navigation and docking, first in Gazebo and then on real hardware.

> Status: Early development. The ROS-independent C++ core includes tested differential-drive kinematics and odometry integration. The first numerical experiment compares Euler and exact-arc integration. ROS 2 integration and simulation are still in development.

## The question

> How accurately and reliably can a ~€50 robot with cheap sensors localize, navigate and dock,
> and which estimation and design choices actually matter?


| # | Experiment | What is compared | Directory | Results |
|---|------------|------------------|-----------|---------|
| E1 | Euler vs exact-arc | Position error as the number of integration steps increases | `src/diffbot/diffbot_core/experiments/E1_euler_vs_exact_arc` | ![Euler integration error vs number of steps](diffbot_core/experiments/E1_euler_vs_exact_arc/euler_error.svg) |
| E2 | State estimation | Own EKF vs raw odometry vs `robot_localization` (ATE/RPE, NEES/NIS, Q/R sweep, IMU on/off) |
| E3 | Real robot | Calibration, camera rate and dropouts, outlier gating, latency compensation, sim-to-real gap |
| E4 | Docking | Classical controller vs learned policy under added noise and latency |

Ground truth: Gazebo in simulation; an overhead camera with an ArUco marker on the real robot.

## Stack

- ROS 2 Lyrical, Gazebo Jetty (`ros_gz`)
- C++20, CMake / ament_cmake, GoogleTest

## Layout

| Package | Purpose |
|---------|---------|
| `diffbot_core` | C++ library: ROS-independent, unit-tested building blocks |
| `src/diffbot_core/experiments/` | Standalone numerical experiments |


## Build

```bash
source /opt/ros/lyrical/setup.bash
mkdir -p ~/diffbot_ws/src && cd ~/diffbot_ws/src
git clone <this-repo-url> diffbot
cd ~/diffbot_ws
colcon build --symlink-install
colcon test && colcon test-result --verbose
```

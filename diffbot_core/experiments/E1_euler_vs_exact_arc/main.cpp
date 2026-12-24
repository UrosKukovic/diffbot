#include "diffbot_core/odometry.hpp"

#include <iostream>
#include <cmath>
#include <format>
#include <fstream>
#include <numbers>
#include <stdexcept>
#include <vector>

namespace {

struct ExperimentData {
    diffbot_core::Pose2D euler_endpoint;
    diffbot_core::Pose2D exact_arc_endpoint;
    double position_error{};
};

double calculate_position_error(const diffbot_core::Pose2D euler_pose, const diffbot_core::Pose2D exact_arc_pose);

ExperimentData run_experiment_case(int num_steps, diffbot_core::BodyMotion motion);

double calculate_position_error(diffbot_core::Pose2D euler_pose, diffbot_core::Pose2D exact_arc_pose) {
    const double dx = euler_pose.x - exact_arc_pose.x;
    const double dy = euler_pose.y - exact_arc_pose.y;
    return std::hypot(dx, dy);
}

ExperimentData run_experiment_case(const int num_steps, diffbot_core::BodyMotion motion) {
    ExperimentData data;
    diffbot_core::Pose2D pose_e;
    diffbot_core::Pose2D pose_a;

    if (num_steps <= 0) {
        throw std::invalid_argument("Number of steps has to be positive");
    }

    for (int current_step=0;current_step<num_steps;current_step++) {
        pose_e = diffbot_core::integrate_euler(pose_e, motion);
        pose_a = diffbot_core::integrate_exact_arc(pose_a, motion);
    }

    data.euler_endpoint = pose_e;
    data.exact_arc_endpoint = pose_a;
    data.position_error = calculate_position_error(pose_e, pose_a);
    
    return data;
}

} // namespace

int main() {
    const double distance = std::numbers::pi/2;
    const double rotation = std::numbers::pi/2;
    const std::vector<int> steps{1, 2, 4, 8, 16, 32};

    std::ofstream csv("src/diffbot/diffbot_core/experiments/E1_euler_vs_exact_arc/euler_error.csv");
    if (!csv.is_open()) {
        std::cerr << "Failed to open euler_error.csv for writing.\n";
        return 1;
    }

    csv << "steps,position_error,euler_x,euler_y,exact_arc_x,exact_arc_y\n";

    for (const int num_steps : steps) {
        const diffbot_core::BodyMotion motion{distance / num_steps, rotation / num_steps};
        const auto results = run_experiment_case(num_steps, motion);

        csv << std::format(
            "{},{:.12g},{:.12g},{:.12g},{:.12g},{:.12g}\n",
            num_steps,
            results.position_error,
            results.euler_endpoint.x,
            results.euler_endpoint.y,
            results.exact_arc_endpoint.x,
            results.exact_arc_endpoint.y);

        std::cout << std::format(
            "Error (number of steps: {}): {}\nEndpoint Euler: ({}, {})\nEndpoint exact-arc: ({}, {})\n\n",
            num_steps, results.position_error, results.euler_endpoint.x, results.euler_endpoint.y,
            results.exact_arc_endpoint.x, results.exact_arc_endpoint.y);
    }
}

#pragma once

#include <cmath>
#include "atlas/command.hpp"

struct Pose2D {
    double x{0.0};
    double y{0.0};
    double yaw{0.0};
};

inline Pose2D integratePose(Pose2D pose, const Command& applied,double dt_seconds) {
    // Your code: compute the next pose from the original yaw.
    const double yaw = pose.yaw;
    const double distance = applied.linear_velocity*dt_seconds;

    pose.x += distance*std::cos(yaw);
    pose.y += distance * std::sin(yaw);
    pose.yaw += applied.angular_velocity * dt_seconds;
    return pose;
}
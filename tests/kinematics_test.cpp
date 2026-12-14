#include "atlas/kinematics.hpp"
#include <cmath>
#include <iostream>

int main(){
    constexpr double tolerance = 1e-9;
    const Pose2D straight = integratePose(Pose2D{0.0,0.0,0.0}, Command{1.0,0.0}, 1.0);
    if(!(std::abs(straight.x - 1.0) < tolerance &&
        std::abs(straight.y) < tolerance &&
        std::abs(straight.yaw) < tolerance)){
            std::cerr<<"Straight-line case failed.\n";
            return 1;
        }

    constexpr double half_pi = 1.5707963267948966;
    const Pose2D world_frame = integratePose(Pose2D{0.0,0.0,half_pi}, Command{1.0,0.0}, 1.0);
    if(!(std::abs(world_frame.x) < tolerance &&
        std::abs(world_frame.y - 1.0) < tolerance &&
        std::abs(world_frame.yaw - half_pi) < tolerance)){
            std::cerr<<"World frame case failed.\n";
            return 1;
        }

    const Pose2D turn_in_place = integratePose(Pose2D{2.0,3.0,0.0}, Command{0.0,1.0}, 0.5);
    if(!(std::abs(turn_in_place.x - 2.0) < tolerance &&
        std::abs(turn_in_place.y - 3.0) < tolerance &&
        std::abs(turn_in_place.yaw-0.5) < tolerance)){
            std::cerr<<"turn_in_place case failed.\n";
            return 1;
        }
    const Pose2D one_arc_step = integratePose(Pose2D{0.0,0.0,0.0}, Command{1.0,1.0}, 0.1);
    if(!(std::abs(one_arc_step.x - 0.1) < tolerance &&
        std::abs(one_arc_step.y - 0.0) < tolerance &&
        std::abs(one_arc_step.yaw-0.1) < tolerance)){
            std::cerr<<"one_arc_step case failed.\n";
            return 1;
        }

    const Pose2D zero_applied_motion = integratePose(Pose2D{2.0,3.0,0.5}, Command{0.0,0.0}, 0.1);
    if(!(std::abs(zero_applied_motion.x - 2.0) < tolerance &&
        std::abs(zero_applied_motion.y - 3.0) < tolerance &&
        std::abs(zero_applied_motion.yaw-0.5) < tolerance)){
            std::cerr<<"zero_applied_motion case failed.\n";
            return 1;
        }
    }
#pragma once
#include <iostream>
enum class OperatingMode{
    RUNNING,
    FAULT,
    SAFE_STOP,
    DEGRADED, 
    BOOTING,
    READY  
};

struct RobotState{
    OperatingMode mode{OperatingMode::BOOTING};
    double battery_percentage{100.00};
    double linear_velocity{0.0};
    double angular_velocity{0.0};
    bool estop_pressed{false};
};

const char* modeToString(OperatingMode mode){
    switch(mode){
        case OperatingMode::BOOTING:
            return "BOOTING";
        case OperatingMode::RUNNING:
            return "RUNNING";
        case OperatingMode::READY:
            return "READY";
        case OperatingMode::FAULT:
            return "FAULT";
        case OperatingMode::SAFE_STOP:
            return "SAFE_STOP";
        case OperatingMode::DEGRADED:
            return "DEGRADED";        
        }
    return "UNKNOWN";
};

bool transitionTo(RobotState& state, OperatingMode next_mode){
    OperatingMode current_mode = state.mode;
    if (state.estop_pressed){
        state.mode = OperatingMode::SAFE_STOP;
        std::cout << modeToString(current_mode)
                  << " -> "
                  << modeToString(state.mode)
                  << std::endl;
        return true;
    };
    if((current_mode==OperatingMode::BOOTING && next_mode ==OperatingMode::READY)
    ||(current_mode==OperatingMode::READY && next_mode==OperatingMode::RUNNING)){
        state.mode = next_mode;
        std::cout << modeToString(current_mode)
            << " -> "
            << modeToString(state.mode)
            << std::endl;
        return true;
    };
    std::cout << modeToString(current_mode)
        << " -> "
        << modeToString(next_mode)
        << " rejected"
        << std::endl;
    return false;  
};

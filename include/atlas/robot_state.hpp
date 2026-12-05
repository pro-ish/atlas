#pragma once
#include <iostream>
#include "logger.hpp"
#include <string>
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

bool transitionTo(RobotState& state, OperatingMode next_mode, Logger& logger){
    OperatingMode current_mode = state.mode;
    if (state.estop_pressed){
        state.mode = OperatingMode::SAFE_STOP;
        if(current_mode!=state.mode)
            logger.log(LogLevel::WARN, std::string(modeToString(current_mode))+" -> "+std::string(modeToString(state.mode))+"(E-stop pressed)");
        return true;
    };
    if((current_mode==OperatingMode::BOOTING && next_mode ==OperatingMode::READY)
    ||(current_mode==OperatingMode::READY && next_mode==OperatingMode::RUNNING)){
        state.mode = next_mode;
        logger.log(LogLevel::INFO, std::string(modeToString(current_mode))+" -> "+std::string(modeToString(next_mode)));
        return true;
    };

    logger.log(LogLevel::ERROR,std::string(modeToString(current_mode))+" -> "+std::string(modeToString(next_mode)) +" rejected.");
    return false;  
};

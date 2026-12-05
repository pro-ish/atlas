#pragma once
#include "atlas/robot_state.hpp"
#include <set>
#include "atlas/logger.hpp"
#include "fault_code.hpp"
#include <mutex>
#include<iostream>

class FaultManager{
    private:
    std::set<FaultCode> active_faults_;
    RobotState& state_;
    Logger& logger_;
    mutable std::mutex fault_mutex_;
    public:
    FaultManager (RobotState& state, Logger& logger): state_(state),logger_(logger){};    
    ~ FaultManager(){
    std::cout<<"FaultManager object is destroyed."<<std::endl;
    }
    void raiseFault(FaultCode fault){
        std::lock_guard<std::mutex> lock(fault_mutex_);
        auto result = active_faults_.insert(fault);
        if (result.second) {
            logger_.log(
                LogLevel::ERROR,
                std::string("New fault raised: ") + faultCodeToString(fault)
            );
        };
        
        if(state_.mode!=OperatingMode::FAULT&& state_.mode != OperatingMode::SAFE_STOP){
            auto previous_mode =state_.mode;
            state_.mode = OperatingMode::FAULT;
            logger_.log(LogLevel::WARN, std::string("State change:")+modeToString(previous_mode)+std::string(" -> ")+modeToString(state_.mode));
    };
    };

    bool HasFault() const{
        std::lock_guard<std::mutex> lock(fault_mutex_);
        return !active_faults_.empty();
    };

    void clearFault(FaultCode fault){
        std::lock_guard<std::mutex> lock(fault_mutex_);
        auto remove = active_faults_.erase(fault);
        if (remove>0){
            logger_.log(LogLevel::INFO, std::string("FAULT CLEARED: ") + faultCodeToString(fault));}
    };
    };  
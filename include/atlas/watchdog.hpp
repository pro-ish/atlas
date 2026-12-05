#pragma once
#include <chrono>
#include "atlas/sensor.hpp"
#include <string>
#include <functional>
#include "atlas/fault_code.hpp"
#include<iostream>
class Watchdog{
    private:
    std::chrono::milliseconds timeout_;
    std::function<void(FaultCode)> onFault_;
    std::function<void()> onTimeout_;
    public:
    Watchdog (std::chrono::milliseconds timeout): timeout_(timeout)
    {
        }
    ~ Watchdog(){
        std::cout<<"WatchDog object is destroyed."<<std::endl;
        }
    bool hasTimedOut(const SensorReading& reading) const{
        if(!reading.valid){
            return true;
        }
        const auto current_time = std::chrono::steady_clock::now();
        const auto age = current_time - reading.timestamp;
        return age>timeout_;
    }
    void setFaultCallback(std::function<void(FaultCode)> onFault){
        onFault_ = onFault;
    }

    void setTimeoutCallback(std::function<void()> onTimeout){
        onTimeout_ = onTimeout;
    }

    void check(const SensorReading& reading){
        if(hasTimedOut(reading)&& onTimeout_){
            onTimeout_();
            }
    }
};


#include <chrono>
#include<iostream>
#pragma once
struct SensorReading {
    double value{0.0};
    std::chrono::steady_clock::time_point timestamp;
    bool valid{false};
};


class ISensor{
    public:
    virtual SensorReading read() = 0;
    virtual bool healthy()=0;
    virtual ~ISensor() = default;
    
};

class SimulatedDistanceSensor : public ISensor{
    private:
    int read_count{0};
    int freeze_after;
    SensorReading last_reading;

    public:
    SimulatedDistanceSensor (int freeze_after = -1):freeze_after{freeze_after}
    {
        }    
    ~SimulatedDistanceSensor() override{
        std::cout<<"SimulatedDistanceSensor is destroyed."<<std::endl;
    }
    SensorReading read() override{
        const bool should_generate_fresh = (freeze_after<0) || (read_count<=freeze_after);
        
        if (should_generate_fresh){
        last_reading.value = 1.5;
        last_reading.timestamp = std::chrono::steady_clock::now();
        last_reading.valid = true;
        read_count +=1;
        
    }
    return last_reading;
    } 
    bool healthy() override{
        return true;
    }
};


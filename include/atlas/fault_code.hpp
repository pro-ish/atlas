#pragma once
enum class FaultCode{
    NONE,
    SensorTimeout,
    MotorError,
    LowBattery,
    Estop
}; 
inline const char* faultCodeToString(FaultCode fault_code){
    switch(fault_code){
        case FaultCode::NONE:
            return "NONE";
        case FaultCode::SensorTimeout:
            return "SensorTimeout";
        case FaultCode::MotorError:
            return "MotorError";
        case FaultCode::LowBattery:
            return "LowBattery";
        case FaultCode::Estop:
            return "Estop";    
        }
    return "UNKNOWN";
};
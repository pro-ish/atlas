#include "atlas/robot_state.hpp"

enum class FaultCode{
    NONE,
    SensorTimeout,
    MotorError,
    LowBattery,
    Estop
};

class FaultManager{
    private:
    FaultCode active_fault_{FaultCode::NONE};
    RobotState& state_;
    public:
    FaultManager (RobotState& state): state_(state){};    
    void raiseFault(FaultCode fault){
        active_fault_ = fault;
        state_.mode = OperatingMode::FAULT;
    };

    bool HasFault() const{
        return active_fault_!= FaultCode::NONE;
    };

    void clearFault(){
        active_fault_ = FaultCode::NONE;
        state_.mode = OperatingMode::READY;
    };
    };  
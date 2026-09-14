#include <cassert>
#include "atlas/robot_state.hpp"
#include "atlas/fault_manager.hpp"
#include <iostream>

int main(){
    // 1. Default state
    RobotState state1;
    assert(state1.mode ==OperatingMode::BOOTING);

    // 2. Valid transition
    RobotState state2;
    bool accepted = transitionTo(state2, OperatingMode::READY);
    assert(accepted);
    assert(state2.mode==OperatingMode::READY);
    
    //3. Invalid transition
    RobotState state3;
    state3.mode=OperatingMode::SAFE_STOP;
    bool rejected = transitionTo(state3, OperatingMode::RUNNING);
    assert(!rejected);
    assert(state3.mode==OperatingMode::SAFE_STOP);

    //4. Raised fault is visible
    RobotState state4;
    FaultManager fault_manager(state4);
    fault_manager.raiseFault(FaultCode::LowBattery);
    assert(fault_manager.HasFault() && state4.mode == OperatingMode::FAULT);
    std::cout<<"Raised fault is visible"<<std::endl;
    //5. E-stop
    RobotState state5;
    state5.estop_pressed = true;
    bool estop_handled = transitionTo(state5, OperatingMode::RUNNING);
    assert(estop_handled);
    assert(state5.mode==OperatingMode::SAFE_STOP);
    return 0;
};

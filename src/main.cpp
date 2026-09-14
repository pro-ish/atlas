#include "atlas/robot_state.hpp"
#include "atlas/sensor.hpp"
#include "atlas/motor.hpp"
#include "atlas/fault_manager.hpp"
#include "atlas/command.hpp"
#include <iostream>

int main(){
      RobotState state;
      Command command;
      SimulatedDistanceSensor sensor;
      FaultManager fault_manager(state);
      ISensor& sensor_interface = sensor;
      SimulatedMotor motor;
      IMotor& motor_interface = motor;
      transitionTo(state, OperatingMode::READY);
      transitionTo(state, OperatingMode::RUNNING);

      //testing loop
      for(int i=0; i<20; i++){
            command.linear_velocity = 0.1*i;
            command.angular_velocity = 0.05*i;
            
            if (i==10){
                  fault_manager.raiseFault(FaultCode::SensorTimeout);
            }
            if (fault_manager.HasFault()){
                  motor_interface.stop();
            } else {
                  motor_interface.setVelocity(command.linear_velocity); 
            }
            std::cout << "Iteration: " << i << std::endl;
            std::cout << "Mode: " << modeToString(state.mode) << std::endl;
            std::cout << "Command: " << command.linear_velocity << std::endl;
            std::cout << "Motor: " << motor.velocity() << std::endl;
      }

      return 0;
}
/*
    RobotState state;  
    SimulatedDistanceSensor sensor;
    FaultManager fault_manager(state);
    ISensor& sensor_interface = sensor;
    SimulatedSlowMotor motor;
    IMotor& motor_interface = motor;          
    state.mode = OperatingMode::READY;
    std::cout<<"Mode: "<<modeToString(state.mode)<<std::endl;
    std::cout<<"Distance: "<<sensor_interface.read()<<std::endl;
    std::cout << std::boolalpha;    
    std::cout<<"Sensor Healthy: "<<sensor_interface.healthy()<<std::endl;
    motor_interface.setVelocity(2.0);
    std::cout << "Motor Velocity:"<< motor.velocity()<<std::endl;    
    motor_interface.stop();
    std::cout << "Motor Velocity:"<< motor.velocity()<<std::endl;    
    fault_manager.raiseFault(FaultCode::SensorTimeout);
    std::cout<<"Mode: "<<modeToString(state.mode)<<std::endl;
    transitionTo(state, OperatingMode::READY);
    transitionTo(state, OperatingMode::RUNNING);
    state.mode = OperatingMode::SAFE_STOP;
    bool accepted = transitionTo(state, OperatingMode::RUNNING);
    std::cout << "Transition accepted: " << std::boolalpha
          << accepted << std::endl;
    std::cout << "Mode: "
          << modeToString(state.mode)
          << std::endl;
*/
 
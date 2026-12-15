#include "atlas/robot_state.hpp"
#include "atlas/sensor.hpp"
#include "atlas/motor.hpp"
#include "atlas/logger.hpp"
#include "atlas/fault_manager.hpp"
#include "atlas/command.hpp"
#include "atlas/watchdog.hpp"
#include "atlas/thread_guard.hpp"
#include "atlas/kinematics.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <atomic>
#include <mutex>
#include <memory>
#include <stdexcept>
int main(){
      try
      {
            RobotState state;
      Command command;
      Logger logger;
      SimulatedDistanceSensor sensor(5);
      FaultManager fault_manager(state,logger);
      Watchdog watchdog{std::chrono::milliseconds{500}};
      std::atomic<bool> sensor_timeout{false}; 
      watchdog.setTimeoutCallback(
            [&sensor_timeout](){
                  sensor_timeout = true;
            }
      );
      Pose2D pose{};
      constexpr auto tick_period = std::chrono::milliseconds{100};
      constexpr double dt_seconds = std::chrono::duration<double>(tick_period).count();
      std::mutex reading_mutex;
      ISensor& sensor_interface = sensor;
      SensorReading reading= sensor_interface.read(); 
      //SimulatedMotor motor;
      //IMotor& motor_interface = motor;
      std::unique_ptr<IMotor> motor;
      bool slow_mode = true;
      if (slow_mode) {
          motor = std::make_unique<SimulatedSlowMotor>();
      } else {
          motor = std::make_unique<SimulatedMotor>();
      }
      std::atomic<bool> running{true};
      auto thread1 = [&running, &reading, &reading_mutex, &watchdog]() {
            while(running) {
                  SensorReading snapshot;
                  {
                        std::lock_guard<std::mutex> lock(reading_mutex);
                         snapshot = reading;
                  }
                  watchdog.check(snapshot);
            std::cout<<"HEALTH MONITOR ACTIVE\n";
            std::this_thread::sleep_for(std::chrono::milliseconds{200});
            }
            };
      std::thread t1(thread1);
      {
      std::lock_guard<std::mutex> lock(reading_mutex);
      reading = sensor_interface.read();
      }
      ThreadGuard guard(running, t1);
      transitionTo(state, OperatingMode::READY, logger);
      transitionTo(state, OperatingMode::RUNNING, logger);
      logger.log(LogLevel::INFO, "ATLAS initialized.");
      //testing loop
      for(int i=0; i<20; i++){
            SensorReading current_reading = sensor_interface.read();
            {
            std::lock_guard<std::mutex> lock(reading_mutex);
            reading = current_reading; }
            auto now = std::chrono::steady_clock::now();
            auto age = std::chrono::duration_cast<std::chrono::milliseconds>(
            now - current_reading.timestamp);      
            logger.log(
                  LogLevel::INFO,
                  "SENSOR distance=" + std::to_string(current_reading.value) +
                  " valid=" + (current_reading.valid ? "true" : "false") +
                  " age_ms=" + std::to_string(age.count()));
            command.linear_velocity = 0.1*i;
            command.angular_velocity = 0.05*i;
            auto applied = command;
            // if (watchdog.hasTimedOut(reading)){
            // if(!fault_manager.HasFault()){
            //       fault_manager.raiseFault(FaultCode::SensorTimeout);
            //       logger.log(LogLevel::ERROR,"SENSOR_TIMEOUT age_ms="+std::to_string(age.count()));
            //       }
            // };  

            if(sensor_timeout){
                  fault_manager.raiseFault(FaultCode::SensorTimeout);
            }

            if (fault_manager.HasFault()){
                  if (motor->velocity() != 0.0) {
                        logger.log(LogLevel::WARN, "MOTOR safe_stop");
                  }
                  motor->stop();
                  applied = {0.0,0.0};}
            else {
                  motor->setVelocity(command.linear_velocity); 
                  logger.log(LogLevel::INFO,"linear_velocity:"+std::to_string(command.linear_velocity));}
                  applied.linear_velocity = motor->velocity();
            pose = integratePose(pose, applied, dt_seconds);
            logger.log(
                  LogLevel::INFO,
                  "Pose= x:" + std::to_string(pose.x) + "y:"
                  + std::to_string(pose.y) + "yaw:"
                  + std::to_string(pose.yaw)  +
                  " applied linear_velocity=" + std::to_string(applied.linear_velocity) +
            " applied angular velocity="+ std::to_string(applied.angular_velocity));
            logger.log(
            LogLevel::INFO,
            "Iteration: " + std::to_string(i) +
            " | Mode: " + modeToString(state.mode) +
            " | CMD linear: " + std::to_string(command.linear_velocity) +
            " | CMD angular: " + std::to_string(command.angular_velocity) +
            " | Motor simulated_velocity: " + std::to_string(motor->velocity())
            );
            std::this_thread::sleep_for(tick_period);
      }
      return 0;
      }
      catch(const std::exception& e)
      {
            std::cerr << e.what() << '\n';
      }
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
 
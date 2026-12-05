
# ATLAS | Autonomous Robotics Systems

ATLAS is a modular C++ robotics software project focused on building reliable autonomous robotic systems from first principles.

The project explores robot control, software architecture, hardware abstraction, concurrent health monitoring, fault management, and autonomous decision-making.

The long-term objective is to integrate navigation, perception, motion planning, and control into a unified autonomous robotic platform.

## Current Development Status

The current implementation is a simulated robot with a modular control architecture, concurrent health monitoring, and fault-driven safe-stop behavior.

## Core Features

- Modular C++ software architecture
- Robot operating state machine
- Hardware abstraction through sensor and motor interfaces
- Deterministic robot control loop
- Timestamp-based sensor freshness monitoring
- Watchdog-based fault detection
- Callback-driven communication between software components
- Multithreaded health monitoring
- Thread-safe sensor data access using mutexes
- Atomic flags for inter-thread communication
- Structured timestamped logging
- Fault injection and simulated safe-stop behavior
- Unit testing infrastructure

## System Architecture

```mermaid
flowchart TD
    CMD[Motion Command] --> CTRL[Main Control Loop]
    SENSOR[Sensor Interface] --> SNAP[Sensor Snapshot]
    SNAP --> CTRL
    SNAP --> WD[Concurrent Watchdog]
    WD --> EVENT[Fault Notification]
    EVENT --> CTRL
    CTRL --> FM[Fault Manager]
    FM --> STATE[Robot State Machine]
    STATE --> CHECK{Motion Permitted?}
    CTRL --> CHECK
    CHECK -->|Yes| MOTOR[Motor Interface]
    CHECK -->|No| STOP[Safe Stop]
    STOP --> MOTOR
    CTRL --> LOG[Structured Logger]
    FM --> LOG
```

## Robot Operating States

The robot architecture defines the following operating modes:

| State | Description |
|---|---|
| BOOTING | System initialization |
| READY | System initialized and awaiting operation |
| RUNNING | Normal robot operation |
| DEGRADED | Reduced functionality |
| FAULT | Fault detected |
| SAFE_STOP | Motion disabled for safety |

## Concurrency Architecture

ATLAS separates robot control from health monitoring.

### Main Control Thread

- Processes sensor readings
- Evaluates robot operating state
- Executes motion commands
- Handles fault notifications
- Enforces safe-stop behavior

### Health Monitoring Thread

- Monitors sensor freshness
- Detects sensor timeouts
- Communicates fault conditions to the control thread
- Supports controlled thread shutdown

Shared data access is coordinated using mutexes and atomic variables.

## Fault Injection and Validation

A simulated sensor freeze is used to evaluate system behavior under failure conditions.

Test scenario:

1. Initialize the robot.
2. Execute normal motion commands.
3. Freeze sensor updates.
4. Detect stale sensor data through the watchdog.
5. Raise a sensor timeout fault.
6. Transition the robot to FAULT.
7. Stop simulated motor motion.

The objective is to validate fault detection, propagation, and safe-state enforcement across independently designed software components.

## Engineering Principles

ATLAS is developed around the following principles:

- Separation of concerns
- Hardware abstraction
- Loose coupling
- Deterministic behavior
- Explicit state management
- Thread safety
- Resource ownership and RAII
- Fault containment
- System observability
- Test-driven validation

## Repository Structure

```
atlas/
├── include/
│   └── atlas/
│       ├── command.hpp
│       ├── fault_code.hpp
│       ├── fault_manager.hpp
│       ├── logger.hpp
│       ├── motor.hpp
│       ├── robot_state.hpp
│       ├── sensor.hpp
│       └── watchdog.hpp
├── src/
│   └── main.cpp
├── tests/
├── CMakeLists.txt
└── README.md
```

## Build

The repository uses CMake for build configuration.

```bash
git clone https://github.com/pro-ish/atlas.git
cd atlas
cmake -S . -B build
cmake --build build
```

## Development Roadmap

### Phase 1: Robot Software Foundation
- [x] Robot state machine
- [x] Sensor and motor abstraction
- [x] Fault management
- [x] Structured logging
- [x] Watchdog monitoring
- [x] Multithreading
- [x] Thread-safe communication
- [ ] Complete RAII and ownership refactoring
- [ ] Expand automated regression testing

### Phase 2: Mission and Systems Integration
- [ ] Mission execution state machine
- [ ] Simulated station interfaces
- [ ] Docking and transfer handshakes
- [ ] Mission interruption and retry logic
- [ ] Virtual commissioning
- [ ] Mission performance metrics

### Phase 3: Autonomous Navigation
- [ ] Robot kinematics
- [ ] Odometry
- [ ] Localization
- [ ] Path planning
- [ ] Trajectory tracking
- [ ] Feedback control

### Phase 4: Robotics Platform Integration
- [ ] ROS 2 integration
- [ ] Sensor fusion
- [ ] Physics-based simulation
- [ ] Physical robot deployment

## Technology Stack

C++ | CMake | Git | STL | Multithreading | Embedded Systems Concepts

## Project Scope

ATLAS is an independent engineering project under active development. Current functionality is validated in simulation; physical deployment and autonomous navigation are future development objectives.

## Author

Ishani Prabhudesai

Mechanical Engineering | Robotics & Control | Systems Integration

[Portfolio](https://ishaniprabhudesai.org/) | [LinkedIn](https://linkedin.com/in/ishaniprabhudesai/)

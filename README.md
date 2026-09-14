# ATLAS

ATLAS is a modular robotics software project that begins as a deterministic virtual robot and will evolve into an autonomous path-following robot.

## Week 1 Architecture

- Robot state machine
- Command struct
- Sensor interface + simulated sensor
- Motor interface + simulated motor
- Fault manager
- E-stop and safe-stop behavior
- Unit tests
- Deterministic robot loop with fault injection

## System Diagram

```mermaid
flowchart TD
    A[Command] --> B[Application / State Logic]
    B --> C[IMotor]
    C --> D[Simulated Motor]

    E[ISensor] --> B
    B --> F[Fault Manager]
    F --> G[Robot State]

    G --> H{Fault / E-stop?}
    H -- No --> C
    H -- Yes --> I[FAULT / SAFE_STOP]
    I --> J[Motor Stop]

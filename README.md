# PathSweep

PathSweep is an autonomous litter-collecting robot built as a team engineering project at NYU Tandon School of Engineering. An Arduino drives its VEX chassis, infrared and ultrasonic sensors detect its surroundings, and an onboard handheld vacuum collects litter.

I was the project manager, designed and built the chassis, and drafted the Arduino code for the motors, sensors, obstacle avoidance, and cleaning timer.

## Overview

The goal was a robot that could move on its own, avoid obstacles, and collect litter along its way. That meant bringing a mechanical structure, a drive system, sensors, and a vacuum together in one prototype.

## Hardware and software

| Component | Role |
| --- | --- |
| Arduino | Controls the robot |
| VEX motors and wheels | Drive system |
| VEX chassis | Structural base |
| Ultrasonic sensor (1) | Measures distance to obstacles |
| Infrared sensors (2) | Sensing |
| Handheld vacuum | Collects litter |
| 3D-printed shell | Encloses the components |

The robot's software was written for Arduino.

## How it works

The final program design follows a simple loop:

1. Record the start time, then check how long the robot has been running.
2. If the cleaning time is up, stop the motors and end the program.
3. Otherwise, measure the distance ahead with the ultrasonic sensor.
4. If an obstacle is closer than 10 cm, move backward, turn, and continue forward. If not, keep moving forward.

## My contributions

- Served as project manager
- Designed and built the VEX chassis
- Drafted the motor, sensor, obstacle-avoidance, and timer code
- Programmed the motors and wheel movement
- Troubleshot motor direction and movement issues
- Assisted with circuit wiring
- Helped assemble and integrate the physical components

This list covers only my own work. Everything else, including the 3D-printed shell and the circuit design, was part of the wider team project and is not my individual work.

## Technical challenges

**Left and right wheels turning in opposite directions.** During development, the wheels on the left and right sides of the robot rotated in opposite directions. To drive straight, both sides have to push the robot the same way; when they work against each other, a robot tends to turn instead of moving forward. Because the rest of the robot's behavior depended on reliable movement, this was an important problem to work through. I worked on troubleshooting it as part of programming the motors and wheel movement.

## Results

The project produced a physical prototype that brought the chassis, drive system, sensors, and vacuum together. This repository does not report performance measurements.

## Potential improvements

These are ideas for future work, not features of the current robot:

- Measure how reliably the robot collects litter and avoids obstacles, using a repeatable test course
- Add wheel encoders so the robot can correct its own movement
- Test the sensors across different surfaces and lighting conditions

## Repository structure

```
pathsweep/
├── src/      Arduino source code
├── images/   Prototype photographs
└── docs/     Project documentation
```

Source code, photographs, and documents will be added as they are collected.

# PathSweep

PathSweep is an autonomous litter-collecting robot built by a student team at NYU Tandon School of Engineering. It combines an Arduino controller, VEX motors and wheels, and infrared and ultrasonic sensors on a chassis designed for the project.

I was the project manager, designed and built the chassis, and programmed the motors and wheel movement. This repository documents the project and my part in it.

## Overview

The team's goal was a robot that could move on its own and collect litter along its way. That meant bringing three kinds of work together in one prototype: a mechanical structure, a drive system, and sensors for detecting obstacles.

## Hardware and software

| Component | Role |
| --- | --- |
| Arduino | Controls the robot |
| VEX motors and wheels | Drive system |
| Infrared sensors | Sensing |
| Ultrasonic sensor | Sensing |
| Custom chassis | Holds the drive system, electronics, and sensors |

The robot's software was written for Arduino.

## Contributions

PathSweep was a team effort, and the finished robot is the team's collective work.

**What I did**

- Served as project manager
- Designed and built the chassis
- Programmed the motors and wheel movement
- Troubleshot motor direction and movement issues

**What I worked on with teammates**

- Assisted with circuit wiring
- Assembled and integrated the physical components

Parts of the project not listed here, including the rest of the electronics and software, should be credited to the team as a whole.

## Technical challenges

**Motor direction and movement.** The robot did not always move the way the code intended, and I worked on troubleshooting the direction of the motors and the movement of the wheels.

## Results

The team built a physical prototype that brought the chassis, drive system, and sensors together. This repository does not report performance measurements.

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

Source code, photographs, and documents will be added as they are collected and cleared with the team.

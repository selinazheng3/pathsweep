# PathSweep

PathSweep is an autonomous litter-collecting robot built as a team engineering project at NYU Tandon School of Engineering. It drives on a VEX chassis controlled by an Arduino Uno, uses an ultrasonic sensor to avoid obstacles, and picks up litter with an onboard handheld vacuum.

I was the project manager, designed and built the chassis, and drafted the Arduino code.

<img src="images/prototype-front.jpg" alt="PathSweep prototype with green VEX wheels, a round 3D-printed shell, a handheld vacuum, and an ultrasonic sensor on the front" width="480">

## Hardware

| Component | Role |
| --- | --- |
| Arduino Uno | Runs the control program |
| PCA9685-based motor shield | Drives the two motors over I2C |
| VEX motors, wheels, and chassis | Drive system and frame |
| Ultrasonic sensor | Measures the distance to obstacles |
| Two infrared sensors | Can guide the turn direction; disabled in the current code |
| Handheld vacuum | Collects litter |
| 3D-printed shell | Encloses the components |

<img src="images/prototype-back.jpg" alt="PathSweep prototype seen from above and behind, showing the wiring, battery, and vacuum inside the shell" width="480">

## How it works

The program is in [`src/pathsweep/pathsweep.ino`](src/pathsweep/pathsweep.ino). It runs as a state machine:

1. At startup, it turns on the vacuum and starts a five-minute timer.
2. It reads the ultrasonic sensor about every 70 ms and drives forward while the path is clear.
3. If an obstacle is within 10 cm, it stops, reverses for one second, turns for one second, and checks the path again. Turns alternate between right and left.
4. After five minutes, it stops the motors and the vacuum.

To run it, open the sketch in the Arduino IDE, select Arduino Uno, and upload. The only library it uses is `Wire`, which comes with the IDE.

## My contributions

- Managed the project
- Designed and built the VEX chassis
- Drafted the code for the motors, sensors, obstacle avoidance, and timer
- Troubleshot motor direction and wheel movement
- Helped with wiring and final assembly

The 3D-printed shell and the circuit design are the team's work, not mine. Final integration and debugging of the code were also shared with the team.

## Technical challenge

During development, the left and right wheels turned in opposite directions, so the robot could not drive straight. I worked on this while programming the motors. The code has a direction setting for each motor, so either side can be reversed without rewiring.

## Results and next steps

The project produced a physical prototype that combines the chassis, drive system, sensors, and vacuum. We have not published performance measurements.

Possible improvements:

- Measure litter collection and obstacle avoidance on a repeatable test course
- Add wheel encoders so the robot can correct its own movement
- Test and enable the infrared sensors

#include <Wire.h>

const uint8_t ADDR = 0x60;

// PCA9685 registers
const uint8_t MODE1 = 0x00;
const uint8_t MODE2 = 0x01;
const uint8_t PRESCALE = 0xFE;
const uint8_t LED0 = 0x06;

// M1 motor channels
const uint8_t M1_PWM = 8;
const uint8_t M1_IN1 = 10;
const uint8_t M1_IN2 = 9;

// M2 motor channels
const uint8_t M2_PWM = 13;
const uint8_t M2_IN1 = 11;
const uint8_t M2_IN2 = 12;

// SENSOR CONNECTIONS

const int TRIG = 8;
const int ECHO = 12;

const int LEFT_IR = 7;
const int RIGHT_IR = 4;

const int VACUUM = 3;

// MOTOR SETTINGS

const int FORWARD_SPEED = 200;
const int REVERSE_SPEED = 210;
const int TURN_SPEED = 210;
const bool REVERSE_M1 = false;
const bool REVERSE_M2 = false;

// OBSTACLE SETTINGS

const float OBSTACLE_DISTANCE = 10.0;

// Enable after verifying IR sensor outputs.
const bool USE_IR = false;
const int IR_BLOCKED = LOW;

// TIMING

// Five minutes
const unsigned long RUN_TIME = 300000UL;

// Reverse for 1 second
const unsigned long REVERSE_TIME = 1000UL;

// Turn for 1 second
const unsigned long TURN_TIME = 1000UL;

// Pause before changing direction
const unsigned long STOP_TIME = 200UL;

// Ultrasonic reading interval
const unsigned long SENSOR_INTERVAL = 70UL;

unsigned long startTime = 0;
unsigned long stateStart = 0;
unsigned long lastSensorRead = 0;

// ROBOT STATES

enum RobotState {
 CHECKING,
 FORWARD,
 STOP_BEFORE_REVERSE,
 REVERSING,
 STOP_BEFORE_TURN,
 TURN_LEFT,
 TURN_RIGHT,
 FINISHED
};

RobotState state = CHECKING;

bool nextTurnRight = true;
bool selectedRight = true;

// PCA9685 I2C FUNCTIONS

bool writeReg(uint8_t reg, uint8_t value) {
 Wire.beginTransmission(ADDR);
 Wire.write(reg);
 Wire.write(value);
 return Wire.endTransmission() == 0;
}

uint8_t readReg(uint8_t reg) {
 Wire.beginTransmission(ADDR);
 Wire.write(reg);

 if (Wire.endTransmission() != 0) return 0;

 Wire.requestFrom(ADDR, (uint8_t)1);

 if (Wire.available()) return Wire.read();

 return 0;
}

void pwm(uint8_t channel, uint16_t on, uint16_t off) {
 Wire.beginTransmission(ADDR);

 Wire.write(LED0 + 4 * channel);
 Wire.write(on & 0xFF);
 Wire.write((on >> 8) & 0xFF);
 Wire.write(off & 0xFF);
 Wire.write((off >> 8) & 0xFF);

 Wire.endTransmission();
}

void setPin(uint8_t channel, bool high) {
 if (high) {
   pwm(channel, 4096, 0);
 } else {
   pwm(channel, 0, 4096);
 }
}

// INITIALIZE MOTOR SHIELD

bool initializeShield() {
 Wire.begin();

 Wire.beginTransmission(ADDR);
 if (Wire.endTransmission() != 0) return false;

 writeReg(MODE1, 0x00);
 writeReg(MODE2, 0x04);

 delay(10);

 uint8_t oldMode = readReg(MODE1);

 writeReg(MODE1, (oldMode & 0x7F) | 0x10);
 writeReg(PRESCALE, 3);
 writeReg(MODE1, oldMode);

 delay(5);

 writeReg(MODE1, oldMode | 0xA1);

 return true;
}

// MOTOR CONTROL

void motorCommand(
 uint8_t pwmChannel,
 uint8_t in1,
 uint8_t in2,
 int speed,
 bool reversed
) {
 speed = constrain(speed, -255, 255);

 if (reversed) speed = -speed;

 // Disable PWM while changing direction.
 pwm(pwmChannel, 0, 4096);

 if (speed == 0) {
   setPin(in1, false);
   setPin(in2, false);
   return;
 }

 if (speed > 0) {
   setPin(in1, true);
   setPin(in2, false);
 } else {
   setPin(in1, false);
   setPin(in2, true);
 }

 uint16_t duty =
   map(abs(speed), 0, 255, 0, 4095);

 pwm(pwmChannel, 0, duty);
}

void drive(int leftSpeed, int rightSpeed) {
 motorCommand(M1_PWM, M1_IN1, M1_IN2,
              leftSpeed, REVERSE_M1);

 motorCommand(M2_PWM, M2_IN1, M2_IN2,
              rightSpeed, REVERSE_M2);
}

void forward() {
 drive(FORWARD_SPEED, FORWARD_SPEED);
}

void backward() {
 drive(-REVERSE_SPEED, -REVERSE_SPEED);
}

void turnLeft() {
 drive(-TURN_SPEED, TURN_SPEED);
}

void turnRight() {
 drive(TURN_SPEED, -TURN_SPEED);
}

void stopMotors() {
 drive(0, 0);
}

// ULTRASONIC SENSOR

float readDistance() {
 digitalWrite(TRIG, LOW);
 delayMicroseconds(5);

 digitalWrite(TRIG, HIGH);
 delayMicroseconds(10);
 digitalWrite(TRIG, LOW);

 unsigned long duration =
   pulseIn(ECHO, HIGH, 25000UL);

 if (duration == 0) return -1;

 float distance =
   duration * 0.0343 / 2.0;

 if (distance < 2 || distance > 400) return -1;

 return distance;
}

// CHOOSE TURN DIRECTION

bool chooseRight() {
 if (USE_IR) {
   bool leftBlocked =
     digitalRead(LEFT_IR) == IR_BLOCKED;

   bool rightBlocked =
     digitalRead(RIGHT_IR) == IR_BLOCKED;

   if (leftBlocked && !rightBlocked) return true;
   if (rightBlocked && !leftBlocked) return false;
 }

 bool result = nextTurnRight;
 nextTurnRight = !nextTurnRight;

 return result;
}

// STATE MANAGEMENT

void setState(RobotState newState) {
 state = newState;
 stateStart = millis();
}

// OBSTACLE AVOIDANCE

void beginAvoidance() {
 selectedRight = chooseRight();

 stopMotors();
 setState(STOP_BEFORE_REVERSE);

 Serial.println("OBSTACLE DETECTED");
 Serial.println("MOTORS STOPPED");
}

// FIVE-MINUTE STOP

void finishRobot() {
 stopMotors();
 digitalWrite(VACUUM, LOW);

 setState(FINISHED);

 Serial.println("5 MINUTES COMPLETE");
 Serial.println("ROOMBA STOPPED");
}

// SETUP

void setup() {
 Serial.begin(9600);

 pinMode(TRIG, OUTPUT);
 pinMode(ECHO, INPUT);
 digitalWrite(TRIG, LOW);

 pinMode(LEFT_IR, INPUT);
 pinMode(RIGHT_IR, INPUT);

 pinMode(VACUUM, OUTPUT);
 digitalWrite(VACUUM, LOW);

 if (!initializeShield()) {
   Serial.println("MOTOR SHIELD NOT DETECTED");
   while (true) delay(100);
 }

 stopMotors();

 delay(500);

 startTime = millis();
 lastSensorRead = millis() - SENSOR_INTERVAL;

 digitalWrite(VACUUM, HIGH);

 setState(CHECKING);

 Serial.println("ROOMBA STARTED");
}

// MAIN LOOP

void loop() {
 if (state == FINISHED) return;

 // Five-minute timer always takes priority.
 if (millis() - startTime >= RUN_TIME) {
   finishRobot();
   return;
 }

 unsigned long now = millis();

 // STEP 1: STOP BEFORE REVERSING
 if (state == STOP_BEFORE_REVERSE) {
   if (now - stateStart >= STOP_TIME) {
     backward();
     setState(REVERSING);

     Serial.println("BOTH MOTORS REVERSING");
   }
   return;
 }

 // STEP 2: MOVE BACKWARD
 if (state == REVERSING) {
   if (now - stateStart >= REVERSE_TIME) {
     stopMotors();
     setState(STOP_BEFORE_TURN);

     Serial.println("REVERSE COMPLETE");
   }
   return;
 }

 // STEP 3: STOP BEFORE TURNING
 if (state == STOP_BEFORE_TURN) {
   if (now - stateStart >= STOP_TIME) {
     if (selectedRight) {
       turnRight();
       setState(TURN_RIGHT);
       Serial.println("TURNING RIGHT");
     } else {
       turnLeft();
       setState(TURN_LEFT);
       Serial.println("TURNING LEFT");
     }
   }
   return;
 }

 // STEP 4: COMPLETE TURN
 if (state == TURN_LEFT || state == TURN_RIGHT) {
   if (now - stateStart >= TURN_TIME) {
     stopMotors();
     setState(CHECKING);

     lastSensorRead =
       millis() - SENSOR_INTERVAL;

     Serial.println("TURN COMPLETE");
     Serial.println("CHECKING PATH AGAIN");
   }
   return;
 }

 // STEP 5: READ ULTRASONIC SENSOR
 if (now - lastSensorRead < SENSOR_INTERVAL) {
   return;
 }

 lastSensorRead = now;

 float distance = readDistance();

 Serial.print("Distance: ");

 if (distance < 0) {
   Serial.println("NO ECHO");

   if (state == CHECKING) {
     stopMotors();
   }

   return;
 }

 Serial.print(distance, 1);
 Serial.println(" cm");

 // STEP 6: DETECT OBSTACLE
 if (distance <= OBSTACLE_DISTANCE) {
   beginAvoidance();
   return;
 }

 // STEP 7: MOVE FORWARD IF CLEAR
 if (state != FORWARD) {
   forward();
   setState(FORWARD);

   Serial.println("MOVING FORWARD");
 }
}

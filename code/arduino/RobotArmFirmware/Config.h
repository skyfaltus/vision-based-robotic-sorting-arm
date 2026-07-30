#include "pins_arduino.h"
#ifndef CONFIG_H
#define CONFIG_H

// Joint 1
const int J1_STEP_PIN = 2;
const int J1_DIR_PIN = 3;
const int J1_HALL_PIN = A0; // sensor pin
const float J1_MAX_SPEED = 1700; // maximum steps per second
const float J1_HOME_SPEED = -250; // the speed at which the motor moves when approaching its sensor during homing.
const float J1_MAX_ACCELERATION = 800; // maximum aceleration per second
const double J1_STEPS_PER_DEGREE = 50.1960784313725490197; // calculated with the formula: (gear ratio * (360 / degrees per step (1.8)) * microstep setting (16)) / 360
const double J1_HOMING_OFFSET_ANGLE = 101.8; // how many degrees to move to center after sensor is detected
const float J1_BACKOFF_ANGLE = 35; // if sensor is triggered at startup (before homing) back up by this many degrees

// Joint 2
const int J2_STEP_PIN = 4;
const int J2_DIR_PIN = 5;
const int J2_HALL_PIN = A1;
const float J2_MAX_SPEED = 1200;
const float J2_HOME_SPEED = -100;
const float J2_MAX_ACCELERATION = 800;
const double J2_STEPS_PER_DEGREE = 53.33333333333333333333;
const double J2_HOMING_OFFSET_ANGLE = 20;
const float J2_BACKOFF_ANGLE = 15;

// Joint 3
const int J3_STEP_PIN = 6;
const int J3_DIR_PIN = 7;
const int J3_HALL_PIN = A2;
const float J3_MAX_SPEED = 1000;
const float J3_HOME_SPEED = 100;
const float J3_MAX_ACCELERATION = 800;
const double J3_STEPS_PER_DEGREE = 56.11111111111111111111;
const double J3_HOMING_OFFSET_ANGLE = 8;
const float J3_BACKOFF_ANGLE = -12;

// Joint 4
const int J4_STEP_PIN = 8;
const int J4_DIR_PIN = 9;
const int J4_HALL_PIN = A3;
const float J4_MAX_SPEED = 470;
const float J4_HOME_SPEED = -400;
const float J4_MAX_ACCELERATION = 500 * 1.12;
const double J4_STEPS_PER_DEGREE = 46.66666666666666666667;
const double J4_HOMING_OFFSET_ANGLE = 110;
const float J4_BACKOFF_ANGLE = 20;

// Joint 5
const int J5_STEP_PIN = 10;
const int J5_DIR_PIN = 11;
const int J5_HALL_PIN = A4;
const int J5_ENABLE_PIN = 13;
const float J5_HOME_SPEED = -400;
const double J5_STEPS_PER_DEGREE = 41.666666666666666666667;
const float J5_MAX_SPEED = 800;
const float J5_MAX_ACCELERATION = 500;
const double J5_HOMING_OFFSET_ANGLE = 64;
const float J5_BACKOFF_ANGLE = -15;


// Gripper
const int GRIPPER_PIN = 12;
const int GRIPPER_OPEN_ANGLE = 108;
const int GRIPPER_CLOSED_ANGLE = 80;

//shared
const unsigned long HOME_DELAY = 500; // time after sensor is detected (during homing) and when it goes to its zero position via its offset



#endif
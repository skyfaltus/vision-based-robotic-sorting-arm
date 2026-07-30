#ifndef JOINT_H
#define JOINT_H

#include <AccelStepper.h>
#include <Arduino.h>
#include "Config.h"

// state machine for joint, each phase of homing has its own state for easy transtions in update
enum JointState {
  IDLE,
  MOVING,
  HOMING_APPROACH,
  HOMING_BACKOFF,
  HOME_WAITING,
  HOMING_OFFSET
};

// each of the 5 joints are its own object 
class Joint {

  private:

    double stepsPerDegree;
    int hallPin;
    bool homed;
    float maxSpeed;
    float homeSpeed;
    float acceleration;
    float homingOffsetAngle;
    float backoffAngle;
    unsigned long homingWaitTime;

    JointState state;
    // using the accelstepper library for movements
    AccelStepper motor;

  public:

    Joint(int stepPin, int dirPin, int hallPin, double stepsPerDegree, float maxSpeed, float homeSpeed, float acceleration, float homingOffsetAngle, float backoffAngle);

    // handles the state machine of this joint
    void update();

    // converts degrees to steps using the conversion factor in config
    long degreesToSteps(double degrees);

    // converts steps to degrees using the conversion factor in config
    double stepsToDegrees(long steps);

    // changes the state to MOVING triggering the update move function through update()
    void move(double degrees);

    // a nonblocking function that moves the motor to its target specified through move()
    void updateMove();

    // homing functions

    // changes the state to MOVING_OFFSET, called automatically by update()
    void moveOffset(double degrees);

    // changes the state to HOMING_BACKOFF, this is used when a sensor is triggered at startup and the joint needs to backaway from the sensor before it starts homing
    void moveBackoff(double degrees);

    // initializes and starts the homing sequence
    void home();

    // non blocking function that moves the joint at a constant speed until it reaches its sensor
    void updateHomeApproach();

    // getters

    bool isHomed();

    bool isBusy();

    double getPosition();

    double getMaxSpeed();

    double getAcceleration();

    // setters

    void setMaxSpeed(double speed);

    void setAcceleration(double accel);

    // resets speed and acceleration
    void restoreDefaults();


};


#endif
#include "Arduino.h"
#include "Joint.h"


Joint::Joint(int stepPin, int dirPin, int hallPin, double stepsPerDegree, float maxSpeed, float homeSpeed, float acceleration, float homingOffsetAngle, float backoffAngle)
  : motor(AccelStepper::DRIVER, stepPin, dirPin),
  state(IDLE),
  hallPin(hallPin),
  stepsPerDegree(stepsPerDegree),
  homed(false),
  maxSpeed(maxSpeed),
  homeSpeed(homeSpeed),
  acceleration(acceleration),
  homingOffsetAngle(homingOffsetAngle),
  backoffAngle(backoffAngle) {

  pinMode(hallPin, INPUT_PULLUP);

  motor.setMaxSpeed(maxSpeed);
  motor.setAcceleration(acceleration);
}

// calls relevant functions based on the current state
void Joint::update() {

  // for all movement that uses acceleration, call the move function repeatedly
  if(state == MOVING || state == HOMING_OFFSET || state == HOMING_BACKOFF) {
    updateMove();
  }

  // homing approach has its own dedicated move function that has no acceleration
  else if(state == HOMING_APPROACH) {
    updateHomeApproach();
  }

  // if delay is active wait and once complete start the offset
  else if(state == HOME_WAITING) {
    if(millis() - homingWaitTime >= HOME_DELAY) {
      moveOffset(homingOffsetAngle);
    }
  }
}

long Joint::degreesToSteps(double degrees) {
  return round(degrees * stepsPerDegree);
}

double Joint::stepsToDegrees(long steps) {
  return steps / stepsPerDegree;
}

void Joint::move(double degrees) {
  motor.moveTo(degreesToSteps(degrees));
  state = MOVING;
}

// moves the joint, finializing homing if state is HOMING_OFFSET (last homing state) and its reached its distance
void Joint::updateMove() {
  motor.run();
  if(motor.distanceToGo() == 0) {
    if(state == HOMING_OFFSET) {
      homed = true;
      // set the reference point here
      motor.setCurrentPosition(0);
      state = IDLE;
    }
    else if(state == HOMING_BACKOFF) {
      motor.setSpeed(homeSpeed);
      state = HOMING_APPROACH;
    }
    else {
      state = IDLE;
    }
  }
}

void Joint::moveOffset(double degrees) {
  motor.move(degreesToSteps(degrees));
  state = HOMING_OFFSET;
}

void Joint::moveBackoff(double degrees) {
  motor.move(degreesToSteps(degrees));
  state = HOMING_BACKOFF;
}

void Joint::home() {

  // ignore if already homed or if the joint is busy (to avoid repeated calls)
  if(homed || state != IDLE) {
    return;
  }

  motor.setSpeed(homeSpeed);

  // if the sensor is already triggered backoff
  if(!digitalRead(hallPin)) {
    moveBackoff(backoffAngle);
  } 
  
  else {
    state = HOMING_APPROACH;
  }
}


void Joint::updateHomeApproach() {
  if(digitalRead(hallPin)) {
    motor.runSpeed();
  }

  else {
    // record current time in homingWaitTime
    homingWaitTime = millis();
    state = HOME_WAITING;
  }
}

bool Joint::isHomed() {
  return homed;
}

bool Joint::isBusy() {
  return state != IDLE;
}

double Joint::getPosition() {
  return motor.currentPosition();
}

double Joint::getMaxSpeed() {
  return maxSpeed;
}

double Joint::getAcceleration() {
  return acceleration;
}

void Joint::setMaxSpeed(double speed) {
  motor.setMaxSpeed(speed);
}

void Joint::setAcceleration(double accel) {
  motor.setAcceleration(accel);
}

void Joint::restoreDefaults() {
  motor.setMaxSpeed(maxSpeed);
  motor.setAcceleration(acceleration);
}





 




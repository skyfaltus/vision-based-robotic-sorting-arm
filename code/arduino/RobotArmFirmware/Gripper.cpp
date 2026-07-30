#include "Gripper.h"

Gripper::Gripper(int pin, int openAngle, int closedAngle)
  : pin(pin), openAngle(openAngle), closedAngle(closedAngle) {

  }

// initialize the servo and command to open position
void Gripper::begin() {
  servo.attach(pin);
  open();
}

// open servo
void Gripper::open() {
  servo.write(openAngle);
}

// close servo
void Gripper::close() {
  servo.write(closedAngle);
}

// set servo to a custom angle
void Gripper::setAngle(int angle) {
  servo.write(angle);
}
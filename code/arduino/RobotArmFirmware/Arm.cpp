#include "Arm.h"
#include "MotionMath.h"
#include "Gripper.h"

Arm::Arm(Joint& j1, Joint& j2, Joint& j3, Joint& j4, Joint& j5, int gripperPin, int gripperOpenAngle, int gripperClosedAngle)
  : j1(j1), j2(j2), j3(j3), j4(j4), j5(j5), gripper(gripperPin, gripperOpenAngle, gripperClosedAngle) {

  joints[0] = &j1;
  joints[1] = &j2;
  joints[2] = &j3;
  joints[3] = &j4;
  joints[4] = &j5;
  
}

// calls the indivial joint's update()
void Arm::update() {
  
  if(!isHomed()) {
    home();
  }

  for(int i = 0; i < 5; i++) {
    joints[i] -> update();
  }

  if(!isBusy()) {
    restoreDefaults();
  }
  
}

// homes the joints in the correct order
void Arm::home() {

  j1.home();
  j2.home();
  j4.home();

  // joints 2 and 4 need to wait on others to finish first

  if (j2.isHomed()) {
    j3.home();
  }

  if (j4.isHomed()) {
      j5.home();
  }
}

// executes coordinated movement of joints to a "pose"
void Arm::moveTogether(double j1Degree, double j2Degree, double j3Degree, double j4Degree, double j5Degree) {

    // due to hardware, j5 inherits the opposite of j4's movement so it needs to compensate by moving with it
    double j5EffectiveDegree = j5Degree + j4Degree;

    // create a array of the degrees
    double degrees[5] = {j1Degree, j2Degree, j3Degree, j4Degree, j5EffectiveDegree};
    // will store the distance each joint needs to cover in steps
    double distToCover[5];
    // time it will take each joint to reach its target
    double timeToPos[5];
    // new calibrated speeds to ensure all motors reach their respective target positions at the same time
    double adjustedSpeed[5];

    // convert degrees to steps and feed into timeToPos to get the time it will take to reach its target
    for(int i = 0; i < 5; i++) {
      distToCover[i] = abs(joints[i] -> degreesToSteps(degrees[i]) - joints[i] -> getPosition());
      timeToPos[i] = moveTime(distToCover[i], joints[i] -> getMaxSpeed(), joints[i] -> getAcceleration());
    }

    // find the largest timeToPos and designate that as maxTime
    double maxTime = timeToPos[0];
    for(int i = 1; i < 5; i++) {
      if(timeToPos[i] > maxTime) {
        maxTime = timeToPos[i];
      }
    }

    // no movement needed
    if(maxTime == 0) {
      return;
    }

    // next find and set calibrated speeds and start moving 
    for(int i = 0; i < 5; i++) {
      adjustedSpeed[i] = speedForTime(distToCover[i], joints[i] -> getAcceleration(), maxTime);
      joints[i] -> setMaxSpeed(adjustedSpeed[i]);
      joints[i] -> move(degrees[i]);
    }

}

void Arm::startGripper() {
  gripper.begin();
}

// if any joint isn't homed then the whole arm isn't homed
bool Arm::isHomed() {
  for(int i = 0; i < 5; i++) {
    if(!joints[i] -> isHomed()) {
      return false;
    }
  }
  return true;
}

// if any joint is not idle then return true
bool Arm::isBusy() {
  for(int i = 0; i < 5; i++) {
    if(joints[i] -> isBusy()) {
      return true;
    }
  }
  return false;
}

void Arm::restoreDefaults() {
  for(int i = 0; i < 5; i++) {
    joints[i] -> restoreDefaults();
  }
}

void Arm::openGripper() {
  gripper.open();
}

void Arm::closeGripper() {
  gripper.close();
}





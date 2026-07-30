#ifndef ARM_H
#define ARM_H

#include "Joint.h"
#include "Gripper.h"

// coordinates a collection of joints
class Arm {

  private:

    Joint& j1;
    Joint& j2;
    Joint& j3;
    Joint& j4;
    Joint& j5;

    Gripper gripper;

    // array of joint pointers
    Joint* joints[5];

  public:

  Arm(Joint& j1, Joint& j2, Joint& j3, Joint& j4, Joint& j5, int gripperPin, int gripperOpenAngle, int gripperClosedAngle);

  // a nonblocking function that runs continuasly
  void update();

  // initiates the homing sequence
  void home();

  // main movement function, corrdinates movement of all joints so that move times are aligned
  void moveTogether(double j1Degree, double j2Degree, double j3Degree, double j4Degree, double j5Degree);

  // wrapper functions
  void startGripper();

  void openGripper();

  void closeGripper();

  bool isHomed();

  bool isBusy();

  void restoreDefaults();

};


#endif
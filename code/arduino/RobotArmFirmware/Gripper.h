#ifndef GRIPPER_H
#define GRIPPER_H

#include <Servo.h>

class Gripper {

  private:
    Servo servo;
    int pin;
    int openAngle;
    int closedAngle; 

  public:
    Gripper(int pin, int openAngle, int closedAngle);

    // initializes and sets gripper to an open position
    void begin();
    // opens the gripper
    void open();
    // closes the gripper
    void close();
    // sets the gripper to a custom angle
    void setAngle(int angle);
};


#endif
#ifndef STEP_H
#define STEP_H

// enum to store gripper state
enum GripperState {
    GRIPPER_NONE,
    GRIPPER_OPEN,
    GRIPPER_CLOSE
};

// a struct that represents a single "pose"
struct Step {
  
  // joint angles in degreees
  double j1;
  double j2;
  double j3;
  double j4;
  double j5;

  // how long to hold the pose for
  unsigned long holdMs;
  // the state that the gripper will take at the end of the pose
  GripperState gripperState;
  

};


#endif
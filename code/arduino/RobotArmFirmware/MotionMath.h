#ifndef MOTION_MATH_H
#define MOTION_MATH_H

// finds the time it would take to complete a move, factors in the time for acceleration, works for both triangular and trapezoidal profiles
double moveTime(double distToCover, double maxSpeed, double accel);
// finds the speed at which a motor needs to move to get to its destination at a certain time
double speedForTime(double distToCover, double accel, double maxTime);

#endif
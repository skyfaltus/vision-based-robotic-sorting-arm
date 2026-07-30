#include "MotionMath.h"
#include <math.h>

// calculates the time it takes to cover given distance
double moveTime(double distToCover, double maxSpeed, double accel) {
  // no moving, no time
  if (distToCover <= 0) {
    return 0.0;
  } 

  // rampsDist holds how much travel is done during acceleration (slopes of trapezoid) 
  // uses v^2 = 2ad kinematic equation
  // distance covered during accel AND decel 
  double rampDist = (maxSpeed * maxSpeed) / accel;
  // if distance during acceleration is >= distance to cover then it will be a triangular profile instead of trapezoidal
  if (rampDist >= distToCover) {
    // to find the time use the kinematic equation d = 1/2(a)(t)^2 which is doubled since it it symmetric profile
    return 2.0 * sqrt(distToCover / accel);
    // case where it is indeed a trapezoidal profile
  } else {
    // v = at
    double timeToAccel = maxSpeed / accel;
    // find remaining distance out of acceleration and do d=vt
    double timeDuringMaxSpeed = (distToCover - rampDist) / maxSpeed;
    // return the total time spent
    return 2.0 * timeToAccel + timeDuringMaxSpeed;
  }
}

// finds the neccesary max speed a joint must have to reach its target in a certain duration 
double speedForTime(double distToCover, double accel, double maxTime) {
  // no distance, no speed
  if (distToCover <= 0) {
    return 0.0;
  }

  // can asssume will always be a trapezoidal profile because max speed will be adjusted until no longer triangular
  // solve for v
  // use the quadratic formula
  double discriminant = (accel * maxTime) * (accel * maxTime) - 4.0 * accel * distToCover;
  // make sure disc is greater than 0
  if (discriminant < 0) discriminant = 0; 
  // take the negative root
  return (accel * maxTime - sqrt(discriminant)) / 2.0;
}
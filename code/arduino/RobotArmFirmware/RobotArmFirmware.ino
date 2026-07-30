#include <ArduinoJson.h>
#include "Joint.h"
#include "Arm.h"
#include "Sequencer.h"
#include "Step.h"
#include "Config.h"

// instantiate joint objects

Joint j1(
  J1_STEP_PIN,
  J1_DIR_PIN,
  J1_HALL_PIN,
  J1_STEPS_PER_DEGREE,
  J1_MAX_SPEED,
  J1_HOME_SPEED,
  J1_MAX_ACCELERATION,
  J1_HOMING_OFFSET_ANGLE,
  J1_BACKOFF_ANGLE
);

Joint j2(
  J2_STEP_PIN,
  J2_DIR_PIN,
  J2_HALL_PIN,
  J2_STEPS_PER_DEGREE,
  J2_MAX_SPEED,
  J2_HOME_SPEED,
  J2_MAX_ACCELERATION,
  J2_HOMING_OFFSET_ANGLE,
  J2_BACKOFF_ANGLE
);

Joint j3(
  J3_STEP_PIN,
  J3_DIR_PIN,
  J3_HALL_PIN,
  J3_STEPS_PER_DEGREE,
  J3_MAX_SPEED,
  J3_HOME_SPEED,
  J3_MAX_ACCELERATION,
  J3_HOMING_OFFSET_ANGLE,
  J3_BACKOFF_ANGLE
);

Joint j4(
  J4_STEP_PIN,
  J4_DIR_PIN,
  J4_HALL_PIN,
  J4_STEPS_PER_DEGREE,
  J4_MAX_SPEED,
  J4_HOME_SPEED,
  J4_MAX_ACCELERATION,
  J4_HOMING_OFFSET_ANGLE,
  J4_BACKOFF_ANGLE
);

Joint j5(
  J5_STEP_PIN,
  J5_DIR_PIN,
  J5_HALL_PIN,
  J5_STEPS_PER_DEGREE,
  J5_MAX_SPEED,
  J5_HOME_SPEED,
  J5_MAX_ACCELERATION,
  J5_HOMING_OFFSET_ANGLE,
  J5_BACKOFF_ANGLE
);

// instantiate arm object
Arm arm(j1, j2, j3, j4, j5, GRIPPER_PIN, GRIPPER_OPEN_ANGLE, GRIPPER_CLOSED_ANGLE);

Sequencer sequencer(arm);

// bool that turns true once homing is done and signals that the sequencer is ready to recieve the first step
bool armReady = false;

// parse a line of json, output is put into outstep, the function returns boolean which represents success/failure to parse
bool parseStep(const String& line, Step& outStep) {


  // arduinoJson object
  JsonDocument doc; 
  

  DeserializationError err = deserializeJson(doc, line);
  if(err) {
    // bad JSON so the caller should ignore this line
    return false; 
  }
  
  // set the variables of outstep directly, using 0.0 as the default value
  outStep.j1 = doc["j1"] | 0.0;
  outStep.j2 = doc["j2"] | 0.0;
  outStep.j3 = doc["j3"] | 0.0;
  outStep.j4 = doc["j4"] | 0.0;
  outStep.j5 = doc["j5"] | 0.0;
  outStep.holdMs = doc["hold"] | 0UL; // 0 typed in unsigned long

  const char* gripper = doc["gripper"] | "none";
  // use the string compare method for const char*
  if(strcmp(gripper, "open") == 0) {
    outStep.gripperState = GRIPPER_OPEN;
  } else if(strcmp(gripper, "close") == 0) {
    outStep.gripperState = GRIPPER_CLOSE;
  } else {
    outStep.gripperState = GRIPPER_NONE;
  }

  return true;
}



void setup() {

  // open serial at 9600 baud rate
  Serial.begin(9600);
  // delay to let arduino boot 
  delay(2000);

  // initialize homing
  arm.home();
  // connect to gripper
  arm.startGripper();
  
}

void loop() {

  // update each joint in the arm
  arm.update();
  // update the sequencer to check if next step needs to be taken
  sequencer.update();

  // if the arm is homed and is not busy then it is ready for its next step, sending ready lets the sender know it needs to send the next line of json
  if(!armReady) {
    if(arm.isHomed()) {
      armReady = true;
      Serial.println("ready");
    }



    
    return;
  }

  // if the sequencer is ready then a line is read, and a new step is created and run
  if(sequencer.isReadyForNext() && Serial.available()) {
    String line = Serial.readStringUntil('\n');
    Step step;
    if(parseStep(line, step)) {
      sequencer.runStep(step);
    }
  }
}


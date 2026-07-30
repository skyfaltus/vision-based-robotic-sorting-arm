#include "Sequencer.h"

Sequencer::Sequencer(Arm& arm)
  : arm(arm), sequencerState(SEQ_IDLE), holdStartTime(0) {
}

// execute the current step
void Sequencer::runStep(const Step& step) {

  currentStep = step;
  arm.moveTogether(step.j1, step.j2, step.j3, step.j4, step.j5);
  sequencerState = SEQ_MOVING;
}

// manages the state machine
void Sequencer::update() {

  if(sequencerState == SEQ_IDLE) {
    return;
  }

  // if arm is finished moving then open/close the gripper
  if(sequencerState == SEQ_MOVING) {
    if(!arm.isBusy()) {

      if(currentStep.gripperState == GRIPPER_OPEN) {
        arm.openGripper();
      } else if(currentStep.gripperState == GRIPPER_CLOSE) {
        arm.closeGripper();
      }

      // record current time in holdStartTime
      holdStartTime = millis();
      // switch to holding state
      sequencerState = SEQ_HOLDING;
    }
  } 

  else if(sequencerState == SEQ_HOLDING) {
    
    // keep checking whether it is time to end the hold
    if(millis() - holdStartTime >= currentStep.holdMs) {
      // once the hold is over, print ready to serial to have the next step delivered
      sequencerState = SEQ_IDLE;
      Serial.println("ready");
      
    }
  }
}

// if idle then ready for next step
bool Sequencer::isReadyForNext() {
  return sequencerState == SEQ_IDLE;
}





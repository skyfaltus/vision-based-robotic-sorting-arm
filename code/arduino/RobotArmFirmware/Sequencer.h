#ifndef SEQUENCER_H
#define SEQUENCER_H

#include "Arm.h"
#include "Step.h"

// state machine for sequencer
enum SequencerState {
  SEQ_IDLE,
  SEQ_MOVING,
  SEQ_HOLDING,
};

// the sequencer manages the playback of the different steps
class Sequencer {

  private:
    Arm& arm;
    Step currentStep;
    SequencerState sequencerState;

    unsigned long holdStartTime;

  public:

    Sequencer(Arm& arm);
    // execute current step
    void runStep(const Step& step);
    // manage states
    void update();
    // check if ready for next step
    bool isReadyForNext();

};

#endif
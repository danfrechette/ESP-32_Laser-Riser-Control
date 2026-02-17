#include "stepper_driver.h"
DebugLogger loggerStepBy;

extern MessageBuilder Msg;
StepByState stepByState = STEPBY_IDLE;

extern StepByState stepByState;

StepByState getStepByState() {
    return stepByState;
}

const char* stepBy_StateToString(StepByState state) {
    switch (state) {
        case STEPBY_IDLE:        return "STEPBY_IDLE";
        case STEPBY_MOVING_UP:   return "STEPBY_MOVING_UP";
        case STEPBY_MOVING_DOWN: return "STEPBY_MOVING_DOWN";
        default:                 return "UNKNOWN_STATE";
    }
}

void Step_By_Distance(bool up, double mm) {
    if (mm <= 0) {
        loggerStepBy.ColMsg("No-op move", ANSIColor::YELLOW);
        stepByState = STEPBY_IDLE;
        return;
    }

    Msg.add("Working");
    oled.showText(Msg.c_str(), 2, 0,0);
    Msg.clear();

    long steps = stepsByDistance(mm);
    if (!up) steps = -steps;

    FastMovement();

    gStepper.moveTo(gStepper.currentPosition() + steps);
    stepByState = up ? STEPBY_MOVING_UP : STEPBY_MOVING_DOWN;

    loggerStepBy.ColMsg(stepBy_StateToString(stepByState), ANSIColor::BRIGHT_MAGENTA);
}

void processStepByRoutine() {
    if (stepByState == STEPBY_IDLE) return;

    loggerStepBy.outputState(stepBy_StateToString(stepByState));

    const bool limitHit = (stepByState == STEPBY_MOVING_UP) ? isTopLimit() : isBottomLimit();

    if (limitHit || (gStepper.distanceToGo() == 0)) {
        loggerStepBy.ColMsg("Completing STEPBY_MOVING", ANSIColor::BRIGHT_BLUE);
        freezeStepper();
        onJobComplete();
        stepByState = STEPBY_IDLE;

        Msg.add("Done..");
        oled.showText(Msg.c_str(), 2, 0,0);
        Msg.clear();

        return;
    }

    gStepper.run();
}

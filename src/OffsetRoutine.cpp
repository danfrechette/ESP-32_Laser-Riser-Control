#include "stepper_driver.h"
DebugLogger loggerOffset;

extern OffsetState offsetState;
extern MessageBuilder Msg;

OffsetState getOffsetState() {
    return offsetState;
}

const char* limitOffsetState(OffsetState state) {
    switch (state) {
        case OFFSET_IDLE : return "OFFSET_IDLE";
        case OFFSET_MOVE_UP_TO_LIMIT : return "OFFSET_MOVE_UP_TO_LIMIT";
        case OFFSET_BACK_OFF : return "OFFSET_BACK_OFF";
        case OFFSET_SLOW_UP_TO_LIMIT : return "OFFSET_SLOW_UP_TO_LIMIT";
        case OFFSET_MOVE_TO_FINAL : return "OFFSET_MOVE_TO_FINAL";
        default: return "UNKNOWN_STATE";
    }
}

OffsetState offsetState = OFFSET_IDLE;
double finalOffsetMM = 0;

void Home_To_Offset(double distanceMM) {
    finalOffsetMM = distanceMM;
    offsetState = OFFSET_MOVE_UP_TO_LIMIT;
    FastMovement();

    Msg.add("Working");
    oled.showText(Msg.c_str(), 2, 0,0);
    Msg.clear();
}

void processOffsetRoutine() {
    if (offsetState == OFFSET_IDLE) return;

    loggerOffset.outputState(limitOffsetState(offsetState));

    switch (offsetState) {

        case OFFSET_MOVE_UP_TO_LIMIT:

            if (isTopLimit()) {
                freezeStepper();
                offsetState = OFFSET_BACK_OFF;
                return;
            }

            gStepper.runSpeed();
            break;

        case OFFSET_BACK_OFF:

            static bool backoffQueued = false;

            if (!backoffQueued){
                SlowMovement();
                int movesteps = stepsByDistance(-HOME_OFFSET_DEBOUNCE);
                gStepper.moveTo(gStepper.currentPosition() +  movesteps );
                backoffQueued = true;
            }

            gStepper.run();

            if (gStepper.distanceToGo() == 0 && !isTopLimit()) {
                backoffQueued = false;
                offsetState = OFFSET_SLOW_UP_TO_LIMIT;
            }
            break;

        case OFFSET_SLOW_UP_TO_LIMIT:
            SlowMovement();

            if (isTopLimit()) {
                freezeStepper();
                offsetState = OFFSET_MOVE_TO_FINAL;
                return;
            }

            gStepper.runSpeed();
            break;

        case OFFSET_MOVE_TO_FINAL: {
            static bool finalQueued = false;

            if (!finalQueued) {
                SlowMovement();
                gStepper.moveTo( gStepper.currentPosition() + stepsByDistance(-(finalOffsetMM - cfg.home_z_offset)));
                finalQueued = true;
            }

            gStepper.run();

            if (gStepper.distanceToGo() == 0) {
                finalQueued = false;
                freezeStepper();
                offsetState = OFFSET_IDLE;

                Msg.add("Done..");
                oled.showText(Msg.c_str(), 2, 0,0);
                Msg.clear();

                onJobComplete();
            }
            break;
        }
        default:
            break;
    }
}
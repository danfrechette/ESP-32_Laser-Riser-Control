#include "stepper_driver.h"

extern MessageBuilder Msg;
DebugLogger loggerLimit;


LimitState limitState = LIMIT_IDLE;

extern LimitState limitState;
LimitState getLimitState() {
    return limitState;
}

const char* limitStateToString(LimitState state) {
    switch (state) {
        case LIMIT_IDLE:        return "LIMIT_IDLE";
        case LIMIT_MOVING_UP:   return "LIMIT_MOVING_UP";
        case LIMIT_MOVING_DOWN: return "LIMIT_MOVING_DOWN";
        case LIMIT_DONE:        return "LIMIT_DONE";
        default:                return "UNKNOWN_STATE";
    }
}

void Step_To_Limits(bool directionUp) {
    if (directionUp) {
        limitState = LIMIT_MOVING_UP;
    } else {
        limitState = LIMIT_MOVING_DOWN;
    }

    Msg.add("Working");
    oled.showText(Msg.c_str(), 2, 0,0);
    Msg.clear();
}

inline bool limitHitForState(int limitState) {
    return (limitState == LIMIT_MOVING_UP) ? isTopLimit() : isBottomLimit();
}

inline int speedForState(int limitState) {
    return (limitState == LIMIT_MOVING_UP) ? + cfg.stpr_fst_speed : -cfg.stpr_fst_speed;
}

void processLimitRoutine() {
    if (limitState == LIMIT_IDLE) return;

    loggerLimit.outputState(limitStateToString(limitState));

    if (limitState == LIMIT_MOVING_UP || limitState == LIMIT_MOVING_DOWN) {
        if (limitHitForState(limitState)) {
            gStepper.setSpeed(0);              // stop immediately (runSpeed mode)
            gStepper.setCurrentPosition(0);    // normalize position (adjust if needed)

            limitState = LIMIT_DONE;
            return;
        }

        gStepper.setSpeed(speedForState(limitState));
        gStepper.runSpeed();
        return;
    }
    else if (limitState == LIMIT_DONE) {
        limitState = LIMIT_IDLE;

        Msg.add("Done..");
        oled.showText(Msg.c_str(), 2, 0,0);
        Msg.clear();

        onJobComplete();
    }
}
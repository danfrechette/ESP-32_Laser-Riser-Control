#pragma once
#include "MessageBuilder.h"

void Step_To_Limits(bool directionUp);
void processLimitRoutine();

enum LimitState {
    LIMIT_IDLE,
    LIMIT_MOVING_UP,
    LIMIT_MOVING_DOWN,
    LIMIT_DONE
};



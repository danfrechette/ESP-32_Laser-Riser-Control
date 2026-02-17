
#pragma once
#include <AccelStepper.h>
#include "DebugLogger.h"
#include "SystemConfig.h"
#include "OffsetRoutine.h"
#include "StepByRoutine.h"
#include "LimitRoutine.h"
#include "NetworkRoutine.h"
#include "MessageBuilder.h"

extern "C" void onJobComplete();

// Pin defs (keep them centralized; you can also move to a config header)
constexpr int OLED_SDA = 21;
constexpr int OLED_SCL = 22;

constexpr int DIR_PIN  = 16; // Stepper Direction (DIR) GPIO16 orange
constexpr int STEP_PIN = 17; // Stepper Step (STEP): GPIO17 purple
constexpr int EN_PIN   = 18; // Enable Pin (EN): GPIO18 yellow

constexpr int  EX_LMT  = 14; // High Limit Switch: GPIO14
constexpr int  HG_LMT  = 25; // High Limit Switch: GPIO25
constexpr int  HM_LMT  = 26; // Homing Limit Switch: GPIO26
constexpr int  LW_LMT  = 27; // Low Limit Switch: GPIO27

constexpr int  PS_A    = 23; // Power Switch A
constexpr int  PS_B    = 33; // Power Switch B
constexpr int  PS_C    = 32; // Power Switch C
constexpr int  PS_D    = 13; // Power Switch D

static constexpr double HOME_OFFSET_DEBOUNCE = 5.0;

// Expose a single AccelStepper instance owned by the module
// (Alternatively, make these functions take a reference parameter)
extern AccelStepper gStepper;

//long targetSteps (double OffsetMM);

// Public API
void StepperSetup();
void setStepperTarget(long target);

void Home_To_Offset(double distance);
void processOffsetRoutine();

long stepsByDistance(double distance);
void freezeStepper();
void FastMovement();
void SlowMovement();
void Step_To_Limits(bool direction = true);
void processStepByRoutine();

bool isTopLimit();
bool isBottomLimit();

void delaySeconds(int n);
void outputState(String state);
void outputMessage(char * Msg);

LimitState getLimitState();
OffsetState getOffsetState();
StepByState getStepByState();
bool motionIsActive();
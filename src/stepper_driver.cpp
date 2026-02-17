#include "stepper_driver.h"
#include <Arduino.h>
#include <chrono>
#include <thread>

// 1 = DRIVER (Step/Dir)
static constexpr uint8_t MotorInterfaceType = 1;

// Define the global instance declared in the header
AccelStepper gStepper(MotorInterfaceType, STEP_PIN, DIR_PIN);

bool isTopLimit() {
  return (digitalRead(HG_LMT) == HIGH || digitalRead(HM_LMT) == HIGH);
}

bool isBottomLimit() {
  return digitalRead(LW_LMT) == HIGH;
}

long stepsByDistance(double mm) { return static_cast<long>(mm * cfg.stepsPerMM); }

void freezeStepper(){
    gStepper.stop();
    gStepper.moveTo(gStepper.currentPosition());
}

void FastMovement(){
    gStepper.setMaxSpeed(cfg.stpr_max_speed);
    gStepper.setAcceleration(cfg.stpr_acc_speed);
    gStepper.setSpeed(cfg.stpr_fst_speed);
}

void SlowMovement(){
    gStepper.setMaxSpeed(cfg.stpr_max_speed);
    gStepper.setAcceleration(cfg.stpr_acc_speed);
    gStepper.setSpeed(cfg.stpr_slw_speed);
}


void StepperSetup() {
  pinMode(DIR_PIN,  OUTPUT);
  pinMode(STEP_PIN, OUTPUT);
  pinMode(EN_PIN,   OUTPUT);

  pinMode(EX_LMT, INPUT_PULLUP);
  pinMode(HG_LMT, INPUT_PULLUP);
  pinMode(HM_LMT, INPUT_PULLUP);
  pinMode(LW_LMT, INPUT_PULLUP);

  pinMode(PS_A, OUTPUT);
  pinMode(PS_B, OUTPUT);
  pinMode(PS_C, OUTPUT);
  pinMode(PS_D, OUTPUT);

  digitalWrite(PS_A, cfg.power_option_A);
  digitalWrite(PS_B, cfg.power_option_B);
  digitalWrite(PS_C, cfg.power_option_C);
  digitalWrite(PS_D, cfg.power_option_D);

  digitalWrite(EN_PIN, LOW);

  FastMovement();
}

void setStepperTarget(long target) {
  gStepper.moveTo(target);
}

void delaySeconds(int n) {
  std::this_thread::sleep_for(std::chrono::seconds(n));
}

bool motionIsActive() {
    return (getLimitState() != LIMIT_IDLE) || (getOffsetState() != OFFSET_IDLE) || (getStepByState() != STEPBY_IDLE);
}
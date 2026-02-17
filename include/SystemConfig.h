#pragma once

#include <stdint.h>
#include <Preferences.h>
#include <Arduino.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include <ESPmDNS.h>
#include "OLEDDisplay.h"
#include "MessageBuilder.h"
#include <vector>

struct Config {

  int stpr_max_speed;
  int stpr_fst_speed;
  int stpr_slw_speed;
  int stpr_acc_speed;
  int stpr_mtr_steps;
  int stpr_mtr_mstep;
  int stpr_thrd_lead;

  double home_z_offset;
  double platformZShift;

  bool darkModeToggle;

  String esp32_ssid;
  String esp32_pswd;
  String esp32_hostname;
  String netwrk_ssid;
  String netwrk_pswd;
  String pageTitle;
  int stepsPerMM;

  double HomeOffset1Val;
  String HomeOffset1Lbl;

  double HomeOffset2Val;
  String HomeOffset2Lbl;

  double HomeOffset3Val;
  String HomeOffset3Lbl;


  String powerLabelA;
  bool power_option_A;

  String powerLabelB;
  bool power_option_B;

  String powerLabelC;
  bool power_option_C;

  String powerLabelD;
  bool power_option_D;

};

extern Config cfg;

void loadConfig();
void saveConfig();
String configToJson();
void printConfig();
void resetConfig();
void applyWifiConfig();


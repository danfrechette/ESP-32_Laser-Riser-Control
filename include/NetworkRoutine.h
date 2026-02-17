#pragma once
#include <WiFi.h>
#include <ESPmDNS.h>
#include "OLEDDisplay.h"
#include "MessageBuilder.h"


void applyWifiConfig();
String getWifiStatusString();
#include "stepper_driver.h"
#include "DebugLogger.h"
#include <LittleFS.h>

DebugLogger::DebugLogger() {
    lastMsg[0] = '\0';
}

void DebugLogger::outputState(const String& state) {
    char msg[128];

    snprintf(msg, sizeof(msg),
             "State: \033[32m%s\033[0m -> HG:%d HM:%d LW:%d",
             state.c_str(),
             digitalRead(HG_LMT),
             digitalRead(HM_LMT),
             digitalRead(LW_LMT));

    outputMessage(msg);
}

void DebugLogger::outputMessage(const char* msg) {
    if (strcmp(msg, lastMsg) != 0) {
        Serial.println();
        Serial.println(msg);
        strncpy(lastMsg, msg, sizeof(lastMsg));
        lastMsg[sizeof(lastMsg) - 1] = '\0';
    }
}

void DebugLogger::ColMsg(const String& msg, ANSIColor c) {
    Serial.println();
    Serial.printf("%s%s%s\n", ansi(c), msg.c_str(), ansi(ANSIColor::RESET));
}

void DebugLogger::debug_ListFS(const char * dirname, uint8_t levels) {
  Serial.printf("Listing directory: %s\n", dirname);

  File root = LittleFS.open(dirname);
  if (!root) {
    Serial.println("Failed to open directory");
    return;
  }
  if (!root.isDirectory()) {
    Serial.println("Not a directory");
    return;
  }

  File file = root.openNextFile();
  while (file) {
    if (file.isDirectory()) {
      Serial.printf("  DIR : %s\n", file.name());
      if (levels) {
        debug_ListFS(file.name(), levels - 1);
      }
    } else {
      Serial.printf("  FILE: %s  SIZE: %d\n", file.name(), file.size());
    }
    file = root.openNextFile();
  }
}

#include <WiFi.h>
#include <ESPmDNS.h>
#include <LittleFS.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <Arduino.h>
#include <ArduinoJson.h>
#include <AsyncJson.h>
#include "stepper_driver.h"
#include "SystemConfig.h"
#include "OLEDDisplay.h"

enum Mode {
  MODE_NA,
  MODE_HOMEA, MODE_HOMEB, MODE_HOMEC,
  MODE_UP, MODE_DOWN,
  MODE_CEILING, MODE_FLOOR,
  MODE_PSA, MODE_PSB, MODE_PSC, MODE_PSD
};

AsyncWebServer server(80);

unsigned long triggerAt = 0;

bool eventScheduled = false;

void scheduleEvent() {
    triggerAt = millis() + 3000;   // 3 seconds
    eventScheduled = true;
}

void onEvent() {
    oled.showText(getWifiStatusString() + "\nReady....", 1, 0, 0);
   // oled.showText("Ready..", 2, 0, 0);
}



// Thread-safe Job structure
struct Job {
  Mode mode;
  double distance;
};

// --- Thread-Safe Global State ---
QueueHandle_t jobQueue;
volatile bool jobRunning = false;
volatile bool jobDone    = false;
volatile Mode activeJob  = MODE_NA;

// --- Motion Callbacks ---
extern "C" void onJobComplete() {
  jobRunning = false;
  jobDone    = true;
  activeJob  = MODE_NA;
  scheduleEvent();
}

// --- Tasks ---
void stepperTask(void *param) {
  for (;;) {
    processOffsetRoutine();
    processStepByRoutine();
    processLimitRoutine();
    vTaskDelay(pdMS_TO_TICKS(1)); // Use pdMS_TO_TICKS for timing accuracy
  }
}

void PowerToggleState(int pin) {
  bool* flag = nullptr;
  switch (pin) {
    case PS_A: flag = &cfg.power_option_A; break;
    case PS_B: flag = &cfg.power_option_B; break;
    case PS_C: flag = &cfg.power_option_C; break;
    case PS_D: flag = &cfg.power_option_D; break;
    default: return;
  }
  *flag = !*flag;
  digitalWrite(pin, *flag);
  onJobComplete();
}

void jobTask(void *param) {

  Job currentJob;

  for (;;) {
    // Blocks here until a job is received from the web server
    if (xQueueReceive(jobQueue, &currentJob, portMAX_DELAY)) {
      jobRunning = true;
      jobDone    = false;
      activeJob  = currentJob.mode;

      switch (currentJob.mode) {
          case MODE_HOMEA:   Home_To_Offset(cfg.HomeOffset1Val); break;
          case MODE_HOMEB:   Home_To_Offset(cfg.HomeOffset2Val); break;
          case MODE_HOMEC:   Home_To_Offset(cfg.HomeOffset3Val); break;
          case MODE_UP:      Step_By_Distance(true,  currentJob.distance); break;
          case MODE_DOWN:    Step_By_Distance(false, currentJob.distance); break;
          case MODE_CEILING: Step_To_Limits(true); break;
          case MODE_FLOOR:   Step_To_Limits(false); break;
          case MODE_PSA:     PowerToggleState(PS_A); break;
          case MODE_PSB:     PowerToggleState(PS_B); break;
          case MODE_PSC:     PowerToggleState(PS_C); break;
          case MODE_PSD:     PowerToggleState(PS_D); break;
          default: break;
      }
    }
  }
}

Mode parseMode(const String& mode) {
  String m = mode;
  m.toLowerCase();

  if (m == "0")       return MODE_HOMEA;
  if (m == "1")       return MODE_HOMEB;
  if (m == "2")       return MODE_HOMEC;
  if (m == "stepup")  return MODE_UP;
  if (m == "stepdwn") return MODE_DOWN;
  if (m == "steptop") return MODE_CEILING;
  if (m == "stepbot") return MODE_FLOOR;
  if (m == "powera")  return MODE_PSA;
  if (m == "powerb")  return MODE_PSB;
  if (m == "powerc")  return MODE_PSC;
  if (m == "powerd")  return MODE_PSD;
  return MODE_NA;
}

// --- Web Handlers ---
void handleRequest(AsyncWebServerRequest* request) {
  // request->arg() automatically checks both GET and POST body
  String modeStr = request->arg("mode");
  double dist = request->arg("dist").toDouble();

  if (modeStr == "") {
    request->send(400, "application/json", "{\"error\":\"missing mode\"}");
    return;
  }

  if (jobRunning) {
    request->send(409, "application/json", "{\"status\":\"busy\"}");
    return;
  }

  Mode m = parseMode(modeStr);
  if (m == MODE_NA) {
    request->send(400, "application/json", "{\"error\":\"invalid mode\"}");
    return;
  }

  Job newJob = { m, dist };

  // Send to queue without blocking (timeout 0)
  if (xQueueSend(jobQueue, &newJob, 0) == pdTRUE) {
    request->send(200, "application/json", "{\"status\":\"queued\"}");
  } else {
    request->send(500, "application/json", "{\"error\":\"queue full\"}");
  }
}

// GET /api/config -> return current config as JSON
void routeGetConfig(AsyncWebServerRequest *request) {
  request->send(200, "application/json", configToJson());
}

// POST /api/config -> update config from JSON body
void routeUpdateConfig(AsyncWebServerRequest *request, JsonVariant &json) {
  if (!json.is<JsonObject>()) {
    request->send(400, "application/json", "{\"error\":\"invalid JSON object\"}");
    return;
  }

  JsonObject o = json.as<JsonObject>();

  // Numeric fields
  if (o.containsKey("stpr_max_speed")) cfg.stpr_max_speed = o["stpr_max_speed"].as<int>();
  if (o.containsKey("stpr_fst_speed")) cfg.stpr_fst_speed = o["stpr_fst_speed"].as<int>();
  if (o.containsKey("stpr_slw_speed")) cfg.stpr_slw_speed = o["stpr_slw_speed"].as<int>();
  if (o.containsKey("stpr_acc_speed")) cfg.stpr_acc_speed = o["stpr_acc_speed"].as<int>();
  if (o.containsKey("stpr_mtr_steps")) cfg.stpr_mtr_steps = o["stpr_mtr_steps"].as<int>();
  if (o.containsKey("stpr_mtr_mstep")) cfg.stpr_mtr_mstep = o["stpr_mtr_mstep"].as<int>();
  if (o.containsKey("stpr_thrd_lead")) cfg.stpr_thrd_lead = o["stpr_thrd_lead"].as<int>();

  if (o.containsKey("home_z_offset"))  cfg.home_z_offset  = o["home_z_offset"].as<double>();
  if (o.containsKey("HomeOffset1Val")) cfg.HomeOffset1Val = o["HomeOffset1Val"].as<double>();
  if (o.containsKey("HomeOffset2Val")) cfg.HomeOffset2Val = o["HomeOffset2Val"].as<double>();
  if (o.containsKey("HomeOffset3Val")) cfg.HomeOffset3Val = o["HomeOffset3Val"].as<double>();
  if (o.containsKey("platformZShift")) cfg.platformZShift = o["platformZShift"].as<double>();

  if (o.containsKey("darkModeToggle")) cfg.darkModeToggle = o["darkModeToggle"].as<bool>();
  if (o.containsKey("power_option_A")) cfg.power_option_A = o["power_option_A"].as<bool>();
  if (o.containsKey("power_option_B")) cfg.power_option_B = o["power_option_B"].as<bool>();
  if (o.containsKey("power_option_C")) cfg.power_option_C = o["power_option_C"].as<bool>();
  if (o.containsKey("power_option_D")) cfg.power_option_D = o["power_option_D"].as<bool>();

  if (o.containsKey("esp32_ssid"))     cfg.esp32_ssid     = o["esp32_ssid"].as<String>();
  if (o.containsKey("esp32_pswd"))     cfg.esp32_pswd     = o["esp32_pswd"].as<String>();
  if (o.containsKey("esp32_hostname")) cfg.esp32_hostname = o["esp32_hostname"].as<String>();
  if (o.containsKey("netwrk_ssid"))    cfg.netwrk_ssid    = o["netwrk_ssid"].as<String>();
  if (o.containsKey("netwrk_pswd"))    cfg.netwrk_pswd    = o["netwrk_pswd"].as<String>();

  if (o.containsKey("HomeOffset1Lbl")) cfg.HomeOffset1Lbl = o["HomeOffset1Lbl"].as<String>();
  if (o.containsKey("HomeOffset2Lbl")) cfg.HomeOffset2Lbl = o["HomeOffset2Lbl"].as<String>();
  if (o.containsKey("HomeOffset3Lbl")) cfg.HomeOffset3Lbl = o["HomeOffset3Lbl"].as<String>();
  if (o.containsKey("powerLabelA"))    cfg.powerLabelA    = o["powerLabelA"].as<String>();
  if (o.containsKey("powerLabelB"))    cfg.powerLabelB    = o["powerLabelB"].as<String>();
  if (o.containsKey("powerLabelC"))    cfg.powerLabelC    = o["powerLabelC"].as<String>();
  if (o.containsKey("powerLabelD"))    cfg.powerLabelD    = o["powerLabelD"].as<String>();
  if (o.containsKey("pageTitle"))      cfg.pageTitle      = o["pageTitle"].as<String>();

  saveConfig();

  request->send(200, "application/json", configToJson());
}

void RouteHandler() {
  server.on("/home", HTTP_ANY, handleRequest);

  server.on("/job-status", HTTP_GET, [](AsyncWebServerRequest *request) {
    StaticJsonDocument<256> doc;

    doc["state"] = motionIsActive() ? "running" : "done";

    String json;
    serializeJson(doc, json);
    request->send(200, "application/json", json);
  });

  server.on("/resetConfig", HTTP_POST, [](AsyncWebServerRequest *request){
    resetConfig();
    request->send(200, "text/plain", "Config reset to defaults");
  });

  server.on("/api/config", HTTP_GET, [](AsyncWebServerRequest *request) {
    routeGetConfig(request);
  });

  // POST -> update config from JSON body
  auto *jsonCfgHandler = new AsyncCallbackJsonWebHandler("/api/config", routeUpdateConfig);
  jsonCfgHandler->setMethod(HTTP_POST);
  server.addHandler(jsonCfgHandler);
}

void setup() {
    // Msg.clear();

    esp_log_level_set("*", ESP_LOG_ERROR);
    Serial.begin(115200);

    if (!oled.begin()) {
      Serial.println("OLED init failed");
      while (true);
    }

    loadConfig();
    StepperSetup();

    if (!LittleFS.begin(true)) {
        Serial.println("LittleFS Mount Failed");
    }

    jobQueue = xQueueCreate(5, sizeof(Job));
    xTaskCreatePinnedToCore(jobTask, "jobTask", 4096, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(stepperTask, "stepper", 4096, NULL, 2, NULL, 0);

    RouteHandler();
    server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");
    server.begin();
}

void loop() {
    if (eventScheduled && millis() >= triggerAt) {
        eventScheduled = false;
        onEvent();                 // your event handler
    }
}
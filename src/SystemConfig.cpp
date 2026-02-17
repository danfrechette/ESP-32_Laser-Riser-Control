#include "SystemConfig.h"

MessageBuilder Msg;

Preferences prefsCfg;
Config cfg;
Config lastCfg;

bool hasLastCfg = false;

const Config DEFAULT_CFG = {
    // Integers
    .stpr_max_speed = 800,
    .stpr_fst_speed = 600,
    .stpr_slw_speed = 200,
    .stpr_acc_speed = 400,
    .stpr_mtr_steps = 200,
    .stpr_mtr_mstep =   2,
    .stpr_thrd_lead =   4,

    // Floats / Doubles
    .home_z_offset  = 1.00f,
    .platformZShift = 0.50f,

    // Bools
    .darkModeToggle = false,

    // Strings Network
    .esp32_ssid     = "Crealtiy",
    .esp32_pswd     = "",
    .esp32_hostname = "falcon",
    .netwrk_ssid    = "",  // add your network
    .netwrk_pswd    = "",  // add your password
    .pageTitle      = "Creality Falcon 3",

    .stepsPerMM     = 0,

    .HomeOffset1Val = 7.00f,
    .HomeOffset1Lbl = "Engrave 1–3MM",

    .HomeOffset2Val = 5.00f,
    .HomeOffset2Lbl = "Cutting 4–6MM",

    .HomeOffset3Val = 3.00f,
    .HomeOffset3Lbl = "Cutting >6MM",

    .powerLabelA    = "Enclosure Lighting",
    .power_option_A = true,

    .powerLabelB    = "Enclosure Exhaust",
    .power_option_B = true,

    .powerLabelC    = "",
    .power_option_C = true,

    .powerLabelD    = "",
    .power_option_D = true
};

void recalcDerived() {
    cfg.stepsPerMM = static_cast<int>(
        (cfg.stpr_mtr_steps * cfg.stpr_mtr_mstep) / cfg.stpr_thrd_lead
    );
}

void writeIfChanged(const char *key, bool newVal, bool oldVal) {
    if (newVal != oldVal) {
        Serial.printf("Updating key '%s'\n", key);
        prefsCfg.putBool(key, newVal);
    }
}

void writeIfChanged(const char *key, int newVal, int oldVal) {
    if (newVal != oldVal) {
        Serial.printf("Updating key '%s'\n", key);
        prefsCfg.putInt(key, newVal);
    }
}

void writeIfChanged(const char *key, double newVal, float oldVal) {
    if (newVal != oldVal) {
        Serial.printf("Updating key '%s'\n", key);
        prefsCfg.putDouble(key, newVal);
    }
}

void writeIfChanged(const char *key, const String &newVal, const String &oldVal) {
    if (newVal != oldVal) {
        Serial.printf("Updating key '%s'\n", key);
        prefsCfg.putString(key, newVal);
    }
}

void loadConfig() {
  delay(500);

  Serial.println("Opening prefs...");

  prefsCfg.begin("cfg", false);  // read-only

  // Integers
  cfg.stpr_max_speed  = prefsCfg.getInt("stpr_max_speed",   DEFAULT_CFG.stpr_max_speed);
  cfg.stpr_fst_speed  = prefsCfg.getInt("stpr_fst_speed",   DEFAULT_CFG.stpr_fst_speed);
  cfg.stpr_slw_speed  = prefsCfg.getInt("stpr_slw_speed",   DEFAULT_CFG.stpr_slw_speed);
  cfg.stpr_acc_speed  = prefsCfg.getInt("stpr_acc_speed",   DEFAULT_CFG.stpr_acc_speed);
  cfg.stpr_mtr_steps  = prefsCfg.getInt("stpr_mtr_steps",   DEFAULT_CFG.stpr_mtr_steps);
  cfg.stpr_mtr_mstep  = prefsCfg.getInt("stpr_mtr_mstep",   DEFAULT_CFG.stpr_mtr_mstep);
  cfg.stpr_thrd_lead  = prefsCfg.getInt("stpr_thrd_lead",   DEFAULT_CFG.stpr_thrd_lead);

  // Floats / Doubles
  cfg.HomeOffset1Val  = prefsCfg.getDouble("HomeOffset1Val", DEFAULT_CFG.HomeOffset1Val);
  cfg.HomeOffset2Val  = prefsCfg.getDouble("HomeOffset2Val", DEFAULT_CFG.HomeOffset2Val);
  cfg.HomeOffset3Val  = prefsCfg.getDouble("HomeOffset3Val", DEFAULT_CFG.HomeOffset3Val);
  cfg.platformZShift  = prefsCfg.getDouble("platformZShift", DEFAULT_CFG.platformZShift);
  cfg.home_z_offset   = prefsCfg.getDouble("home_z_offset",  DEFAULT_CFG.home_z_offset );

  //Bool
  cfg.darkModeToggle  = prefsCfg.getBool("darkModeToggle",   DEFAULT_CFG.darkModeToggle);
  cfg.power_option_A  = prefsCfg.getBool("power_option_A",   DEFAULT_CFG.power_option_A);
  cfg.power_option_B  = prefsCfg.getBool("power_option_B",   DEFAULT_CFG.power_option_B);
  cfg.power_option_C  = prefsCfg.getBool("power_option_C",   DEFAULT_CFG.power_option_C);
  cfg.power_option_D  = prefsCfg.getBool("power_option_D",   DEFAULT_CFG.power_option_D);

  // Strings Network
  cfg.esp32_ssid      = prefsCfg.getString("esp32_ssid",     DEFAULT_CFG.esp32_ssid    );
  cfg.esp32_pswd      = prefsCfg.getString("esp32_pswd",     DEFAULT_CFG.esp32_pswd    );
  cfg.esp32_hostname  = prefsCfg.getString("esp32_hostname", DEFAULT_CFG.esp32_hostname);
  cfg.netwrk_ssid     = prefsCfg.getString("netwrk_ssid",    DEFAULT_CFG.netwrk_ssid   );
  cfg.netwrk_pswd     = prefsCfg.getString("netwrk_pswd",    DEFAULT_CFG.netwrk_pswd   );

  // Strings
  cfg.HomeOffset1Lbl  = prefsCfg.getString("HomeOffset1Lbl", DEFAULT_CFG.HomeOffset1Lbl);
  cfg.HomeOffset2Lbl  = prefsCfg.getString("HomeOffset2Lbl", DEFAULT_CFG.HomeOffset2Lbl);
  cfg.HomeOffset3Lbl  = prefsCfg.getString("HomeOffset3Lbl", DEFAULT_CFG.HomeOffset3Lbl);
  cfg.powerLabelA     = prefsCfg.getString("powerLabelA",    DEFAULT_CFG.powerLabelA   );
  cfg.powerLabelB     = prefsCfg.getString("powerLabelB",    DEFAULT_CFG.powerLabelB   );
  cfg.powerLabelC     = prefsCfg.getString("powerLabelC",    DEFAULT_CFG.powerLabelC   );
  cfg.powerLabelD     = prefsCfg.getString("powerLabelD",    DEFAULT_CFG.powerLabelD   );
  cfg.pageTitle       = prefsCfg.getString("pageTitle",      DEFAULT_CFG.pageTitle     );

  // Derived
  recalcDerived();

  prefsCfg.end();

  printConfig();
  applyWifiConfig();

  lastCfg = cfg;
  hasLastCfg = true;
}

void saveConfig() {
    if (!hasLastCfg) {
        Serial.println("No baseline config; performing full save.");
        saveConfig();           // your existing full-save function
        lastCfg = cfg;
        hasLastCfg = true;
        return;
    }

    Serial.println("Performing diff-save...");

    bool motorParamsChanged =
        cfg.stpr_mtr_steps != lastCfg.stpr_mtr_steps ||
        cfg.stpr_mtr_mstep != lastCfg.stpr_mtr_mstep ||
        cfg.stpr_thrd_lead != lastCfg.stpr_thrd_lead;

    bool networkChanged =
        cfg.esp32_ssid != lastCfg.esp32_ssid ||
        cfg.esp32_pswd != lastCfg.esp32_pswd ||
        cfg.esp32_hostname != lastCfg.esp32_hostname ||
        cfg.netwrk_ssid != lastCfg.netwrk_ssid ||
        cfg.netwrk_pswd != lastCfg.netwrk_pswd;

    prefsCfg.begin("cfg", false);

    // Integers
    writeIfChanged("stpr_max_speed", cfg.stpr_max_speed, lastCfg.stpr_max_speed);
    writeIfChanged("stpr_fst_speed", cfg.stpr_fst_speed, lastCfg.stpr_fst_speed);
    writeIfChanged("stpr_slw_speed", cfg.stpr_slw_speed, lastCfg.stpr_slw_speed);
    writeIfChanged("stpr_acc_speed", cfg.stpr_acc_speed, lastCfg.stpr_acc_speed);
    writeIfChanged("stpr_mtr_steps", cfg.stpr_mtr_steps, lastCfg.stpr_mtr_steps);
    writeIfChanged("stpr_mtr_mstep", cfg.stpr_mtr_mstep, lastCfg.stpr_mtr_mstep);
    writeIfChanged("stpr_thrd_lead", cfg.stpr_thrd_lead, lastCfg.stpr_thrd_lead);

    // Floats / Doubles
    writeIfChanged("home_z_offset",  cfg.home_z_offset,  lastCfg.home_z_offset);
    writeIfChanged("HomeOffset1Val", cfg.HomeOffset1Val, lastCfg.HomeOffset1Val);
    writeIfChanged("HomeOffset2Val", cfg.HomeOffset2Val, lastCfg.HomeOffset2Val);
    writeIfChanged("HomeOffset3Val", cfg.HomeOffset3Val, lastCfg.HomeOffset3Val);
    writeIfChanged("platformZShift", cfg.platformZShift, lastCfg.platformZShift);

    // Bools
    writeIfChanged("darkModeToggle", cfg.darkModeToggle, lastCfg.darkModeToggle);
    writeIfChanged("power_option_A", cfg.power_option_A, lastCfg.power_option_A);
    writeIfChanged("power_option_B", cfg.power_option_B, lastCfg.power_option_B);
    writeIfChanged("power_option_C", cfg.power_option_C, lastCfg.power_option_C);
    writeIfChanged("power_option_D", cfg.power_option_D, lastCfg.power_option_D);

    // Strings Network
    writeIfChanged("esp32_ssid",     cfg.esp32_ssid,     lastCfg.esp32_ssid);
    writeIfChanged("esp32_pswd",     cfg.esp32_pswd,     lastCfg.esp32_pswd);
    writeIfChanged("esp32_hostname", cfg.esp32_hostname, lastCfg.esp32_hostname);
    writeIfChanged("netwrk_ssid",    cfg.netwrk_ssid,    lastCfg.netwrk_ssid);
    writeIfChanged("netwrk_pswd",    cfg.netwrk_pswd,    lastCfg.netwrk_pswd);

    // Strings
    writeIfChanged("HomeOffset1Lbl", cfg.HomeOffset1Lbl, lastCfg.HomeOffset1Lbl);
    writeIfChanged("HomeOffset2Lbl", cfg.HomeOffset2Lbl, lastCfg.HomeOffset2Lbl);
    writeIfChanged("HomeOffset3Lbl", cfg.HomeOffset3Lbl, lastCfg.HomeOffset3Lbl);
    writeIfChanged("powerLabelA",    cfg.powerLabelA,    lastCfg.powerLabelA);
    writeIfChanged("powerLabelB",    cfg.powerLabelB,    lastCfg.powerLabelB);
    writeIfChanged("powerLabelC",    cfg.powerLabelC,    lastCfg.powerLabelC);
    writeIfChanged("powerLabelD",    cfg.powerLabelD,    lastCfg.powerLabelD);
    writeIfChanged("pageTitle",      cfg.pageTitle,      lastCfg.pageTitle);

    prefsCfg.end();

    // Update snapshot
    lastCfg = cfg;

    if (motorParamsChanged) {
        recalcDerived();
    }

    Serial.println("Diff-save complete.");
    printConfig();

    if (networkChanged) {
        ESP.restart();
    }

}

void resetConfig() {
  Serial.println("Resetting configuration to defaults...");
  oled.showText("Resetting", 2, 0, 0);
  Msg.clear();

  prefsCfg.begin("cfg", false);
  prefsCfg.clear();
  prefsCfg.end();

  cfg = DEFAULT_CFG;
  lastCfg = cfg;

  ESP.restart();
}

String configToJson() {
  StaticJsonDocument<1024> doc;

  // Integers
  doc["stpr_max_speed"] = cfg.stpr_max_speed;
  doc["stpr_fst_speed"] = cfg.stpr_fst_speed;
  doc["stpr_slw_speed"] = cfg.stpr_slw_speed;
  doc["stpr_acc_speed"] = cfg.stpr_acc_speed;
  doc["stpr_mtr_steps"] = cfg.stpr_mtr_steps;
  doc["stpr_mtr_mstep"] = cfg.stpr_mtr_mstep;
  doc["stpr_thrd_lead"] = cfg.stpr_thrd_lead;

  // Floats / Doubles
  doc["home_z_offset"]  = cfg.home_z_offset;
  doc["HomeOffset1Val"] = cfg.HomeOffset1Val;
  doc["HomeOffset2Val"] = cfg.HomeOffset2Val;
  doc["HomeOffset3Val"] = cfg.HomeOffset3Val;
  doc["platformZShift"] = cfg.platformZShift;

  // Bools
  doc["darkMode"]       = cfg.darkModeToggle;
  doc["power_option_A"] = cfg.power_option_A;
  doc["power_option_B"] = cfg.power_option_B;
  doc["power_option_C"] = cfg.power_option_C;
  doc["power_option_D"] = cfg.power_option_D;

  // String Network
  doc["esp32_ssid"]     = cfg.esp32_ssid;
  doc["esp32_pswd"]     = cfg.esp32_pswd;
  doc["esp32_hostname"] = cfg.esp32_hostname;
  doc["netwrk_ssid"]    = cfg.netwrk_ssid;
  doc["netwrk_pswd"]    = cfg.netwrk_pswd;

  // Strings
  doc["HomeOffset1Lbl"] = cfg.HomeOffset1Lbl;
  doc["HomeOffset2Lbl"] = cfg.HomeOffset2Lbl;
  doc["HomeOffset3Lbl"] = cfg.HomeOffset3Lbl;
  doc["powerLabelA"]    = cfg.powerLabelA;
  doc["powerLabelB"]    = cfg.powerLabelB;
  doc["powerLabelC"]    = cfg.powerLabelC;
  doc["powerLabelD"]    = cfg.powerLabelD;
  doc["pageTitle"]      = cfg.pageTitle;

  String out;
  serializeJson(doc, out);
  return out;
}

void printConfig() {
  Serial.println("\n===== SYSTEM CONFIG =====");

  Serial.println("\n\n===== Integers");
  Serial.printf("stpr_max_speed : %d\n", cfg.stpr_max_speed);
  Serial.printf("stpr_fst_speed : %d\n", cfg.stpr_fst_speed);
  Serial.printf("stpr_slw_speed : %d\n", cfg.stpr_slw_speed);
  Serial.printf("stpr_acc_speed : %d\n", cfg.stpr_acc_speed);
  Serial.printf("stpr_mtr_steps : %d\n", cfg.stpr_mtr_steps);
  Serial.printf("stpr_mtr_mstep : %d\n", cfg.stpr_mtr_mstep);
  Serial.printf("stpr_thrd_lead : %d\n", cfg.stpr_thrd_lead);

  Serial.println("\n\n===== Floats / Doubles");
  Serial.printf("home_z_offset  : %.3f\n", cfg.home_z_offset);
  Serial.printf("HomeOffset1Val : %.3f\n", cfg.HomeOffset1Val);
  Serial.printf("HomeOffset2Val : %.3f\n", cfg.HomeOffset2Val);
  Serial.printf("HomeOffset3Val : %.3f\n", cfg.HomeOffset3Val);
  Serial.printf("platformZShift : %.3f\n", cfg.platformZShift);

  Serial.println("\n\n===== Bools");
  Serial.printf("darkModeToggle : %s\n", cfg.darkModeToggle ? "true" : "false");
  Serial.printf("power_option_A : %s\n", cfg.power_option_A ? "true" : "false");
  Serial.printf("power_option_B : %s\n", cfg.power_option_B ? "true" : "false");
  Serial.printf("power_option_C : %s\n", cfg.power_option_C ? "true" : "false");
  Serial.printf("power_option_D : %s\n", cfg.power_option_D ? "true" : "false");

  Serial.println("\n\n===== Strings Network");
  Serial.printf("esp32_ssid     : %s\n", cfg.esp32_ssid.c_str());
  Serial.printf("esp32_pswd     : %s\n", cfg.esp32_pswd.c_str());
  Serial.printf("esp32_hostname : %s\n", cfg.esp32_hostname.c_str());
  Serial.printf("netwrk_ssid    : %s\n", cfg.netwrk_ssid.c_str());
  Serial.printf("netwrk_pswd    : %s\n", cfg.netwrk_pswd.c_str());

  Serial.println("\n\n===== Strings");
  Serial.printf("HomeOffset1Lbl : %s\n", cfg.HomeOffset1Lbl.c_str());
  Serial.printf("HomeOffset2Lbl : %s\n", cfg.HomeOffset2Lbl.c_str());
  Serial.printf("HomeOffset3Lbl : %s\n", cfg.HomeOffset3Lbl.c_str());
  Serial.printf("powerLabelA    : %s\n", cfg.powerLabelA.c_str());
  Serial.printf("powerLabelB    : %s\n", cfg.powerLabelB.c_str());
  Serial.printf("powerLabelC    : %s\n", cfg.powerLabelC.c_str());
  Serial.printf("powerLabelD    : %s\n", cfg.powerLabelD.c_str());
  Serial.printf("pageTitle      : %s\n", cfg.pageTitle.c_str());

  // Derived
  Serial.println("\n\n===== Calculated");
  Serial.printf("stepsPerMM     : %d\n", cfg.stepsPerMM);

  Serial.println("==========================\n");

}


class Offset {
public:
    Offset(const std::string& label, double value)
        : label_(label), value_(value) {}

    const std::string& label() const {
        return label_;
    }

    double value() const {
        return value_;
    }


    void setLabel(const std::string& label) {
        label_ = label;
    }

    void setValue(double value) {
        value_ = value;
    }

    std::string json(){
        StaticJsonDocument<1024> doc;

        doc["label"] = label_;
        doc["value"] = value_;

        std::string out;
        serializeJson(doc, out);
        return out;
    }

private:
    std::string label_;
    double value_;
};

class OffsetList {
public:
    void add(const Offset& o) {
        list_.push_back(o);
    }

    const Offset& get(size_t i) const {
        return list_.at(i);
    }

    size_t size() const {
        return list_.size();
    }

private:
    std::vector<Offset> list_;
};

void testOffset(){
    OffsetList offsets;

    offsets.add(Offset("Engrave", 1.5));
    offsets.add(Offset("Cut", 5.0));
}
#pragma once
#include <Arduino.h>

/**
 * BLTouch driver for ESP32 (Arduino core).
 * Uses LEDC PWM for control and a GPIO input for the probe trigger.
 *
 * Commands (typical pulse widths):
 *  - Deploy:       ~700 µs
 *  - Retract:      ~1500 µs
 *  - Self-test:    ~1800 µs
 *  - Alarm release:~2200 µs
 *
 * Default PWM frequency: 50 Hz (servo-like). BLTouch also works around 100 Hz.
 */
class BLTouch {
public:
  struct Config {
    int pwmPin;           // e.g., GPIO4 (orange wire)
    int triggerPin;       // e.g., GPIO27 (white wire)
    int ledcChannel = 0;  // 0..7 on most ESP32
    int ledcTimer   = 0;  // 0..3
    uint32_t freqHz = 50; // 50 Hz typical servo; 100 Hz also OK
    uint8_t resolutionBits = 12; // 12 bits (0..4095) gives fine steps
    // Pulse widths in microseconds (tweak if needed)
    uint16_t usDeploy       = 700;
    uint16_t usRetract      = 1500;
    uint16_t usSelfTest     = 1800;
    uint16_t usAlarmRelease = 2200;
  };

  explicit BLTouch(const Config& cfg) : cfg_(cfg) {}

  bool begin() {
    // PWM setup (LEDC)
    ledcSetup(cfg_.ledcChannel, cfg_.freqHz, cfg_.resolutionBits);
    ledcAttachPin(cfg_.pwmPin, cfg_.ledcChannel);
    pinMode(cfg_.triggerPin, INPUT_PULLUP); // White wire usually active LOW
    // Put probe in a known state
    return retract();
  }

  // High-level commands
  bool deploy()        { return writePulseUs(cfg_.usDeploy); }
  bool retract()       { return writePulseUs(cfg_.usRetract); }
  bool selfTest()      { return writePulseUs(cfg_.usSelfTest); }
  bool alarmRelease()  { return writePulseUs(cfg_.usAlarmRelease); }

  // Raw pulse write (µs)
  bool writePulseUs(uint16_t us) {
    uint32_t duty = pulseUsToDuty(us);
    ledcWrite(cfg_.ledcChannel, duty);
    // Keep pulse for a short time; BLTouch latches command on repeated frames.
    // With servo PWM, the duty persists each period; a small delay helps ensure frames are sent.
    delay(20); // ~1 frame at 50 Hz
    return true;
  }

  // Read current trigger level (LOW when triggered on many setups)
  bool isTriggered() const {
    return digitalRead(cfg_.triggerPin) == LOW;
  }

  // Convert µs pulse to LEDC duty counts at given freq/resolution.
  uint32_t pulseUsToDuty(uint16_t us) const {
    const uint32_t maxDuty = (1u << cfg_.resolutionBits) - 1u;
    const float periodUs = 1e6f / float(cfg_.freqHz);
    float dutyFrac = float(us) / periodUs;      // fraction of the period high
    uint32_t duty = uint32_t(dutyFrac * maxDuty + 0.5f);
    if (duty > maxDuty) duty = maxDuty;
    return duty;
  }

private:
  Config cfg_;
};
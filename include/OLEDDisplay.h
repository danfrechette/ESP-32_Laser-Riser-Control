#pragma once
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>




class OLEDDisplay {
public:
    OLEDDisplay(uint8_t address = 0x3C, int8_t sda = -1, int8_t scl = -1);

    bool begin();
    void clear();
    void showText(const String &text, uint8_t size = 1, uint8_t x = 0, uint8_t y = 0);
    void showStatus(const String &label, const String &value);
    void update();  // for future animations or queued rendering

private:
    uint8_t _address;
    int8_t _sda, _scl;
    Adafruit_SSD1306 _display;
};

extern OLEDDisplay oled;
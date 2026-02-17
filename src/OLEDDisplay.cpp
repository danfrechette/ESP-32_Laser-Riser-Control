#include "OLEDDisplay.h"

OLEDDisplay oled(0x3C, 21, 22);

OLEDDisplay::OLEDDisplay(uint8_t address, int8_t sda, int8_t scl)
    : _address(address),
      _sda(sda),
      _scl(scl),
      _display(128, 64, &Wire, -1) {}

bool OLEDDisplay::begin() {
    if (_sda != -1 && _scl != -1) {
        Wire.begin(_sda, _scl);
    } else {
        Wire.begin();
    }

    if (!_display.begin(SSD1306_SWITCHCAPVCC, _address)) {
        return false;
    }

    _display.clearDisplay();
    _display.setTextColor(SSD1306_WHITE);
    _display.display();
    return true;
}

void OLEDDisplay::clear() {
    _display.clearDisplay();
    _display.display();
}

void OLEDDisplay::showText(const String &text, uint8_t size, uint8_t x, uint8_t y) {
    _display.clearDisplay();
    _display.setTextSize(size);
    _display.setCursor(x, y);
    _display.print(text);
    _display.display();
}

void OLEDDisplay::showStatus(const String &label, const String &value) {
    _display.clearDisplay();
    _display.setTextSize(1);
    _display.setCursor(0, 0);
    _display.print(label);

    _display.setCursor(0, 16);
    _display.setTextSize(2);
    _display.print(value);

    _display.display();
}

void OLEDDisplay::update() {
    // Reserved for animations, scrolling, queued frames, etc.
}

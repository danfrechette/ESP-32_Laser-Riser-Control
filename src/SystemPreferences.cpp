#include <Preferences.h>
#include <FS.h>
#include <LittleFS.h>

Preferences prefs;

void saveJsonSettings(const String& json) {
    File f = LittleFS.open("/settings.json", "w");
    f.print(json);
    f.close();
}

String loadJsonSettings() {
    File f = LittleFS.open("/settings.json", "r");
    return f.readString();
}


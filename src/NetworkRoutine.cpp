#include "SystemConfig.h"
#include <esp_wifi.h>

extern MessageBuilder Msg;

enum class NetState {
    AP_ONLY,
    STA_CONNECTED,
    STA_CONNECTING,
    STA_FAILED,
    WIFI_OFF
};

const char* netStateToString(NetState s) {
    switch (s) {
        case NetState::AP_ONLY:        return "AP Only";
        case NetState::STA_CONNECTED:  return "STA Connected";
        case NetState::STA_CONNECTING: return "STA Connecting";
        case NetState::STA_FAILED:     return "STA Failed";
        case NetState::WIFI_OFF:       return "WiFi Off";
    }
    return "Unknown";
}

String getWifiStatusString() {
    String s;

    wifi_mode_t mode;
    esp_wifi_get_mode(&mode);

    // WiFi Off
    if (mode == WIFI_MODE_NULL) {
        return "WiFi Off";
    }

    // AP Info
    if (mode == WIFI_MODE_AP || mode == WIFI_MODE_APSTA) {
        s += "AP: ";
        s += WiFi.softAPSSID();
        s += "\nIP: ";
        s += WiFi.softAPIP().toString() + "\n";
    }

    // STA Info
    wl_status_t st = WiFi.status();

    if (mode == WIFI_MODE_STA || mode == WIFI_MODE_APSTA) {
        switch (st) {
            case WL_CONNECTED:
                s += "STA: Connected \n";
                s += WiFi.SSID();
                s += "\nIP: ";
                s += WiFi.localIP().toString() + "\n";
                break;

            case WL_IDLE_STATUS:
                s += "STA: Idle\n";
                break;

            case WL_DISCONNECTED:
                s += "STA: Disconnected\n";
                break;

            case WL_NO_SSID_AVAIL:
                s += "STA: SSID Not Found\n";
                break;

            case WL_CONNECT_FAILED:
                s += "STA: Connect Failed\n";
                break;

            default:
                s += "STA: Unknown State\n";
                break;
        }
    }

    return s;
}


void applyWifiConfig() {
    Msg.clear();
    Serial.println("Configuring WiFi…");

    WiFi.disconnect(true);   // drop STA connection + erase old creds
    WiFi.softAPdisconnect(true); // drop AP if running
    WiFi.mode(WIFI_OFF);
    delay(100);

    WiFi.mode(WIFI_AP_STA);

    // --- AP Mode ---
    if (!cfg.esp32_ssid.isEmpty()) {
        bool apOK = WiFi.softAP(cfg.esp32_ssid.c_str(), cfg.esp32_pswd.c_str());

        if (!apOK) {
            Serial.println("SoftAP failed, continuing anyway");
        } else {
            Serial.print("IP: ");
            Serial.println(WiFi.softAPIP().toString().c_str());
            Msg.add("SSID: %s\n", cfg.esp32_ssid);
            Msg.add("IP: %s\n", WiFi.softAPIP().toString().c_str());
        }
    }

    // --- STA Mode ---
    if (!cfg.netwrk_ssid.isEmpty()) {
        WiFi.begin(cfg.netwrk_ssid.c_str(), cfg.netwrk_pswd.c_str());
        WiFi.setAutoReconnect(true);

        unsigned long start = millis();
        while (WiFi.status() != WL_CONNECTED && millis() - start < 5000) {
            delay(100);
        }
        if (WiFi.status() == WL_CONNECTED) {
            Serial.print("STA IP: ");
            Serial.println(WiFi.localIP());
            Msg.add("Joined home network:\n");
        } else {
            Serial.println("STA connect failed, continuing in AP-only mode");
            Msg.add("Failed home network:\n");
        }

        Serial.printf("Connecting to STA: %s\n", cfg.netwrk_ssid.c_str());
    }

    // --- mDNS ---
    if (!cfg.esp32_hostname.isEmpty()) {
        MDNS.end();

        if (!MDNS.begin(cfg.esp32_hostname.c_str())) {
           Serial.println("mDNS failed, continuing");
           Msg.add("mDNS failed\n");
         } else{
           Serial.printf("mDNS: %s.local\n", cfg.esp32_hostname.c_str());
           Msg.add("mDNS: %s.local\n", cfg.esp32_hostname.c_str());
         }
    }

    Serial.println(Msg.c_str());
    oled.showText(Msg.c_str(), 1, 0, 0);
    Msg.clear();
}


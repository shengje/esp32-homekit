#include <ESP8266WiFi.h>
#include <arduino_homekit_server.h>

// 改成家裡的 2.4GHz Wi-Fi
const char* ssid = "你的 WiFi 名稱";
const char* wifiPassword = "你的 WiFi 密碼";
const int LED_PIN = 2;  // D4，板載 LED，低電位亮

// 配件定義在 my_accessory.c
extern "C" homekit_server_config_t config;
extern "C" homekit_characteristic_t cha_switch_on;

void onSwitchChange(const homekit_value_t value) {
    if (value.format != homekit_format_bool) return;
    digitalWrite(LED_PIN, value.bool_value ? LOW : HIGH);
    Serial.println(value.bool_value ? "ON" : "OFF");
}

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    digitalWrite(LED_PIN, HIGH);
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, wifiPassword);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    Serial.println(WiFi.localIP());
    cha_switch_on.setter = onSwitchChange;
    arduino_homekit_setup(&config);
}

void loop() {
    arduino_homekit_loop();
    delay(10);
}

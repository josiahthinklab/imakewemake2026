#include <WiFi.h>

const char* ssid = "ESP32-Team1";  // network name
const char* pass = "12345678";     // at least 8 characters

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Starting access point...");
  WiFi.onEvent(onJoin, ARDUINO_EVENT_WIFI_AP_STAIPASSIGNED);
  WiFi.onEvent(onLeave, ARDUINO_EVENT_WIFI_AP_STADISCONNECTED);
  WiFi.softAP(ssid, pass);
  Serial.print("Join ");
  Serial.println(ssid);
  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {}

void onJoin(arduino_event_id_t event, arduino_event_info_t info) {
  Serial.print("A device joined. Its IP: ");
  Serial.println(IPAddress(info.wifi_ap_staipassigned.ip.addr));
  Serial.print("Devices connected: ");
  Serial.println(WiFi.softAPgetStationNum());
}

void onLeave(arduino_event_id_t event, arduino_event_info_t info) {
  Serial.println("A device left.");
  Serial.print("Devices connected: ");
  Serial.println(WiFi.softAPgetStationNum());
}

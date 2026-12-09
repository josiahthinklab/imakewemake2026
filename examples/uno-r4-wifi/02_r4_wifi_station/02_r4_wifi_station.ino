#include "WiFiS3.h"

const char* ssid = "YourWiFi";      // your WiFi or hotspot name (2.4 GHz)
const char* pass = "YourPassword";  // its password

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    WiFi.begin(ssid, pass);
    delay(5000);
  }
  Serial.println();
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {}

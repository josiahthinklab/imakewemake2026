#include <WiFi.h>

const char* ssid = "YourWiFi";      // your WiFi or hotspot name (2.4 GHz)
const char* pass = "YourPassword";  // its password

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining WiFi...");
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {}

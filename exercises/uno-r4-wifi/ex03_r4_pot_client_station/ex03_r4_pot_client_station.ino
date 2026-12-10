#include "WiFiS3.h"

#define POT_PIN A0                 // pot middle leg

const char* ssid = "R4-Team1";     // the LED board's network name
const char* pass = "12345678";     // and its password
WiFiClient client;
int lastLevel = -1;                // the level we sent last

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining the LED board...");
  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);
    delay(5000);
  }
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  int value = analogRead(POT_PIN);             // 0 to 1023
  int level = map(value, 0, 1023, 0, 255);     // 0 to 255, for analogWrite
  if (abs(level - lastLevel) < 3) return;      // knob did not move: send nothing
  int code = 0;
  if (client.connect("192.168.4.1", 80)) {     // ask, then wait for the answer
    client.println("GET /led?level=" + String(level) + " HTTP/1.0");
    client.println("Host: 192.168.4.1");
    client.println();
    String status = client.readStringUntil('\n');   // "HTTP/1.1 200 OK"
    code = status.substring(9, 12).toInt();
    client.stop();
  }
  Serial.println(String(level) + " -> " + String(code));   // 200 means OK
  lastLevel = level;
}

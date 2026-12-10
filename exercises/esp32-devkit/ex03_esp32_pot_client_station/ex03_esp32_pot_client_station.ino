#include <WiFi.h>
#include <HTTPClient.h>

#define POT_PIN 34                 // pot middle leg, an ADC1 pin

const char* ssid = "ESP32-Team1";  // the LED board's network name
const char* pass = "12345678";     // and its password
int lastLevel = -1;                // the level we sent last

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining the LED board...");
  analogSetAttenuation(ADC_11db);  // widest range: about 0.15 to 3.1 V
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  int value = analogRead(POT_PIN);             // 0 to 4095
  int level = map(value, 0, 4095, 0, 255);     // 0 to 255, for analogWrite
  if (abs(level - lastLevel) < 3) return;      // knob did not move: send nothing
  HTTPClient http;
  http.begin("http://192.168.4.1/led?level=" + String(level));
  int code = http.GET();                       // ask, then wait for the answer
  http.end();
  Serial.println(String(level) + " -> " + String(code));   // 200 means OK
  lastLevel = level;
}

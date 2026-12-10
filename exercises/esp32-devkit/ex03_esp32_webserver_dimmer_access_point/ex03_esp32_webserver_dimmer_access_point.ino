#include <WiFi.h>
#include <WebServer.h>

#define LED_PIN 2                  // built-in LED is on pin D2

const char* ssid = "ESP32-Team1";  // network name
const char* pass = "12345678";     // at least 8 characters

WebServer server(80);              // web pages use port 80

// For this path, call this function.
void routes() {
  server.on("/led", setLed);
  server.onNotFound(notFound);
}

// Example: /led?level=128 sets the LED to half brightness.
void setLed() {
  int level = server.arg("level").toInt();   // the number after level=
  level = constrain(level, 0, 255);
  analogWrite(LED_PIN, level);                // 0 = off, 255 = full
  server.send(200, "text/plain", "LED level " + String(level));
}

void notFound() {
  server.send(404, "text/plain", "No such page");
}

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Starting access point...");
  WiFi.softAP(ssid, pass);
  Serial.println(WiFi.softAPIP());
  routes();
  server.begin();
}

void loop() {
  server.handleClient();  // answer a waiting client
}

#include <WiFi.h>
#include <WebServer.h>

#define LED_PIN 2                  // built-in LED is on pin D2

const char* ssid = "YourHotspot";  // your hotspot name (2.4 GHz)
const char* pass = "YourPassword"; // its password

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
  Serial.println("Uploaded! Joining the hotspot...");
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());  // the pot board sends to this address
  routes();
  server.begin();
}

void loop() {
  server.handleClient();  // answer a waiting client
}

#include "WiFiS3.h"

#define LED_PIN 9                  // external LED + 330 ohm resistor on D9, a PWM pin

const char* ssid = "YourHotspot";  // your hotspot name (2.4 GHz)
const char* pass = "YourPassword"; // its password

WiFiServer server(80);             // web pages use port 80
WiFiClient client;                 // the client that is asking right now

// For this path, call this function.
void routes(String path) {
  if (path.startsWith("/led?level=")) setLed(path.substring(11));
  else notFound();
}

// Example: /led?level=128 sets the LED to half brightness.
void setLed(String number) {
  int level = number.toInt();                 // the number after level=
  level = constrain(level, 0, 255);
  analogWrite(LED_PIN, level);                // 0 = off, 255 = full
  reply(200, "text/plain", "LED level " + String(level));
}

void notFound() {
  reply(404, "text/plain", "No such page");
}

// Writes the answer the way browsers expect it.
void reply(int code, String type, String text) {
  client.println("HTTP/1.1 " + String(code) + (code == 200 ? " OK" : " Not Found"));
  client.println("Content-Type: " + type);
  client.println("Connection: close");
  client.println();
  client.print(text);
}

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining the hotspot...");
  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);
    delay(5000);
  }
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());  // the pot board sends to this address
  server.begin();
}

void loop() {
  client = server.available();
  if (client) {
    String line = client.readStringUntil('\n');  // "GET /led?level=128 HTTP/1.1"
    if (line.length() > 0) {                     // empty: a spare connection, no request
      int start = line.indexOf(' ') + 1;
      String path = line.substring(start, line.indexOf(' ', start));
      routes(path);                              // "/led?level=128"
    }
    client.stop();
  }
}

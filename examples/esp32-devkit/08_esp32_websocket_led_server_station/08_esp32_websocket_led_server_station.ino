#include <WiFi.h>
#include <WebSocketsServer.h>

#define LED_PIN 2                  // built-in LED is on pin D2

const char* ssid = "YourHotspot";  // your hotspot name (2.4 GHz)
const char* pass = "YourPassword"; // its password

WebSocketsServer ws(81);           // the WebSocket uses port 81

// Runs by itself when a message arrives. msg holds the level, e.g. "128".
void onMessage(String msg) {
  int level = msg.toInt();           // "128" becomes 128
  level = constrain(level, 0, 255);  // keep it in 0 to 255
  analogWrite(LED_PIN, level);       // 0 = off, 255 = full
  Serial.println("PWM " + String(level));    // e.g. PWM 127
}

void onEvent(uint8_t from, WStype_t type, uint8_t* payload, size_t length) {
  if (type == WStype_TEXT) onMessage((char*)payload);
}

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining the hotspot...");
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.println(WiFi.localIP());  // note this IP
  ws.begin();
  ws.onEvent(onEvent);
}

void loop() {
  ws.loop();  // reads new messages
}

#include "WiFiS3.h"
#include <WebSocketsServer.h>

const char* ssid = "YourHotspot";  // your hotspot name (2.4 GHz)
const char* pass = "YourPassword"; // its password

WebSocketsServer ws(81);           // the WebSocket uses port 81

// Passes a message on to every client except the one that sent it.
void passOn(uint8_t from, String msg) {
  for (uint8_t i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) {
    if (i != from && ws.clientIsConnected(i)) ws.sendTXT(i, msg);
  }
}

// Runs by itself when a message arrives, e.g. "led,128" or "pot,2048".
void onMessage(uint8_t from, String msg) {
  Serial.println("Client " + String(from) + ": " + msg);
  passOn(from, msg);
}

void onEvent(uint8_t from, WStype_t type, uint8_t* payload, size_t length) {
  if (type == WStype_CONNECTED) {
    Serial.println("Client " + String(from) + " joined");
  }
  if (type == WStype_TEXT) onMessage(from, (char*)payload);
}

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining the hotspot...");
  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);
    delay(5000);
  }
  Serial.println(WiFi.localIP());  // type this IP on the web page
  ws.begin();
  ws.onEvent(onEvent);
}

void loop() {
  ws.loop();  // reads new messages and passes them on
}

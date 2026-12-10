#include "WiFiS3.h"
#include <WebSocketsServer.h>

const char* ssid = "YourHotspot";  // your hotspot name (2.4 GHz)
const char* pass = "YourPassword"; // its password

WebSocketsServer ws(81);           // the WebSocket uses port 81
unsigned long lastSeen[WEBSOCKETS_SERVER_CLIENT_MAX];  // last reply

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

// Silent for 60 s means the heartbeat failed: drop it.
void checkHeartbeat() {
  for (uint8_t i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) {
    if (lastSeen[i] == 0) continue;  // not joined yet
    if (ws.clientIsConnected(i) && millis() - lastSeen[i] > 60000) {
      Serial.println("Heartbeat failed: client " + String(i) + " is silent");
      ws.disconnect(i);
      Serial.println("Dropped client " + String(i));
    }
  }
}

// A board joined.
void onJoin(uint8_t client) {
  Serial.println("Client " + String(client) + " joined");
}

// A board left.
void onLeave(uint8_t client) {
  Serial.println("Client " + String(client) + " disconnected");
  lastSeen[client] = 0;  // the slot is free again
}

// The library calls this on every event. Leave it as it is.
void onEvent(uint8_t client, WStype_t type, uint8_t* payload, size_t length) {
  lastSeen[client] = millis();
  if (type == WStype_CONNECTED)    onJoin(client);
  if (type == WStype_DISCONNECTED) onLeave(client);
  if (type == WStype_TEXT)         onMessage(client, (char*)payload);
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
  Serial.println(WiFi.localIP());  // type this IP on the web page
  ws.begin();
  ws.onEvent(onEvent);
  ws.enableHeartbeat(2000, 1000, 0);  // ping every 2 s
}

void loop() {
  ws.loop();  // reads new messages and passes them on
  checkHeartbeat();
}

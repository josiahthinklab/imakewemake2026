#include <WiFi.h>
#include <WebSocketsServer.h>

#define LED_PIN 2                  // built-in LED is on pin D2
#define POT_PIN 34                 // an ADC1 pin

const char* ssid = "YourHotspot";  // your hotspot name (2.4 GHz)
const char* pass = "YourPassword"; // its password

WebSocketsServer ws(81);           // the WebSocket uses port 81
unsigned long lastSeen[WEBSOCKETS_SERVER_CLIENT_MAX];  // last reply
int lastAngle = -100;              // the angle we sent last

// Sends text to every connected client: here, the servo board.
void sendMessage(String text) {
  ws.broadcastTXT(text);
}

// Runs when a message arrives: the servo board's level, e.g. "128".
void onMessage(String msg) {
  int level = msg.toInt();           // "128" becomes 128
  level = constrain(level, 0, 255);  // keep it in 0 to 255
  analogWrite(LED_PIN, level);       // 0 = off, 255 = full
  Serial.println("PWM " + String(level));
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

// One client only: close its dead old connection.
void dropOldConnections(uint8_t from) {
  int found = 0;
  for (uint8_t i = 0; i < WEBSOCKETS_SERVER_CLIENT_MAX; i++) {
    if (i != from && ws.clientIsConnected(i)) {
      ws.disconnect(i);
      found++;
    }
  }
  Serial.println("Dead connections found: " + String(found));
  if (found > 0) Serial.println("Dropped " + String(found) + " dead connection(s)");
}

// A board joined.
void onJoin(uint8_t client) {
  dropOldConnections(client);
  lastAngle = -100;  // resend the angle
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
  if (type == WStype_TEXT)         onMessage((char*)payload);
}

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining the hotspot...");
  analogSetAttenuation(ADC_11db);  // read 0.15 to 3.1 V
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());  // note this IP
  ws.begin();
  ws.onEvent(onEvent);
  ws.enableHeartbeat(2000, 1000, 0);  // ping every 2 s
}

void loop() {
  ws.loop();                               // reads new messages
  checkHeartbeat();
  if (ws.connectedClients() == 0) return;  // nobody connected yet: wait
  int value = analogRead(POT_PIN);         // 0 to 4095
  int angle = map(value, 0, 4095, 0, 180);
  if (abs(angle - lastAngle) < 3) return;  // knob did not move
  sendMessage(String(angle));              // the servo board turns to it
  Serial.println("Pot " + String(value) + " -> sent " + String(angle));
  lastAngle = angle;
}

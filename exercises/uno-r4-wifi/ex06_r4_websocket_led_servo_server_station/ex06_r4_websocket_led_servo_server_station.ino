#include "WiFiS3.h"
#include <WebSocketsServer.h>
#include <Servo.h>

#define LED_PIN 9                  // external LED + 330 ohm resistor on D9, a PWM pin
#define SERVO_PIN 6                // servo signal wire

const char* ssid = "YourHotspot";  // your hotspot name (2.4 GHz)
const char* pass = "YourPassword"; // its password

WebSocketsServer ws(81);           // the WebSocket uses port 81
unsigned long lastSeen[WEBSOCKETS_SERVER_CLIENT_MAX];  // last reply
Servo servo;

// Turns the servo: 0 to 180 degrees.
void setServo(int angle) {
  servo.write(angle);
}

// Runs by itself when a message arrives, e.g. "127,90".
void onMessage(String msg) {
  int comma = msg.indexOf(',');                  // where the comma is
  if (comma < 0) return;                         // no comma: ignore it
  int level = msg.substring(0, comma).toInt();   // before the comma: 127
  int angle = msg.substring(comma + 1).toInt();  // after the comma: 90
  level = constrain(level, 0, 255);
  angle = constrain(angle, 0, 180);
  analogWrite(LED_PIN, level);                   // pot 1 sets the LED
  setServo(angle);                               // pot 2 sets the servo
  Serial.println("PWM " + String(level) + ", angle " + String(angle));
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
  servo.attach(SERVO_PIN);
  setServo(90);                    // start at 90 degrees
  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);
    delay(5000);
  }
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());  // note this IP
  ws.begin();
  ws.onEvent(onEvent);
  ws.enableHeartbeat(2000, 1000, 0);  // ping every 2 s
}

void loop() {
  ws.loop();  // reads new messages
  checkHeartbeat();
}

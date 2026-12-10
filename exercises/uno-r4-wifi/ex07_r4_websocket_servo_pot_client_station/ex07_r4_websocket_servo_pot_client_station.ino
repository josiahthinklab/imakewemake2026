#include "WiFiS3.h"
#include <WebSocketsClient.h>
#include <Servo.h>

#define SERVO_PIN 6                     // servo signal wire
#define POT_PIN A0                      // pot middle leg

const char* ssid = "YourHotspot";       // your hotspot (2.4 GHz)
const char* pass = "YourPassword";      // its password
const char* serverIP = "192.168.1.50";  // the LED board's IP

WebSocketsClient ws;
Servo servo;
int lastLevel = -100;                   // the level we sent last

// Turns the servo: 0 to 180 degrees.
void setServo(int angle) {
  servo.write(angle);
}

// Sends text to the LED board over the open connection.
void sendMessage(String text) {
  ws.sendTXT(text);
}

// Runs when a message arrives: the LED board's angle, e.g. "90".
void onMessage(String msg) {
  int angle = msg.toInt();           // "90" becomes 90
  angle = constrain(angle, 0, 180);  // keep it in 0 to 180
  setServo(angle);
  Serial.println("Angle " + String(angle));
}

// The server accepted us.
void onConnect() {
  Serial.println("Server connected");
  lastLevel = -100;  // resend the level
}

// The server is gone.
void onLost() {
  Serial.println("Server lost");
}

// The library calls this on every event. Leave it as it is.
void onEvent(WStype_t type, uint8_t* payload, size_t length) {
  if (type == WStype_CONNECTED)    onConnect();
  if (type == WStype_DISCONNECTED) onLost();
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
  Serial.println(WiFi.localIP());
  ws.begin(serverIP, 81, "/");     // open the connection once
  ws.onEvent(onEvent);
  ws.setReconnectInterval(2000);   // if it drops, retry every 2 s
}

void loop() {
  ws.loop();                               // keeps the connection open
  if (!ws.isConnected()) return;           // not open yet: wait
  int value = analogRead(POT_PIN);         // 0 to 1023
  int level = map(value, 0, 1023, 0, 255);
  if (abs(level - lastLevel) < 3) return;  // knob did not move
  sendMessage(String(level));              // the LED board dims to it
  Serial.println("Pot " + String(value) + " -> sent " + String(level));
  lastLevel = level;
}

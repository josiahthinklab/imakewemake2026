#include "WiFiS3.h"
#include <WebSocketsClient.h>
#include <Servo.h>

#define LED_PIN 9                       // external LED + 330 ohm resistor on D9, a PWM pin
#define SERVO_PIN 6                     // servo signal wire
#define POT_PIN A0                      // pot middle leg

const char* ssid = "YourHotspot";       // your hotspot (2.4 GHz)
const char* pass = "YourPassword";      // its password
const char* serverIP = "192.168.1.50";  // the middleman board's IP

WebSocketsClient ws;
Servo servo;
int lastValue = -100;                 // the pot value we sent last

// Turns the servo: 0 to 180 degrees.
void setServo(int angle) {
  servo.write(angle);
}

// Sends text to the middleman board over the open connection.
void sendMessage(String text) {
  ws.sendTXT(text);
}

// Runs by itself when a message arrives, e.g. "led,128" or "servo,90".
void onMessage(String msg) {
  int comma = msg.indexOf(',');
  if (comma < 0) return;                         // no comma: ignore it
  String name = msg.substring(0, comma);         // "led" or "servo"
  int value = msg.substring(comma + 1).toInt();  // 128
  if (name == "led") analogWrite(LED_PIN, constrain(value, 0, 255));
  if (name == "servo") setServo(constrain(value, 0, 180));
  Serial.println(name + " " + String(value));    // e.g. led 128
}

// The server accepted us.
void onConnect() {
  Serial.println("Server connected");
  lastValue = -100;  // resend the pot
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
  ws.loop();                                    // keeps the connection open
  if (!ws.isConnected()) return;                // not open yet: wait
  int value = analogRead(POT_PIN);              // 0 to 1023
  if (abs(value - lastValue) < 5) return;       // knob did not move
  sendMessage("pot," + String(value));          // e.g. "pot,2048"
  Serial.println("Sent pot," + String(value));
  lastValue = value;
}

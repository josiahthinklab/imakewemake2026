#include <WiFi.h>
#include <WebSocketsClient.h>

#define LED_PIN 2                       // built-in LED is on pin D2
#define SERVO_PIN 18                    // servo signal wire
#define POT_PIN 34                      // an ADC1 pin

const char* ssid = "YourHotspot";       // your hotspot (2.4 GHz)
const char* pass = "YourPassword";      // its password
const char* serverIP = "192.168.1.50";  // the middleman board's IP

WebSocketsClient ws;
int lastValue = -100;                 // the pot value we sent last

// Turns the servo: 0 to 180 degrees is a 544 to 2400 us pulse every 20 ms.
void setServo(int angle) {
  int us = map(angle, 0, 180, 544, 2400);
  ledcWrite(SERVO_PIN, us * 65535L / 20000);  // 65535 = the full 20 ms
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
  ledcAttach(SERVO_PIN, 50, 16);   // 50 pulses a second, 16-bit duty
  setServo(90);                    // start at 90 degrees
  analogSetAttenuation(ADC_11db);  // read 0.15 to 3.1 V
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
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
  int value = analogRead(POT_PIN);              // 0 to 4095
  if (abs(value - lastValue) < 20) return;      // knob did not move
  sendMessage("pot," + String(value));          // e.g. "pot,2048"
  Serial.println("Sent pot," + String(value));
  lastValue = value;
}

#include <WiFi.h>
#include <WebSocketsClient.h>

#define POT_PIN 34                      // an ADC1 pin

const char* ssid = "YourHotspot";       // your hotspot (2.4 GHz)
const char* pass = "YourPassword";      // its password
const char* serverIP = "192.168.1.50";  // the LED board's IP

WebSocketsClient ws;
int lastLevel = -100;                   // the level we sent last

// Sends text to the LED board over the open connection.
void sendMessage(String text) {
  ws.sendTXT(text);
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
  Serial.println(WiFi.localIP());
  ws.begin(serverIP, 81, "/");     // open the connection once
  ws.onEvent(onEvent);
  ws.setReconnectInterval(2000);   // if it drops, retry every 2 s
}

void loop() {
  ws.loop();                          // keeps the connection open
  if (!ws.isConnected()) return;      // not open yet: wait
  int value = analogRead(POT_PIN);    // 0 to 4095
  int level = map(value, 0, 4095, 0, 255);
  if (abs(level - lastLevel) < 3) return;  // knob did not move
  sendMessage(String(level));         // no waiting for an answer
  Serial.println("Pot " + String(value) + " -> sent " + String(level));
  lastLevel = level;
}

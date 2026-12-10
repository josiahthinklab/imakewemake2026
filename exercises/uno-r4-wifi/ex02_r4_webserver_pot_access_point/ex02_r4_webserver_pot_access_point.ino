#include "WiFiS3.h"

#define LED_PIN 13                 // built-in LED is on pin D13
#define POT_PIN A0                 // pot middle leg

const char* ssid = "R4-Team1";     // network name
const char* pass = "12345678";     // at least 8 characters

WiFiServer server(80);             // web pages use port 80
WiFiClient client;                 // the browser that is asking right now
bool ledOn = false;

// For this path, call this function.
void routes(String path) {
  if (path == "/") showPage();
  else if (path == "/on") turnOn();
  else if (path == "/off") turnOff();
  else if (path == "/pot") showPot();
  else notFound();
}

void showPage() {
  sendMessage(page());
}

void turnOn() {
  ledOn = true;
  digitalWrite(LED_PIN, HIGH);
  sendMessage("LED is on");
}

void turnOff() {
  ledOn = false;
  digitalWrite(LED_PIN, LOW);
  sendMessage("LED is off");
}

void showPot() {
  int value = analogRead(POT_PIN);   // 0 to 1023
  sendMessage("Pot value: " + String(value));
}

void notFound() {
  reply(404, "text/plain", "No such page");
}

// Sends a web page back to the browser.
void sendMessage(String html) {
  reply(200, "text/html", html);
}

// Writes the answer the way browsers expect it.
void reply(int code, String type, String text) {
  client.println("HTTP/1.1 " + String(code) + (code == 200 ? " OK" : " Not Found"));
  client.println("Content-Type: " + type);
  client.println("Connection: close");
  client.println();
  client.print(text);
}

// The web page: the LED state and two buttons.
String page() {
  String html = "<!DOCTYPE html><html><head>";
  html += "<meta name='viewport' content='width=device-width'>";
  html += "<style>body{font-family:sans-serif;text-align:center}";
  html += "button{font-size:2em;width:5em;margin:.3em}</style>";
  html += "</head><body><h1>LED Remote</h1>";
  html += "<p>LED is " + String(ledOn ? "ON" : "OFF") + "</p>";
  html += "<a href='/on'><button>ON</button></a>";
  html += "<a href='/off'><button>OFF</button></a>";
  html += "</body></html>";
  return html;
}

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Starting access point...");
  pinMode(LED_PIN, OUTPUT);
  WiFi.beginAP(ssid, pass);
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  client = server.available();
  if (client) {
    String line = client.readStringUntil('\n');  // "GET /on HTTP/1.1"
    if (line.length() > 0) {                     // empty: a spare connection, no request
      int start = line.indexOf(' ') + 1;
      String path = line.substring(start, line.indexOf(' ', start));
      routes(path);                              // "/on"
    }
    client.stop();
  }
}

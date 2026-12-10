#include <WiFi.h>
#include <WebServer.h>

#define LED_PIN 2                  // built-in LED is on pin D2
#define POT_PIN 34                 // pot middle leg, an ADC1 pin

const char* ssid = "ESP32-Team1";  // network name
const char* pass = "12345678";     // at least 8 characters

WebServer server(80);              // web pages use port 80
bool ledOn = false;

// For this path, call this function.
void routes() {
  server.on("/", showPage);
  server.on("/on", turnOn);
  server.on("/off", turnOff);
  server.on("/pot", showPot);
  server.onNotFound(notFound);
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
  int value = analogRead(POT_PIN);   // 0 to 4095
  sendMessage("Pot value: " + String(value));
}

void notFound() {
  server.send(404, "text/plain", "No such page");
}

// Sends a web page back to the browser.
void sendMessage(String html) {
  server.send(200, "text/html", html);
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
  analogSetAttenuation(ADC_11db);    // widest range: about 0.15 to 3.1 V
  WiFi.softAP(ssid, pass);
  Serial.println(WiFi.softAPIP());
  routes();
  server.begin();
}

void loop() {
  server.handleClient();  // answer a waiting browser
}

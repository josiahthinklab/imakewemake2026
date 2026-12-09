#include <WiFi.h>
#include <WebServer.h>

#define LED_PIN 2                  // built-in LED is on pin D2

const char* ssid = "YourWiFi";     // your WiFi or hotspot name (2.4 GHz)
const char* pass = "YourPassword"; // its password

WebServer server(80);              // web pages use port 80
bool ledOn = false;

// For this path, call this function.
void routes() {
  server.on("/", showPage);
  server.on("/on", turnOn);
  server.on("/off", turnOff);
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
  Serial.println("Uploaded! Joining WiFi...");
  pinMode(LED_PIN, OUTPUT);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());
  routes();
  server.begin();
}

void loop() {
  server.handleClient();  // answer a waiting browser
}

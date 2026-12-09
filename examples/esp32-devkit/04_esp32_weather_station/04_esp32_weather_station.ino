#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* ssid = "YourWiFi";      // your WiFi or hotspot name (2.4 GHz)
const char* pass = "YourPassword";  // its password

const char* url = "http://api.open-meteo.com/v1/forecast"
                  "?latitude=14.52&longitude=121.01"
                  "&current=temperature_2m,relative_humidity_2m"
                  "&timezone=Asia/Manila";

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining WiFi...");
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());

  HTTPClient http;
  http.begin(url);
  if (http.GET() == 200) {
    String json = http.getString();

    JsonDocument doc;
    deserializeJson(doc, json);         // read the JSON
    float temp = doc["current"]["temperature_2m"];
    int humidity = doc["current"]["relative_humidity_2m"];
    String when = doc["current"]["time"];
    when.replace("T", " ");

    Serial.println("Time: " + when);
    Serial.println("Temperature: " + String(temp) + " C");
    Serial.println("Humidity: " + String(humidity) + " %");
  }
  http.end();
}

void loop() {}

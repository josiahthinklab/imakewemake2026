#include "WiFiS3.h"
#include <ArduinoJson.h>

const char* ssid = "YourWiFi";      // your WiFi or hotspot name (2.4 GHz)
const char* pass = "YourPassword";  // its password

const char* host = "api.open-meteo.com";
const char* path = "/v1/forecast"
                   "?latitude=14.52&longitude=121.01"
                   "&current=temperature_2m,relative_humidity_2m"
                   "&timezone=Asia/Manila";

WiFiClient client;

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Joining WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    WiFi.begin(ssid, pass);
    delay(5000);
  }
  Serial.println("Successfully connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());

  if (client.connect(host, 80)) {
    client.println("GET " + String(path) + " HTTP/1.0");
    client.println("Host: " + String(host));
    client.println();
    client.find("\r\n\r\n");            // skip the headers
    String json = client.readString();
    client.stop();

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
}

void loop() {}

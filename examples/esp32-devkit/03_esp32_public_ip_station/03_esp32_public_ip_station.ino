#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "YourWiFi";      // your WiFi or hotspot name (2.4 GHz)
const char* pass = "YourPassword";  // its password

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
  http.begin("http://checkip.amazonaws.com");  // the address we ask
  int code = http.GET();                       // 200 means OK
  if (code == 200) {
    String ip = http.getString();              // the answer, as text
    Serial.print("My IP on the internet: ");
    Serial.println(ip);
  } else {
    Serial.println("No answer. Code: " + String(code));
  }
  http.end();
}

void loop() {}

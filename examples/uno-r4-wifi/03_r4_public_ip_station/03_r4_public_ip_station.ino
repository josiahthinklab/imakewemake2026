#include "WiFiS3.h"

const char* ssid = "YourWiFi";      // your WiFi or hotspot name (2.4 GHz)
const char* pass = "YourPassword";  // its password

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

  if (client.connect("checkip.amazonaws.com", 80)) {  // the address we ask
    client.println("GET / HTTP/1.0");
    client.println("Host: checkip.amazonaws.com");
    client.println();
    client.find("\r\n\r\n");                          // skip the headers
    String ip = client.readString();                 // the answer, as text
    Serial.print("My IP on the internet: ");
    Serial.println(ip);
    client.stop();
  } else {
    Serial.println("No answer.");
  }
}

void loop() {}

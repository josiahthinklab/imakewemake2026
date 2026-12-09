#include "WiFiS3.h"

const char* ssid = "R4-Team1";     // network name
const char* pass = "12345678";     // at least 8 characters
int status = WL_IDLE_STATUS;

void setup() {
  Serial.begin(115200);
  Serial.println("Uploaded! Starting access point...");
  status = WiFi.beginAP(ssid, pass);
  Serial.print("Join ");
  Serial.println(ssid);
  Serial.print("R4 IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  if (WiFi.status() != status) {   // something changed
    status = WiFi.status();
    if (status == WL_AP_CONNECTED) {
      Serial.println("A device joined.");
    } else {
      Serial.println("A device left.");
    }
  }
}

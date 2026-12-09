#define LED_PIN 13           // built-in LED is on pin D13
#define DELAY_MS 500        // time on and time off, in milliseconds

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(DELAY_MS);
  digitalWrite(LED_PIN, LOW);
  delay(DELAY_MS);
}

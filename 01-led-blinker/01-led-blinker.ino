// Blink the built-in LED on an Arduino Uno.
// On most Uno boards, the built-in LED is connected to pin 13.

const int LED_PIN = LED_BUILTIN;
const unsigned long BLINK_INTERVAL_MS = 1000;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(BLINK_INTERVAL_MS);

  digitalWrite(LED_PIN, LOW);
  delay(BLINK_INTERVAL_MS);
}

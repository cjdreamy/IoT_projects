#include <LiquidCrystal.h>

// LCD pins: RS, Enable, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

void setup() {
  lcd.begin(16, 2);
  lcd.print("Hello, Arduino!");
  lcd.setCursor(0, 1);
  lcd.print("LCD is working");
}

void loop() {
  // The message stays on the display, so nothing needs to repeat here.
}

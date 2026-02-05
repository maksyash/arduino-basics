#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <NewPing.h>

#define TRIGGER_PIN 12
#define ECHO_PIN 11
#define MAX_DISTANCE 200

NewPing sr04(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.print("Distance=");
}

void loop() {
  delay(500);
  lcd.setCursor(9, 0);
  lcd.print("    ");
  lcd.setCursor(9, 0);
  lcd.print(sr04.ping_cm());
}

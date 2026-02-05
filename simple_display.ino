#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
uint8_t symbol[6][8] = {                //каждый символ состоит из 8 байт
        {0, 0, 18, 20, 24, 20, 18, 0},  // к
        {0, 0, 17, 19, 21, 25, 17, 0},  // и
        {10, 4, 17, 19, 21, 25, 17, 0}, // й
        {0, 0, 15, 17, 15, 5, 9, 0},    // я
        {0, 0, 14, 17, 6, 17, 14, 0},   // з
        {0, 0, 17, 17, 29, 19, 29, 0}}; // ы
int button = 2;
int counter = 0;
bool lastState = LOW;

void setup() {
    pinMode(button, INPUT);
    lcd.init();
    lcd.backlight();
    lcd.createChar(1, symbol[0]);
    lcd.createChar(2, symbol[1]);
    lcd.createChar(3, symbol[2]);
    lcd.createChar(4, symbol[3]);
    lcd.createChar(5, symbol[4]);
    lcd.createChar(6, symbol[5]);
    lcd.setCursor(0, 0);
    lcd.print("Pycc\1\2\3 \4\5\6\1");
}

void loop() {
    bool state = digitalRead(button);
    if (state == HIGH && lastState == LOW) {
        counter++;
        lcd.setCursor(0, 1);
        lcd.print(counter);
        delay(200);
    }
    lastState = state;
}  
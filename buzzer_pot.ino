#define BUZ_PIN 3
#define POT_PIN A0

void setup() {
}

void loop() {
    int hz = analogRead(POT_PIN) * 20; // до 20 кГц
    tone(BUZ_PIN, hz);
    delay(10);
}
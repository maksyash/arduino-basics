#define SERVO_PIN 3
#define POT_PIN 0

void setup() {
    pinMode(SERVO_PIN, OUTPUT);
}

void loop() {
    int pulse = map(analogRead(POT_PIN), 0, 1023, 500, 2500);

    digitalWrite(SERVO_PIN, HIGH);
    delayMicroseconds(pulse);
    digitalWrite(SERVO_PIN, LOW);

    delay(20);  // 50 Hz
}
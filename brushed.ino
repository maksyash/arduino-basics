#define MOTOR_PIN 2

void setup() {
  pinMode(MOTOR_PIN, OUTPUT);
}

void loop() {
  digitalWrite(MOTOR_PIN, 1);
  delay(1000);
  digitalWrite(MOTOR_PIN, 0);
  delay(1000);
}

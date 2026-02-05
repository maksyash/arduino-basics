const int sensorD0 = 12;
const int led = 4;
bool result;

void setup() {
  pinMode(led, OUTPUT);
  result = false;
}

void loop() {
  int sensorValue = digitalRead(sensorD0);
  if(sensorValue == 1) {
    result = !result;
    digitalWrite(led, result);
    delay(100);
  }
}

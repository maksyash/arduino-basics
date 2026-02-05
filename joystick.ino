#define J_VRX 0
#define J_VRY 1
#define J_SW 3

void setup() {
  Serial.begin(115200);
  pinMode(J_SW, INPUT_PULLUP);
}

void loop() {
  Serial.print("x:");
  Serial.print(map(analogRead(J_VRX), 0, 1023, -100, 100));
  Serial.print(',');
  Serial.print("y:");
  Serial.print(map(analogRead(J_VRY), 0, 1023, -100, 100));
  Serial.print(',');
  Serial.print("button:");
  Serial.println(digitalRead(J_SW) * 100);
  delay(40);
}
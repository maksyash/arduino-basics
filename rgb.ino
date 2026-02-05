int red = 9;
int green = 10;
int blue = 11;

void setup() {
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(blue, OUTPUT);
}

void loop() {
  /*setColor(255, 0, 0);
  delay(1000);
  setColor(0, 255, 0);
  delay(1000);
  setColor(0, 0, 255);
  delay(1000);
  setColor(255, 255, 0);
  delay(1000);
  setColor(0, 255, 255);
  delay(1000);
  setColor(255, 0, 255);
  delay(1000);
  setColor(255, 255, 255);
  delay(1000);*/
  for (int i = 0; i <= 255; i++) {
      setColor(i, 255 - i, 0);
      delay(15);
  }
  for (int i = 0; i <= 255; i++) {
      setColor(255 - i, 0, i);
      delay(15);
  }
  for (int i = 0; i <= 255; i++) {
      setColor(0, i, 255 - i);
      delay(15);
  }
}

void setColor(int r, int g, int b) {
  analogWrite(red, r);
  analogWrite(green, g);
  analogWrite(blue, b);
}
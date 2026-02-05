bool flagNoLoop = 0;
bool isPressed;
int led_mode = 0;
bool isFading = false;
int i = 0;
unsigned long last_press;
void setup() {
  pinMode(2, INPUT_PULLUP);
  Serial.begin(9600);
  pinMode(3, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
}

void loop() {
  isPressed = !digitalRead(2);
  
  if (isPressed == 1 && flagNoLoop == 0 && millis() - last_press > 200) {
    flagNoLoop = 1;
    Serial.println("Button pressed");
    last_press = millis();
    switch(led_mode) {
      case 0: case 1: case 2: case 3: led_mode++;
        break;
      case 4: led_mode = 0;
        break;
    }
  }
  if (isPressed == 0 && flagNoLoop == 1) {
    flagNoLoop = 0;
    Serial.println("Button released");
  }
  if (i == 255) {
    isFading = true;
    i--;
  } else if(i == 0) {
    isFading = false;
    i++;
  } else {
    i = isFading ? i - 1 : i + 1;
  }
  switch (led_mode) {
    case 0: transfusion(i, 0, 0);
      break;
    case 1: transfusion(0, i, 0);
      break;
    case 2: transfusion(0, 0, i);
      break;
    case 3: transfusion(i, i, i);
      break;
    case 4: transfusion(0, 0, 0);
      break;
  }
  delay(10);
}

void transfusion(int val1, int val2, int val3) {
  analogWrite(3, val1);
  analogWrite(5, val2);
  analogWrite(6, val3);
}

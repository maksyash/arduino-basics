// приём команд с пульта
// приёмник подключать на прерывание по FALLING
#define IR_0 0x68
#define IR_1 0x30
#define IR_2 0x18
#define IR_3 0x7A
#define IR_4 0x10
#define IR_5 0x38
#define IR_6 0x5A
#define IR_7 0x42
#define IR_8 0x4A
#define IR_9 0x52
#define IR_100UP 0x98
#define IR_200UP 0xB0
#define IR_MINUS 0xE0
#define IR_PLUS 0xA8
#define IR_EQ 0x90
#define IR_VOL_DOWN_OR_PREV 0x22
#define IR_VOL_UP_OR_NEXT 0x2
#define IR_PLAY_PAUSE 0xC2
#define IR_CH_DOWN 0xA2
#define IR_CH 0x62
#define IR_CH_UP 0xE2

#include <NecDecoder.h>
NecDecoder ir;

void setup() {
  Serial.begin(115200);
  // подключил на D2, прерывание 0
  attachInterrupt(0, irIsr, FALLING);
}

// в прерывании вызываем tick()
void irIsr() {
  ir.tick();
}

void loop() {
  if (ir.available()) {
    // чтение кодов пульта
    /*Serial.print("0x");
    Serial.println(ir.readCommand(), HEX);*/
    switch (ir.readCommand()) {
      // выводим в порт, тут может быть ваш код
      case IR_0: Serial.println("Pressed 0"); break;
      case IR_1: Serial.println("Pressed 1"); break;
      case IR_2: Serial.println("Pressed 2"); break;
      case IR_3: Serial.println("Pressed 3"); break;
      case IR_4: Serial.println("Pressed 4"); break;
      case IR_5: Serial.println("Pressed 5"); break;
      case IR_6: Serial.println("Pressed 6"); break;
      case IR_7: Serial.println("Pressed 7"); break;
      case IR_8: Serial.println("Pressed 8"); break;
      case IR_9: Serial.println("Pressed 9"); break;
      case IR_100UP: Serial.println("Pressed 100+"); break;
      case IR_200UP: Serial.println("Pressed 200+"); break;
      case IR_MINUS: Serial.println("Pressed -"); break;
      case IR_PLUS: Serial.println("Pressed +"); break;
      case IR_EQ: Serial.println("Pressed EQ"); break;
      case IR_VOL_DOWN_OR_PREV: Serial.println("Pressed VOL- or PREV"); break;
      case IR_VOL_UP_OR_NEXT: Serial.println("Pressed VOL+ or NEXT"); break;
      case IR_PLAY_PAUSE: Serial.println("Pressed PLAY/PAUSE"); break;
      case IR_CH_DOWN: Serial.println("Pressed CH-"); break;
      case IR_CH: Serial.println("Pressed CH"); break;
      case IR_CH_UP: Serial.println("Pressed CH+"); break;
    }
  }
}
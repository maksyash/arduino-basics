#define CS_595 10
#define DAT_595 11
#define CLK_595 13
int step_number = 0;

#include <SPI.h>

void setup() {
  pinMode(CS_595, OUTPUT);
  //Подключаем столбцы
  for(int i = 2; i <= 9; i++) {
    pinMode(i, OUTPUT);
    digitalWrite(i, HIGH);
  }
  SPI.begin();
}

void paintRaws(const bool* str) {
  for(int i = 0; i < 8; i++)
    digitalWrite(i+2, str[i]);
}

void loop() {
  SPI.beginTransaction(SPISettings(1000000, MSBFIRST, SPI_MODE0));  // 1 MHz
  digitalWrite(CS_595, LOW);
  //Подключаем строки, здесь работаем уже не напрямую, а через сдвиговый регистр. Резисторы подключи к нему там, где идут выводы для светодиодов. Для столбцов резисторы подключать не нужно.
  step_number >= 2 ? step_number = 0 : step_number++;
  switch (step_number) {
      case 0: SPI.transfer(0b00100000);
        paintRaws((const bool[]){1,1,0,1,1,0,1,1});
        break;
      case 1: SPI.transfer(0b00000100);
        paintRaws((const bool[]){1,0,1,1,1,1,0,1});
        break;
      case 2: SPI.transfer(0b00000010);
        paintRaws((const bool[]){1,1,0,0,0,0,1,1});
        break;
  }

  digitalWrite(CS_595, HIGH);
  SPI.endTransaction();
  delay(2);
}

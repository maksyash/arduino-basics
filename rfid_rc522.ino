#include <SPI.h>
#include <MFRC522.h>
#define RST_PIN         9        // Пин rfid модуля RST
#define SS_PIN          10       // Пин rfid модуля SS
bool ledFlag = false;
MFRC522 rfid(SS_PIN, RST_PIN);   // Объект rfid модуля
MFRC522::MIFARE_Key key;         // Объект ключа
MFRC522::StatusCode status;      // Объект статуса
void setup() {
  Serial.begin(9600);              // Инициализация Serial
  pinMode(3, OUTPUT);
  SPI.begin();                     // Инициализация SPI
  rfid.PCD_Init();                 // Инициализация модуля
  rfid.PCD_SetAntennaGain(rfid.RxGain_max);  // Установка усиления антенны
  rfid.PCD_AntennaOff();           // Перезагружаем антенну
  rfid.PCD_AntennaOn();            // Включаем антенну
  for (byte i = 0; i < 6; i++) {   // Наполняем ключ
    key.keyByte[i] = 0xFF;         // Ключ по умолчанию 0xFFFFFFFFFFFF
  }
}
void loop() {
  // Занимаемся чем угодно
  static uint32_t rebootTimer = millis(); // Важный костыль против зависания модуля!
  if (millis() - rebootTimer >= 1000) {   // Таймер с периодом 1000 мс
    rebootTimer = millis();               // Обновляем таймер
    digitalWrite(RST_PIN, HIGH);          // Сбрасываем модуль
    delayMicroseconds(2);                 // Ждем 2 мкс
    digitalWrite(RST_PIN, LOW);           // Отпускаем сброс
    rfid.PCD_Init();                      // Инициализируем заного
  }
  // если поднесена метка
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    // запишем метку в 4 байта
    uint32_t ID;
    for (byte i = 0; i < 4; i++) {
      ID <<= 8;
      ID |= rfid.uid.uidByte[i];
    }
    ledFlag = !ledFlag;
    digitalWrite(3, ledFlag);
    // выведем
    Serial.println(ID, HEX);
    /* Аутентификация сектора, указываем блок безопасности #7 и ключ A */
    status = rfid.PCD_Authenticate(MFRC522::PICC_CMD_MF_AUTH_KEY_A, 7, &key, &(rfid.uid));
    if (status != MFRC522::STATUS_OK) {     // Если не окэй
      Serial.println("Auth error");         // Выводим ошибку
      return;
    }
    /* //Запись блока, указываем блок данных #6 
    uint8_t dataToWrite[16] = {                    // Массив на запись в блок (у меня по умол. в комплектных метках стояли такие байты во всех блоках данных)
      0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00
    };
    status = rfid.MIFARE_Write(6, dataToWrite, 16); // Пишем массив в блок 6
    if (status != MFRC522::STATUS_OK) {             // Если не окэй
      Serial.println("Write error");                // Выводим ошибку
      return;
    }*/
    /* Чтение блока, указываем блок данных #6 */
    uint8_t dataBlock[18];                          // Буфер для чтения
    uint8_t size = sizeof(dataBlock);               // Размер буфера
    status = rfid.MIFARE_Read(6, dataBlock, &size); // Читаем 6 блок в буфер
    if (status != MFRC522::STATUS_OK) {             // Если не окэй
      Serial.println("Read error");                 // Выводим ошибку
      return;
    }
    Serial.print("Data:");                          // Выводим 16 байт в формате HEX
    for (uint8_t i = 0; i < 16; i++) {
      Serial.print("0x");
      Serial.print(dataBlock[i], HEX);
      Serial.print(", ");
    }
    Serial.println("");
    rfid.PICC_HaltA();                              // Завершаем работу с меткой
    rfid.PCD_StopCrypto1();
  }
}
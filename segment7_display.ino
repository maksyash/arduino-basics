// пины катодов
const uint8_t digs[] = {2, 3, 4, 5};  // D0, D1, D2, D3
// пины сегментов
const uint8_t segs[] = {6, 7, 8, 9, 10, 11, 12, 13};  // A, B, C, D, E, F, G, DP
// коды цифр
const uint8_t nums[] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111, // 9
  0b10000000, // .
};

uint8_t buf[4];
uint8_t idx;

void setup() {
  for (uint8_t p : digs) pinMode(p, OUTPUT);
  for (uint8_t p : segs) pinMode(p, OUTPUT);
  buf[0] = nums[10];
  buf[1] = nums[10];
  buf[2] = nums[4];
  buf[3] = nums[2];
}

void loop() {
  // погасить текущий индикатор
  digitalWrite(digs[idx], HIGH);
  // сместить индекс индикатора
  if (++idx >= 4) idx = 0;
  // текущее значение из буфера
  uint8_t data = buf[idx];
  // выводим на сегменты, сдвигая вправо
  for (uint8_t p : segs) {
    digitalWrite(p, data & 1);
    data >>= 1;
  }
  // включить текущий индикатор
  digitalWrite(digs[idx], LOW);
  delay(2);
}
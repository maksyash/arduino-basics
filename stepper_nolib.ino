// средние два пина меняем местами!
#define DRV_PIN_1 2
#define DRV_PIN_2 3
#define DRV_PIN_3 4
#define DRV_PIN_4 5
int step_number;

void write4(bool p0, bool p1, bool p2, bool p3) {
    digitalWrite(DRV_PIN_1, p0);
    digitalWrite(DRV_PIN_2, p1);
    digitalWrite(DRV_PIN_3, p2);
    digitalWrite(DRV_PIN_4, p3);
}

// сделать шаг в направлении (0 или 1)
void step(bool dir) {
    dir ? ++step_number : --step_number;
    //full-step режим
    switch (step_number & 3) { //больше трёх - сбрасывается до нуля
        case 0: write4(1, 1, 0, 0); break;
        case 1: write4(0, 1, 1, 0); break;
        case 2: write4(0, 0, 1, 1); break;
        case 3: write4(1, 0, 0, 1); break;
    }
    //half-step режим для большей точности (поворачивается в 2 раза меньше, звук от мотора более тихий)
    /*switch (step_number & 7) { //больше семи - сбрасывается до нуля
        case 0: write4(1, 0, 0, 0); break;
        case 1: write4(1, 1, 0, 0); break;
        case 2: write4(0, 1, 0, 0); break;
        case 3: write4(0, 1, 1, 0); break;
        case 4: write4(0, 0, 1, 0); break;
        case 5: write4(0, 0, 1, 1); break;
        case 6: write4(0, 0, 0, 1); break;
        case 7: write4(1, 0, 0, 1); break;
    }*/
}

void setup() {
    pinMode(DRV_PIN_1, OUTPUT);
    pinMode(DRV_PIN_2, OUTPUT);
    pinMode(DRV_PIN_3, OUTPUT);
    pinMode(DRV_PIN_4, OUTPUT);
}

void loop() {
    // 500 шагов в одну сторону
    int steps = 500;
    while (steps--) {
        step(0);
        delay(2); //это минимум для этого моторчика
    }

    // 1000 шагов в обратную
    steps = 1000;
    while (steps--) {
        step(1);
        delay(2);
    }
}
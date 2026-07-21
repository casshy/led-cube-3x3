#include <Arduino.h>
#include <Ticker.h>

void setSingle(int layer, int num, int value);

const int PIN_SER = 21;
const int PIN_LATCH = 7;
const int PIN_CLK = 6;
const int PIN_LAYER1 = 3;
const int PIN_LAYER2 = 4;
const int PIN_LAYER3 = 5;
const int PIN_BUTTON = 20;
const int PIN_LED = 8;
const int PIN_LED0 = 9;

Ticker ledTicker; // タイマーオブジェクト
volatile int currentLayer = 0; // 現在点灯しているレイヤー管理用

int delayms = 1;
int state[3][9] = { 
  {0, 1, 0, 1, 0, 1, 0, 1, 0},
  {1, 0, 1, 0, 1, 0, 1, 0, 1},
  {0, 1, 0, 1, 0, 1, 0, 1, 0},
};

int layers[] = { PIN_LAYER1, PIN_LAYER2, PIN_LAYER3 };
void setSingle(int layer, int num, int value) {
  if (num == 0) {
    digitalWrite(PIN_LED0, !value);
    byte b = 0x00;
    digitalWrite(PIN_LATCH, LOW);
    shiftOut(PIN_SER, PIN_CLK, LSBFIRST, b);
    digitalWrite(PIN_LATCH, HIGH);
  }
  else {
    digitalWrite(PIN_LED0, HIGH);
    byte b = value << (num - 1);
    digitalWrite(PIN_LATCH, LOW);
    shiftOut(PIN_SER, PIN_CLK, LSBFIRST, b);
    digitalWrite(PIN_LATCH, HIGH);
  }

  for (int i = 0; i < 3; i++) {
    if (i == layer) digitalWrite(layers[i], HIGH);
    else digitalWrite(layers[i], LOW);
  }
}

void setLayer(int layer, int state[]) {
  int b = 0x00;
  for (int i = 1; i < 9; i++) {
    b |= (state[i]) << (i - 1);
  }

  for (int i = 0; i < 3; i++) {
    digitalWrite(layers[i], LOW);
  }
  delayMicroseconds(5);

  digitalWrite(PIN_LATCH, LOW);
  shiftOut(PIN_SER, PIN_CLK, LSBFIRST, b);
  digitalWrite(PIN_LATCH, HIGH);
  digitalWrite(PIN_LED0, !state[0]);

  for (int i = 0; i < 3; i++) {
    if (i == layer) digitalWrite(layers[i], HIGH);
    else digitalWrite(layers[i], LOW);
  }
}

// タイマーによって2msごとに呼び出される関数
void IRAM_ATTR onTimerRefresh() {
  setLayer(currentLayer, state[currentLayer]);
  
  currentLayer++;
  if (currentLayer >= 3) {
    currentLayer = 0;
  }
}

void setup() {
  // Serial.begin(115200);

  pinMode(PIN_BUTTON, INPUT);
  pinMode(PIN_SER, OUTPUT);
  pinMode(PIN_LATCH, OUTPUT);
  pinMode(PIN_CLK, OUTPUT);
  pinMode(PIN_LAYER1, OUTPUT);
  pinMode(PIN_LAYER2, OUTPUT);
  pinMode(PIN_LAYER3, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_LED0, OUTPUT);

  ledTicker.attach(0.002, onTimerRefresh);
}

void loop() {
}
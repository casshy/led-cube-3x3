#include <Arduino.h>

const int PIN_SER = 21;
const int PIN_LATCH = 7;
const int PIN_CLK = 6;
const int PIN_LAYER1 = 3;
const int PIN_LAYER2 = 4;
const int PIN_LAYER3 = 5;
const int PIN_BUTTON = 20;
const int PIN_LED = 8;

void setup() {
  Serial.begin(115200);

  pinMode(PIN_SER, OUTPUT);
  pinMode(PIN_LATCH, OUTPUT);
  pinMode(PIN_CLK, OUTPUT);
  pinMode(PIN_LAYER1, OUTPUT);
  pinMode(PIN_LAYER2, OUTPUT);
  pinMode(PIN_LAYER3, OUTPUT);
  pinMode(PIN_BUTTON, INPUT);
  pinMode(PIN_LED, OUTPUT);

  byte b = B11111111;

  digitalWrite(PIN_LATCH, LOW);
  shiftOut(PIN_SER, PIN_CLK, LSBFIRST, b);
  digitalWrite(PIN_LATCH, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.printf("Button State: %d\n", digitalRead(PIN_BUTTON));
  digitalWrite(PIN_LED, digitalRead(PIN_BUTTON));

  digitalWrite(PIN_LAYER1, LOW);
  digitalWrite(PIN_LAYER2, LOW);
  digitalWrite(PIN_LAYER3, LOW);
  delay(200);
  digitalWrite(PIN_LAYER1, HIGH);
  digitalWrite(PIN_LAYER2, HIGH);
  digitalWrite(PIN_LAYER3, HIGH);
  delay(200);
}
#include <Arduino.h>
#include <Servo.h>

#define POTE A0
#define SERVO 9

Servo servo;

void setup() {
  pinMode(POTE, INPUT);
  pinMode(SERVO, OUTPUT);
  servo.attach(SERVO);
}

void loop() {
  int value = analogRead(POTE);            // 0 ... 1023
  int angle = map(value, 0, 1023, 0, 180); // 0 ... 180
  servo.write(angle);
  delay(10);
}
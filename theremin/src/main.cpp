#include <Arduino.h>

#define RED 7
#define BLUE 4
#define GREEN 2

#define BUZZER 8
#define PHOTORESISTOR A0

void green();
void blue();
void red();
void off();

void setup() {
  pinMode(RED, OUTPUT);
  pinMode(BLUE, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(PHOTORESISTOR, INPUT);
  pinMode(BUZZER, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int res = analogRead(A0);
  if (res > 350) {
    tone(BUZZER, res);
  } else {
    noTone(BUZZER);
  }
  if (res >= 650)
    green();
  else if (res < 650 && res >= 500)
    blue();
  else if (res < 500 && res > 350)
    red();
  else
    off();
  Serial.println(res);
}

void red() {
  digitalWrite(BLUE, LOW);
  digitalWrite(RED, HIGH);
  digitalWrite(GREEN, LOW);
}

void blue() {
  digitalWrite(BLUE, HIGH);
  digitalWrite(RED, HIGH);
  digitalWrite(GREEN, LOW);
}

void green() {
  digitalWrite(BLUE, HIGH);
  digitalWrite(RED, HIGH);
  digitalWrite(GREEN, HIGH);
}

void off() {
  digitalWrite(BLUE, LOW);
  digitalWrite(RED, LOW);
  digitalWrite(GREEN, LOW);
}
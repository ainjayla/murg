#include <Arduino.h>

#define FLAMESENSOR A0

void setup() {
  pinMode(FLAMESENSOR, INPUT);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int value = analogRead(FLAMESENSOR);
  int range = map(value, 0, 1023, 0, 3);
  switch(range) {
    case 0:
      Serial.println("Fire");
      digitalWrite(LED_BUILTIN, HIGH);
      break;
    case 1:
      Serial.println("Flame is nearby");
      break;
    case 2:
      Serial.println("No flame detected");
      digitalWrite(LED_BUILTIN, LOW);
      break;
    default:
      break;
  }
  delay(500);
}
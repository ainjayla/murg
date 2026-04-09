#include <Arduino.h>

#define BUTTON 4

bool isOn = false;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUTTON, INPUT);
  digitalWrite(LED_BUILTIN, LOW);
}

void loop() {
  int but = digitalRead(BUTTON);
  if (but == 1) {
    if (isOn) {
      digitalWrite(LED_BUILTIN, LOW);
      isOn = false;
    } else {
      digitalWrite(LED_BUILTIN, HIGH);
      isOn = true;
    }
    delay(500);
  }
}

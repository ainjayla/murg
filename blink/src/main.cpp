#include <Arduino.h>

#define LED 13

void setup() {
  Serial.begin(9600);
  pinMode(LED, OUTPUT);
}

void loop() {
  while(Serial.available()) {
    String command = Serial.readString();
    command.trim();
    Serial.println(command);
    if (command == "on") {
      digitalWrite(LED, HIGH);
    } else if (command == "off") {
      digitalWrite(LED, LOW);
    }
  }
}

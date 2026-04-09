#include <Arduino.h>
#include <Stepper.h>

#define OUT1 7
#define OUT2 6
#define OUT3 5
#define OUT4 4

#define STEPS_PER_ROUND 2048

Stepper stepper(STEPS_PER_ROUND, OUT1, OUT2, OUT3, OUT4);

void setup() {
  stepper.setSpeed(15);
}

void loop() {
  stepper.step(STEPS_PER_ROUND);
  delay(1000);
  stepper.step(-STEPS_PER_ROUND);
  delay(1000);
}

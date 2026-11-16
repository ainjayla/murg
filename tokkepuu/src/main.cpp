#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>
#include <IRremote.h>
#include <Servo.h>
#include <Wire.h>

#define RED 6
#define YELLOW 5
#define GREEN 3

#define TRIGGER 10
#define ECHO 11

#define SERVO 9

#define IR 7

#define UP 70
#define DOWN 150

#define ARROW_UP 0xE718FF00
#define ARROW_DOWN 0xAD52FF00

float average = 0;
bool isUp = false;

Servo servo;
Adafruit_SSD1306 display(128, 32, &Wire, -1);

float distance();
void red();
void yellow();
void green();
void up();
void down();
void show(int seconds = -1);

void setup() {
  Serial.begin(9600);
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(TRIGGER, OUTPUT);
  pinMode(ECHO, INPUT_PULLUP);
  servo.attach(SERVO);
  servo.write(DOWN);
  IrReceiver.begin(IR, ENABLE_LED_FEEDBACK);
  Wire.begin();
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Failed to start OLED");
  } else {
    Serial.println("OLED is ready to go");
    display.setTextColor(SSD1306_WHITE);
    display.clearDisplay();
  }
  red();
  show();
}

void loop() {
  int count = 0;
  for (int i = 0; i < 5; i++) {
    float tmp = distance();
    if (tmp != 0 && tmp < 300) {
      average += tmp;
      count++;
    }
    delay(10);
  }
  if (count > 0 && average > 0) {
    average /= count;
    if (average < 20) {
      if (!isUp) {
        Serial.println("UP");
        up();
      }
      green();
    } else {
      if (isUp) {
        Serial.println("DOWN");
        down();
      }
      red();
    }
  }
  if (IrReceiver.decode()) {
    uint32_t code = IrReceiver.decodedIRData.decodedRawData;
    if (code == ARROW_UP) {
      if (!isUp) {
        Serial.println("UP");
        up();
      }
      green();
    }
    if (code == ARROW_DOWN) {
      if (isUp) {
        Serial.println("DOWN");
        down();
      }
      red();
    }
    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);
    IrReceiver.printIRResultShort(&Serial);
    IrReceiver.printIRSendUsage(&Serial);
    IrReceiver.resume();
  }
  average = 0;
}

float distance() {
  digitalWrite(TRIGGER, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER, LOW);
  long duration = pulseIn(ECHO, HIGH, 250000);
  return duration * 0.0343 / 2;
}

void red() {
  digitalWrite(RED, HIGH);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);
}

void yellow() {
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, HIGH);
  digitalWrite(GREEN, LOW);
}

void green() {
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, HIGH);
}

void up() {
  yellow();
  for (int i = DOWN; i >= UP; i--) {
    servo.write(i);
    delay(15);
  }
  isUp = true;
  show();
}

void down() {
  unsigned long start = millis();
  int last = -1;
  while (millis() - start < 10000) {
    int seconds = (10000 - (millis() - start) + 999) / 1000;
    if (seconds != last) {
      show(seconds);
      last = seconds;
    }
    if (IrReceiver.decode()) {
      if (IrReceiver.decodedIRData.decodedRawData == 0xAD52FF00) {
        Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);
        IrReceiver.printIRResultShort(&Serial);
        IrReceiver.printIRSendUsage(&Serial);
        break;
      }
      IrReceiver.resume();
    }
  }
  yellow();
  for (int i = UP; i < DOWN; i++) {
    servo.write(i);
    delay(15);
  }
  isUp = false;
  show();
}

void show(int seconds) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  if (isUp) {
    if (seconds >= 0) {
      display.setTextSize(2);
      display.setCursor(8, 8);
      display.print(F("UP"));
      display.setCursor(67, 8);
      display.print(seconds);
      display.print(F("s"));
    } else {
      display.setTextSize(3);
      display.setCursor(46, 5);
      display.print(F("UP"));
    }
  } else {
    display.setTextSize(3);
    display.setCursor(20, 5);
    display.print(F("DOWN"));
  }
  display.display();
}

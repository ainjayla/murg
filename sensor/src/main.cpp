#include <Arduino.h>
#include <Adafruit_BMP085.h>
#include <Adafruit_MPU6050.h>

#define PRESSURE_SEA_LEVEL 1013.7

Adafruit_BMP085 bmp;
Adafruit_MPU6050 mpu;

float pitchf = 0;
float rollf = 0;

void setup() {
  Serial.begin(9600);
  while (!Serial) {
    delay(10);
  }
  if (!mpu.begin()) {
    Serial.println("Failed to find MPU6050");
    while (true) {
      delay(10);
    }
  }
  Serial.println("MPU6050 is ready to go");
  if (!bmp.begin()) {
    Serial.println("Failed to find BMP180");
    while (true) {
      delay(10);
    }
  }
  Serial.println("BMP180 is ready to go");
  delay(100);
}

void loop() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  float x = a.acceleration.x;
  float y = a.acceleration.y;
  float z = a.acceleration.z;

  float pitch = atan(x / sqrt(pow(y, 2) + pow(z, 2))) * 180 / PI;
  float roll = atan(y / sqrt(pow(x, 2) + pow(z, 2))) * 180 / PI;
  pitchf = 0.94 * pitchf + 0.06 * pitch;
  rollf = 0.94 * rollf + 0.06 * roll;
  Serial.print(pitchf);
  Serial.print(", ");
  Serial.println(rollf);

  float temperature = bmp.readTemperature();
  float pressure = bmp.readPressure() / 100;
  float altitude = bmp.readAltitude(PRESSURE_SEA_LEVEL * 100);
  /*
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");
  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" hPa");
  Serial.print("Altitude: ");
  Serial.print(altitude);
  Serial.println(" m");
  delay(2000);
  */
}

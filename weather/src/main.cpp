#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SEALEVELPRESSURE_HPA (1020.9)

Adafruit_BME280 bme;
Adafruit_SSD1306 display = Adafruit_SSD1306(128, 32, &Wire);

void setup() {
  Serial.begin(9600);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.display();
  delay(100);
  display.clearDisplay();
  display.display();
  display.setTextSize(1.2);
  display.setTextColor(WHITE);
  bool status;
  status = bme.begin(0x76);
  if (!status) {
    Serial.println("Could not detect a BME280 sensor, fix wiring connections");
    while (1)
      ;
  }
}

void loop() {
  display.setCursor(0, 0);
  display.clearDisplay();
  Serial.print("Temperature = ");
  Serial.print(bme.readTemperature());
  Serial.println(" °C");
  display.print("Temperature: ");
  display.print(bme.readTemperature());
  display.println(" C");
  Serial.print("Pressure = ");
  Serial.print(bme.readPressure() / 100.0F);
  Serial.println(" hPa");
  display.print("Pressure: ");
  display.print(bme.readPressure() / 100.0F);
  display.println(" hPa");
  Serial.print("Humidity = ");
  Serial.print(bme.readHumidity());
  Serial.println(" %");
  display.print("Humidity: ");
  display.print(bme.readHumidity());
  display.println(" %");
  Serial.print("Approx. Altitude = ");
  Serial.print(bme.readAltitude(SEALEVELPRESSURE_HPA));
  Serial.println(" m");
  display.print("Altitude: ");
  display.print(bme.readAltitude(SEALEVELPRESSURE_HPA));
  display.println(" m");
  Serial.println();
  display.display();
  delay(1000);
}
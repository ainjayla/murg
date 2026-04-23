#include <Arduino.h>
#include <Adafruit_BMP085.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_SSD1306.h>
#include <qmc5883p.h>
#include <Wire.h>
#include <util.h>

#define PRESSURE_SEA_LEVEL 1013.7

Adafruit_BMP085 bmp;
Adafruit_MPU6050 mpu;
QMC5883P compass;
Adafruit_SSD1306 display(128, 32, &Wire, -1);

float pitchf = 0;
float rollf = 0;

void setup() {
  Serial.begin(9600);
  while (!Serial) {
    delay(10);
  }

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();

  if (!mpu.begin()) {
    debugln("Failed to find MPU6050");
    while (true) {
      delay(10);
    }
  }
  debugln("MPU6050 is ready to go");
  mpu.setHighPassFilter(MPU6050_HIGHPASS_0_63_HZ);
  mpu.setMotionDetectionThreshold(1);
  mpu.setMotionDetectionDuration(20);
  mpu.setInterruptPinLatch(true);
  mpu.setInterruptPinPolarity(true);
  mpu.setMotionInterrupt(true);
  Wire.beginTransmission(0x68); // bypass mode for QMC5883P
  Wire.write(0x37);
  Wire.write(0x02);
  Wire.endTransmission();
  Wire.beginTransmission(0x68);
  Wire.write(0x6A);
  Wire.write(0x00);
  Wire.endTransmission();
  Wire.beginTransmission(0x68); // disable sleep mode
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission();

  if (!compass.begin()) {
    debugln("Failed to find QMC5883P");
    while (true) {
      delay(10);
    }
  }
  debugln("QMC5883P is ready to go");
  
  if (!bmp.begin()) {
    debugln("Failed to find BMP180");
    while (true) {
      delay(10);
    }
  }
  debugln("BMP180 is ready to go");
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

  float xyz[3];
  float heading = 0;
  if (compass.readXYZ(xyz)) {
    heading = compass.getHeadingDeg();
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setCursor(0, 0);
  display.print("R: ");
  display.print(int(rollf));
  display.setCursor(40, 0);
  display.print("P: ");
  display.print(int(pitchf));
  display.setCursor(80, 0);
  display.print("H: ");
  display.print(int(heading));
  display.display();

  #ifndef DEBUG
    Serial.print(rollf);
    Serial.print("/");
    Serial.print(pitchf);
    Serial.print("/");
    Serial.print("/");
    Serial.println(heading);
  #endif

  float temperature = bmp.readTemperature();
  float pressure = bmp.readPressure() / 100;
  float altitude = bmp.readAltitude(PRESSURE_SEA_LEVEL * 100);
  debug("Temperature: ");
  debug(temperature);
  debugln(" C");
  debug("Pressure: ");
  debug(pressure);
  debugln(" hPa");
  debug("Altitude: ");
  debug(altitude);
  debugln(" m");
  #ifdef DEBUG
    delay(2000);
  #endif
}

#include <Adafruit_BMP085.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>
#include <Wire.h>
#include <qmc5883p.h>

#define PRESSURE_SEA_LEVEL 1013.7

SoftwareSerial serial(4, 3);
Adafruit_BMP085 bmp;
Adafruit_MPU6050 mpu;
QMC5883P compass;
TinyGPSPlus gps;
Adafruit_SSD1306 display(128, 32, &Wire, -1);

const float SCALE_AVG = 0.285f;
const float SCALE_X = 0.286f;
const float SCALE_Y = 0.285f;

const float MAG_DECLINATION_DEG = 11.0f;

// #define DEBUG

float pitchf = 0;
float rollf = 0;

void setup() {
  Serial.begin(115200);
  delay(100);
  serial.begin(9600);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.display();

  if (!mpu.begin()) {
#ifdef DEBUG
    Serial.println(F("Failed to find MPU6050"));
#endif
    while (true) {
      delay(10);
    }
  }
#ifdef DEBUG
  Serial.println(F("MPU6050 is ready to go"));
#endif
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
#ifdef DEBUG
    Serial.println(F("Failed to find QMC5883P"));
#endif
    while (true) {
      delay(10);
    }
  }
#ifdef DEBUG
  Serial.println(F("QMC5883P is ready to go"));
#endif
  compass.setHardIronOffsets(-1.220f, 0.064f);

  if (!bmp.begin()) {
#ifdef DEBUG
    Serial.println(F("Failed to find BMP180"));
#endif
    while (true) {
      delay(10);
    }
  }
#ifdef DEBUG
  Serial.println(F("BMP180 is ready to go"));
#endif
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
    heading = compass.getHeadingDeg(MAG_DECLINATION_DEG);
  }

  while (serial.available() > 0) {
    gps.encode(serial.read());
  }

  float temperature = bmp.readTemperature();
  float pressure = bmp.readPressure() / 100;
  float altitude = bmp.readAltitude(PRESSURE_SEA_LEVEL * 100);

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
  display.setCursor(0, 16);
  if (gps.location.isValid()) {
    display.print("Lat: ");
    display.print(gps.location.lat(), 6);
    display.setCursor(0, 24);
    display.print("Lng: ");
    display.print(gps.location.lng(), 6);
  } else {
    display.print("No GPS fix");
  }
  display.display();

  // #ifndef DEBUG
  Serial.print(rollf);
  Serial.print("/");
  Serial.print(pitchf);
  Serial.print("/");
  Serial.print("/");
  Serial.print(heading);
  Serial.print("/");
  Serial.print(gps.location.lat(), 6);
  Serial.print("/");
  Serial.print(gps.location.lng(), 6);
  Serial.print("/");
  Serial.print(temperature);
  Serial.print("/");
  Serial.print(pressure);
  Serial.print("/");
  Serial.println(altitude);
  // #endif

#ifdef DEBUG
  /*
    Serial.print(F("Temperature: "));
    Serial.print(temperature);
    Serial.println(F(" C"));
    Serial.print(F("Pressure: "));
    Serial.print(pressure);
    Serial.println(F(" hPa"));
    Serial.print(F("Altitude: "));
    Serial.print(altitude);
    Serial.println(F(" m"));*/
  // delay(500);
#endif
}

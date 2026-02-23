/*
  Smart Health Monitoring System - Arduino Side
  Sensors: DHT11, Pulse Sensor, MPU6050, Flex Sensors, DS3231 RTC, LCD
  Data Flow: Sensors -> Arduino -> Serial -> ESP8266
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <RTClib.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// PIN Definitions
#define DHTPIN 2
#define DHTTYPE DHT11
#define PULSE_PIN A0
#define FLEX_PIN_1 A1
#define FLEX_PIN_2 A2

// Component Initialization
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;
Adafruit_MPU6050 mpu;

// Global Variables
unsigned long lastSend = 0;
const int sendInterval = 5000; // Send to ESP every 5 seconds

void setup() {
  Serial.begin(115200); // Higher baud for ESP communication
  Wire.begin();
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Health");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  // Initialize Sensors
  dht.begin();
  if (!rtc.begin()) {
    lcd.clear();
    lcd.print("RTC Fail");
  }
  if (!mpu.begin()) {
    lcd.clear();
    lcd.print("MPU6050 Fail");
  }
  
  delay(2000);
  lcd.clear();
}

void loop() {
  // Read Temperature & Humidity
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // Read Pulse
  int pulseVal = analogRead(PULSE_PIN);
  int bpm = map(pulseVal, 0, 1023, 60, 160); // Simplified mapping for simulation; use PulseSensor library for real logic

  // Read MPU6050
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);
  float accelX = a.acceleration.x;
  float accelY = a.acceleration.y;
  float accelZ = a.acceleration.z;

  // Read Flex Sensors
  int flex1 = analogRead(FLEX_PIN_1);
  int flex2 = analogRead(FLEX_PIN_2);

  // Read RTC
  DateTime now = rtc.now();

  // Update LCD
  lcd.setCursor(0, 0);
  lcd.print("BPM:");
  lcd.print(bpm);
  lcd.print(" T:");
  lcd.print((int)t);
  lcd.print("C ");
  
  lcd.setCursor(0, 1);
  lcd.print("F1:");
  lcd.print(map(flex1, 0, 1023, 0, 100));
  lcd.print(" AccZ:");
  lcd.print((int)accelZ);

  // Send Data to ESP8266 via Serial in CSV format
  if (millis() - lastSend > sendInterval) {
    // Format: HEART_RATE,TEMP,HUMID,ACCEL_Z,FLEX1,FLEX2
    Serial.print(bpm); Serial.print(",");
    Serial.print(t); Serial.print(",");
    Serial.print(h); Serial.print(",");
    Serial.print(accelZ); Serial.print(",");
    Serial.print(flex1); Serial.print(",");
    Serial.println(flex2);
    
    lastSend = millis();
  }

  delay(100);
}

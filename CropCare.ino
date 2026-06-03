#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// CropCare - Smart Irrigation Monitoring System

// Reads soil moisture levels and provides crop-specific
// irrigation recommendations using predefined thresholds.
// ── Hardware Configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);   // LCD address, columns, rows
const int SENSOR_PIN = A0;            // Soil moisture sensor analog pin

// ── Crop Selection 
// Change this value to switch crops:
// 1 = Rice | 2 = Wheat | 3 = Tomato
#define RICE   1
#define WHEAT  2
#define TOMATO 3

int crop = RICE;

// ── Moisture Thresholds 
// Higher threshold = crop tolerates drier soil
const int RICE_THRESHOLD   = 400;
const int WHEAT_THRESHOLD  = 550;
const int TOMATO_THRESHOLD = 500;

// ── Setup
void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  // Startup screen
  lcd.setCursor(0, 0);
  lcd.print("   CropCare   ");

  lcd.setCursor(0, 1);
  lcd.print(" Initializing");

  delay(2000);
  lcd.clear();
}

// ── Main Loop 
void loop() {

  int moisture = readMoisture();
  int threshold = getThreshold(crop);

  displayData(crop, moisture, threshold);
  logToSerial(crop, moisture, threshold);

  delay(1000);
}

// ── Function: Read Moisture 
// Returns raw analog value (0–1023)
// Higher value indicates drier soil.
int readMoisture() {
  return analogRead(SENSOR_PIN);
}

// ── Function: Get Crop Name 
String getCropName(int selectedCrop) {

  if (selectedCrop == RICE)
    return "Rice";

  if (selectedCrop == WHEAT)
    return "Wheat";

  return "Tomato";
}

// ── Function: Get Threshold 
// Returns the moisture threshold for the selected crop.
int getThreshold(int selectedCrop) {

  if (selectedCrop == RICE)
    return RICE_THRESHOLD;

  if (selectedCrop == WHEAT)
    return WHEAT_THRESHOLD;

  return TOMATO_THRESHOLD;
}

// ── Function: Display Data on LCD 
void displayData(int selectedCrop, int moistureVal, int thresh) {

  lcd.clear();

  // Row 1: Crop name and sensor value
  lcd.setCursor(0, 0);
  lcd.print(getCropName(selectedCrop));
  lcd.print(" ");
  lcd.print(moistureVal);

  // Row 2: Irrigation status
  lcd.setCursor(0, 1);

  if (moistureVal > thresh) {
    lcd.print("Status: DRY");
  } else {
    lcd.print("Status: WET");
  }
}

// ── Function: Serial Log 
// Prints readings to Serial Monitor for debugging.
void logToSerial(int selectedCrop, int moistureVal, int thresh) {

  Serial.print("Crop: ");
  Serial.print(getCropName(selectedCrop));

  Serial.print(" | Moisture: ");
  Serial.print(moistureVal);

  Serial.print(" | Threshold: ");
  Serial.print(thresh);

  Serial.print(" | Status: ");

  if (moistureVal > thresh) {
    Serial.println("DRY - Needs Water");
  } else {
    Serial.println("WET - OK");
  }
}
```


#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// NANOBEAM - Multiwavelength Particle Detection System
// Controller: ESP32

// LCD Configuration
#define LCD_ADDRESS 0x27
#define LCD_COLUMNS 20
#define LCD_ROWS 4

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLUMNS, LCD_ROWS);

// Hardware Pin Configuration
#define LASER_PIN 25

#define PD_30_PIN  33
#define PD_90_PIN  34
#define PD_180_PIN 35

// Sampling Configuration
const int SAMPLE_COUNT = 20;
const int SAMPLE_DELAY = 2;

int reading30 = 0;
int reading90 = 0;
int reading180 = 0;

// Function to average photodiode readings
int readPhotodiode(int pin) {
  long total = 0;

  for (int i = 0; i < SAMPLE_COUNT; i++) {
    total += analogRead(pin);
    delay(SAMPLE_DELAY);
  }

  return total / SAMPLE_COUNT;
}

// Function to display a complete LCD row
void displayLine(int row, String message) {
  lcd.setCursor(0, row);
  lcd.print("                    ");
  lcd.setCursor(0, row);
  lcd.print(message.substring(0, LCD_COLUMNS));
}

void setup() {

  // Initialize Serial Communication
  Serial.begin(115200);

  // Initialize I2C
  Wire.begin(21, 22);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  // Configure laser
  pinMode(LASER_PIN, OUTPUT);
  digitalWrite(LASER_PIN, HIGH);

  // Configure ADC
  analogReadResolution(12);

  analogSetPinAttenuation(PD_30_PIN, ADC_11db);
  analogSetPinAttenuation(PD_90_PIN, ADC_11db);
  analogSetPinAttenuation(PD_180_PIN, ADC_11db);

  // Startup Display
  lcd.clear();
  displayLine(0, "NANOBEAM SYSTEM");
  displayLine(1, "Particle Detection");
  displayLine(2, "Initializing...");
  displayLine(3, "ESP32 Controller");

  Serial.println("NANOBEAM INITIALIZED");
  Serial.println("30deg,90deg,180deg");

  delay(2000);
  lcd.clear();
}

void loop() {

  // Read all three photodiodes
  reading30 = readPhotodiode(PD_30_PIN);
  reading90 = readPhotodiode(PD_90_PIN);
  reading180 = readPhotodiode(PD_180_PIN);

  // Display readings on LCD
  displayLine(0, "NANOBEAM - LIVE DATA");

  displayLine(1, "30 Deg : " + String(reading30));

  displayLine(2, "90 Deg : " + String(reading90));

  displayLine(3, "180 Deg: " + String(reading180));

  // Send readings to Serial Monitor
  Serial.print(reading30);
  Serial.print(",");
  Serial.print(reading90);
  Serial.print(",");
  Serial.println(reading180);

  delay(500);
}

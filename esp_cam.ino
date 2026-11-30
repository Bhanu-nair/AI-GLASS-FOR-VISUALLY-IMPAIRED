#include <Wire.h>
#include "Adafruit_VL53L0X.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// I2C pins
#define SDA_PIN 14
#define SCL_PIN 15

// OLED display configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET     -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// VL53L0X sensor
Adafruit_VL53L0X lox = Adafruit_VL53L0X();

void setup() {
  Serial.begin(115200);

  // Initialize I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Default I2C address for SSD1306 is 0x3C
    Serial.println(F("SSD1306 allocation failed"));
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.println("VL53L0X & OLED Test");
  display.setCursor(0, 25);
  display.println("Initializing sensor...");
  display.display();

  // Initialize VL53L0X
  if (!lox.begin()) {
    Serial.println(F("Failed to boot VL53L0X"));
    display.clearDisplay();
    display.setCursor(0, 10);
    display.println("VL53L0X Failed!");
    display.display();
    while (true);
  }

  display.clearDisplay();
  display.setCursor(0, 10);
  display.println("Sensor Ready!");
  display.setCursor(0, 25);
  display.println("Starting Ranging...");
  display.display();

  delay(2000);  // Wait before starting readings

  // Start continuous ranging
  lox.startRangeContinuous();
}

void loop() {
  if (lox.isRangeComplete()) {
    uint16_t distance = lox.readRange();

    Serial.print("Distance in mm: ");
    Serial.println(distance);

    // Display on OLED
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(0, 10);
    display.print("Dist:");
    display.setCursor(0, 35);
    display.print(distance);
    display.print(" mm");
    display.display();
  }

  delay(100);  // Small delay to reduce flicker
}

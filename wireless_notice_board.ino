#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize LCD with I2C address 0x27 (16x2)
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  // Start serial communication (HC-05 default baud rate)
  Serial.begin(9600);

  // Initialize LCD
  lcd.begin();
  lcd.backlight();
  lcd.clear();

  // Display startup message
  lcd.setCursor(0, 0);
  lcd.print("Wireless Notice");
  lcd.setCursor(0, 1);
  lcd.print("Board Ready");

  delay(5000); // Display message for 5 seconds
  lcd.clear();
}

void loop() {
  // Check if data is received via Bluetooth
  if (Serial.available() > 0) {
    lcd.clear();

    // Read message from Bluetooth
    String message = Serial.readString();

    // Display message (split into two lines if required)
    if (message.length() > 16) {
      lcd.setCursor(0, 0);
      lcd.print(message.substring(0, 16));
      lcd.setCursor(0, 1);
      lcd.print(message.substring(16));
    } else {
      lcd.setCursor(0, 0);
      lcd.print(message);
    }
  }
}

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
#define VT_SENSOR A0
#define J1_SENSOR A1
#define J2_SENSOR A2
#define J3_SENSOR A3
#define RELAY_PIN 8
float scaleFactor = 20.0 / 1023.0;
float vtThreshold = 3.0;
void setup() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);  // Keep OFF initially (active LOW relay)

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Cable Fault Test");
  delay(2000);
  lcd.clear();
}
void loop() {
  float vt = analogRead(VT_SENSOR) * scaleFactor;
  float j1 = analogRead(J1_SENSOR) * scaleFactor;
  float j2 = analogRead(J2_SENSOR) * scaleFactor;
  float j3 = analogRead(J3_SENSOR) * scaleFactor;
  if (vt < vtThreshold) {
    digitalWrite(RELAY_PIN, HIGH);  // fault — cut supply
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Fault Detected");

    if (j1 < vtThreshold) lcd.setCursor(0, 1), lcd.print("Fault: Junction 1");
    else if (j2 < vtThreshold) lcd.setCursor(0, 1), lcd.print("Fault: Junction 2");
    else if (j3 < vtThreshold) lcd.setCursor(0, 1), lcd.print("Fault: Junction 3");
    else lcd.setCursor(0, 1), lcd.print("Unknown Fault");
  } 
  else {
    digitalWrite(RELAY_PIN, LOW);  // no fault — relay ON
    lcd.setCursor(0, 0);
    lcd.print("Line Healthy     ");
    lcd.setCursor(0, 1);
    lcd.print("Supply Active    ");
  }
  delay(500);
}

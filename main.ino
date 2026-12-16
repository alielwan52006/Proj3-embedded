#include <avr/io.h>
#include <util/delay.h>
#include "adc.h"
#include "hbridge.h"
#include "i2c.h"
#include "keypad.h"
#include "lcd.h"
#include "motor.h"
#include "pwm.h"
#include "rtc.h"

// ======================================
// TEMPERATURE CONTROL
// ======================================

float actualTemp = 0.0;

int referenceTemp = 0;

bool setpointConfirmed = false;

String enteredTemp = "";

// ======================================
// KEYPAD INPUT
// ======================================

void readKeypad() {
  char key = keypad_getKey();

  if (!key) {
    return;
  }

  // Enter temperature digits.
  if (key >= '0' && key <= '9') {
    if (enteredTemp.length() < 2) {
      enteredTemp += key;
    }
  }
  // Clear entered digits.
  else if (key == '*') {
    enteredTemp = "";
  }
  // Confirm reference temperature.
  else if (key == '#') {
    if (enteredTemp.length() > 0) {
      int newTemp = enteredTemp.toInt();

      if (newTemp >= 1 && newTemp <= 60) {
        referenceTemp = newTemp;
        setpointConfirmed = true;
      }

      enteredTemp = "";
    }
  }
}

// ======================================
// LCD DISPLAY
// ======================================

void updateLCD() {
  // First line: actual and reference temperatures.
  lcd_setCursor(0, 0);

  lcd_print("T:");
  lcd_print_temp(actualTemp, 1);
  lcd_write_degree();
  lcd_print("C ");

  lcd_print("SET:");

  if (setpointConfirmed) {
    lcd_print_int(referenceTemp);
  }
  else {
    lcd_print("--");
  }

  lcd_print("   ");

  // Second line: keypad entry or motor state.
  lcd_setCursor(0, 1);

  if (enteredTemp.length() > 0) {
    lcd_print("Enter:");
    lcd_print(enteredTemp.c_str());
    lcd_print(" C       ");
  }
  else if (!setpointConfirmed) {
    lcd_print("Set Temp: --    ");
  }
  else if (motor_getDirection() == 1) {
    lcd_print("Fan: FORWARD    ");
  }
  else if (motor_getDirection() == -1) {
    lcd_print("Fan: REVERSE    ");
  }
  else {
    lcd_print("Fan: STOPPED    ");
  }
}

// ======================================
// SETUP
// ======================================

void setup() {
  i2c_begin();

  adc_init();
  rtc_init();
  keypad_init();
  hbridge_init();

  // Initialize LCD.
  lcd_init();
  lcd_backlight();

  stopFan();

  // Startup message.
  lcd_setCursor(0, 0);
  lcd_print("AC CONTROL PANEL");

  lcd_setCursor(0, 1);
  lcd_print("System Ready");

  delay(2000);

  lcd_clear();
}

// ======================================
// MAIN LOOP
// ======================================

void loop() {
  uint8_t h, m, s;
  rtc_get_time(&h, &m, &s);

  // Read actual temperature.
  actualTemp = readTemperature();

  // Read keypad.
  readKeypad();

  // Compare actual and reference temperature.
  controlFan();

  // Display information.
  updateLCD();

  delay(100);
}

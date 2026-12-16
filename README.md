# Automotive AC Control Panel

## Project Overview

The **Automotive AC Control Panel** is an embedded systems project designed to monitor temperature and control a DC motor using an Arduino Uno and the ATmega328P microcontroller.

The system uses an LM35 temperature sensor to measure the temperature, a 4×4 keypad (configured as 4×3) to enter the desired temperature, and a 16×2 LCD to display system information. An L298N H-Bridge driver controls the motor's direction and speed.

## Repository Contents

### 1. Main Program
- [main.ino](./main.ino) – Main program that coordinates the system modules.

### 2. ADC and Temperature Sensor
- [adc.ino](./adc.ino) – ADC configuration and temperature measurement.
- [adc.h](./adc.h) – ADC function declarations.

### 3. Keypad
- [keypad.ino](./keypad.ino) – Keypad initialization and input scanning.
- [keypad.h](./keypad.h) – Keypad function declarations.

### 4. LCD Display
- [lcd.ino](./lcd.ino) – LCD initialization and display functions.
- [lcd.h](./lcd.h) – LCD function declarations.

### 5. I²C Communication
- [i2c.ino](./i2c.ino) – I²C communication implementation.
- [i2c.h](./i2c.h) – I²C function declarations.

### 6. Motor and H-Bridge Control
- [motor.ino](./motor.ino) – Motor control functions.
- [motor.h](./motor.h) – Motor function declarations.
- [hbridge.ino](./hbridge.ino) – H-Bridge direction control.
- [hbridge.h](./hbridge.h) – H-Bridge function declarations.

### 7. PWM Control
- [pwm.ino](./pwm.ino) – PWM configuration and motor speed control.
- [pwm.h](./pwm.h) – PWM function declarations.

### 8. Real-Time Clock
- [rtc.ino](./rtc.ino) – Real-time clock implementation.
- [rtc.h](./rtc.h) – RTC function declarations.

### 9. Project Documentation
- [Project Design Document](./Automotive_AC_Control_Panel_Design%20%281%29.md) – Project design and technical documentation.
- [Bill of Materials (BOM)](./Automotive_AC_Control_Panel_BOM.xlsx) – Components and materials used in the project.
- [Test Cases](./Automotive_AC_Control_Panel_Test_Cases.robot) – Project testing scenarios.
- [Demonstration Video](./WhatsApp%20Video%202026-12-16%20at%2010.39.32%20AM%20%281%29.mp4) – Video demonstrating the project.

## Hardware Components

- Arduino Uno (ATmega328P)
- LM35 temperature sensor
- 16×2 I²C LCD
- 4×4 matrix keypad
- L298N H-Bridge motor driver
- Brushed DC motor
- Real-Time Clock (RTC) module
- Connecting wires and power supply

## System Operation

1. The LM35 sensor measures the temperature.
2. The ADC converts the analog sensor output into a digital value.
3. The user enters the desired temperature using the keypad.
4. The LCD displays the measured and reference temperatures.
5. The control system compares the measured temperature with the reference temperature.
6. The H-Bridge controls the motor direction.
7. PWM controls the motor speed according to the temperature difference.

## Software and Development

- **Microcontroller:** ATmega328P
- **Development Board:** Arduino Uno
- **Programming Environment:** Arduino IDE
- **Programming Approach:** Register-level embedded programming
- **Communication:** I²C
- **Motor Control:** H-Bridge and PWM

## Repository

[View the complete project on GitHub](https://github.com/alielwan52006/Proj3-embedded)

---

**Project:** Automotive AC Control Panel  
**Repository:** Proj3-embedded

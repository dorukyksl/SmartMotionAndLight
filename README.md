# SmartMotionAndLight

Bluetooth-controlled smart motion and lighting system based on Arduino.

![Project Image](project.jpg)

## About

This project is an Arduino application that provides LED and servo motor control by communicating with mobile devices via the HM-10 Bluetooth module. Current mode and values are displayed in real-time on a 16x2 LCD screen.

## Hardware Components

- Arduino UNO
- HM-10 Bluetooth Module
- Servo Motor
- LED
- 16x2 LCD Display
- Breadboard and Jumper Wires

## Pin Connections

| Component | Pin |
|-----------|-----|
| HM-10 RX | 2 |
| HM-10 TX | 3 |
| LCD RS | 8 |
| LCD E | 9 |
| LCD D4-D7 | 4, 5, 6, 7 |
| LED | 10 |
| Servo Motor | 11 |

## Features

### LED Modes

| Mode | Description |
|------|-------------|
| 0 | Off |
| 1 | Normal (constant brightness) |
| 2 | Blink |
| 3 | Breathe |
| 4 | Strobe (random blinking) |

### Motor Modes

| Mode | Description |
|------|-------------|
| 5 | Turn Right |
| 6 | Turn Left |
| 7 | Stop |

## Bluetooth Protocol

The device receives 2-byte commands:
- **1st Byte:** Mode (0-7)
- **2nd Byte:** Value (0-255) - LED brightness or motor speed

## Libraries Used

- `ServoTimer2.h` - Servo motor control
- `SoftwareSerial.h` - Bluetooth serial communication
- `LiquidCrystal.h` - LCD display control

## Installation

1. Open Arduino IDE
2. Install the required libraries
3. Upload `Content.ino` to Arduino
4. Make the hardware connections
5. Connect via Bluetooth and control

## License

This project was developed for educational purposes.

# Bluetooth Security Alarm System

## Project Information

- Name: Ivan Wu
- Course: CET 2411
- Final Project
- Board: Raspberry Pi Pico 2 W

## Project Purpose

The purpose of this project is to create a Bluetooth security alarm system that allows users to arm, disarm, and reset the system using a smartphone. A physical pushbutton represents a door sensor, and three LEDs display the current system status.

## Features

- Bluetooth communication using MicroBlue
- ARM, DISARM, and RESET commands
- Adjustable countdown from 3 to 10 seconds
- Physical pushbutton for door detection
- LED status indicators
- Non-blocking timing
- Serial monitor for testing and debugging
- C++ SecurityAlarm controller class

## Hardware Components

- Raspberry Pi Pico 2 W
- Red LED
- Yellow LED
- Green LED
- Three 220 ohm resistors
- 10k ohm potentiometer
- Pushbutton
- Breadboard
- Jumper wires
- USB cable
- Smartphone with MicroBlue

## GPIO Assignments

| Component | GPIO | Physical Pin |
|---|---|---|
| Red LED | GP5 | 7 |
| Yellow LED | GP10 | 14 |
| Green LED | GP15 | 20 |
| Pushbutton | GP16 | 21 |
| Potentiometer | GP26 | 31 |
| Potentiometer power | 3V3 OUT | 36 |
| Ground | GND | 3 |

## Physical Prototype

![Physical Prototype](prototype.jpg)

## Wiring Diagram

![Wiring Diagram](wiring_diagram.png)

## Operating States

| State | LED Behavior |
|---|---|
| DISARMED | Green LED ON |
| COUNTDOWN | Yellow LED flashing |
| ARMED | Yellow LED ON |
| ALARM | Red LED flashing |

## Software Design

The SecurityAlarm class controls the operating states, countdown, LEDs, and door sensor. The MicroBlueManager class handles Bluetooth communication between the Pico 2 W and the smartphone.

## Required Software and Libraries

- Visual Studio Code
- Raspberry Pi Pico extension
- Raspberry Pi Pico SDK 2.3.1
- ARM GCC toolchain
- CMake
- Ninja
- MicroBlue application
- CET 2411 MicroBlue, LED, and BUTTON libraries

Course-provided dependencies can be obtained from the CET 2411 Week 13 project materials.

## Build Instructions

1. Download or clone this repository.
2. Open the project folder in Visual Studio Code.
3. Install the required Pico SDK and toolchain.
4. Configure the project for Pico 2 W.
5. Run the following commands in a configured Pico development terminal:

```bash
cmake -S . -B build -G Ninja -DPICO_BOARD=pico2_w
cmake --build build
```

6. Hold the BOOTSEL button while connecting the Pico to the computer.
7. Copy security_alarm.uf2 from the build folder to the Pico drive.

## Operating Instructions

1. Connect the Pico 2 W to USB power.
2. Open the MicroBlue application.
3. Connect to CET2411_Ivan.
4. Configure three buttons with IDs bu0, bu1, and bu2.
5. Set the potentiometer to the desired countdown duration.
6. Press ARM (bu0).
7. Wait until the yellow LED stays on.
8. Press the physical pushbutton to trigger the alarm.
9. Press DISARM (bu1) or RESET (bu2) to return to the disarmed state.

## Testing and Results

| Test | Actual Result | Status |
|---|---|---|
| Bluetooth ARM | Armed after a 3.326-second countdown | Passed |
| Door sensor | Alarm successfully triggered | Passed |
| Bluetooth DISARM | System returned to DISARMED | Passed |
| Potentiometer | ADC reached 4095 with a 10-second countdown | Passed |

## Conclusion

This project demonstrates Bluetooth communication, physical inputs, LED outputs, C++ classes, and non-blocking timing using the Raspberry Pi Pico 2 W.

Future improvements include adding a buzzer, a magnetic door sensor, and phone notifications.

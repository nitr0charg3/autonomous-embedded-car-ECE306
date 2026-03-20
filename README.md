# Embedded Wireless & Autonomous Car

A bare-metal embedded system built on the TI MSP430FR2355 microcontroller
featuring both remote Wi-Fi control and autonomous line following.

## Features
- Remote control via Wi-Fi using UART command parsing
- Autonomous black line following using IR sensors and a PD controller
- Low-level drivers for motors, LCD, IR sensors, and serial communication
- Power optimization using timer and event-driven interrupts

## Hardware
- TI MSP430FR2355 launchpad
- Power System
- H-bridge
- DC Motors
- ESP32-WROOM Wi-Fi IoT module
- IR emitters and detectors

## Software & Tools
- Language: C
- Communication: UART, GPIO, ADC, PWM
- Debugging: Oscilloscope, multimeter, bench power supply

## What I learned
Interpreting datasheets, writing embedded firmware,
debugging hardware-software integration, and
designing a real-time background-foreground operating system.

# PSOC Embedded Systems Labs

Cypress PSOC5 microcontroller projects: capacitance meter, DS1302 real-time clock, servo motor control, RGB LED PWM controller, and a FreeRTOS multitasking demo.

## Context
- **Date:** 2019
- **Institution:** Universidad Politecnica de Yucatan (UPY)
- **Course/Event:** Embedded Systems Programming
- **Type:** University Project

## Tech Stack
- Cypress PSOC Creator (PSOC5 microcontroller)
- FreeRTOS V10.2.1 (multitasking demo)
- Peripherals: ADC, Timer, PWM, UART, LCD, I2C

## How to Run
Open the `.cydsn` workspace in each folder with PSOC Creator. Build and program the PSOC device. The FreeRTOS demo is a standalone `.c` file.

## Projects

| Folder | What it does |
|--------|-------------|
| `capacitance-meter/` | Measures capacitance using RC charging: starts timer, reads ADC voltage, stops when voltage reaches 3.15-3.25V threshold, calculates C = (t/R) x 1e6. Displays result on LCD |
| `rtc-clock/` | Digital clock with DS1302 RTC chip. Bit-banged serial protocol, BCD conversion, reads/writes date and time. Displays "Time: HH:MM:SS" and "Date: DD/MM/YYYY" on LCD |
| `servo-motor/` | Controls servo motor position via PWM. Receives position value from UART, maps to PWM duty cycle: `PWM_WriteCompare(2000 - value)` |
| `rgb-led-pwm/` | RGB LED controller. Receives 3 PWM values via UART (red, blue, green), inverts for active-low configuration (255 - pwm), displays "Loading..." on LCD during startup |
| `freertos-demo/` | FreeRTOS V10.2.1 on CY8C5588AX-060. 4 tasks at different priorities + idle task + binary semaphore. Tasks write to LCD and UART, Task4 reads UART input. Demonstrates preemptive scheduling |

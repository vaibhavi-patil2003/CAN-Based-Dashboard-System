# CAN-Based Dashboard System

This project is a vehicle dashboard built on the CAN protocol. It uses PIC18F4580 microcontrollers programmed in Embedded C, with three ECUs working together to monitor vehicle parameters and show them on a display.

## About the project

In a real car, different electronic units need to share information with each other. I built this project to understand how that works. Each ECU handles its own job, and they talk to each other over a CAN bus, the same kind of communication used in modern vehicles.

## How it works

- **ECU1** collects the vehicle data (for example speed and RPM) and sends it over the CAN bus.
- **ECU2** handles other inputs such as fuel level, temperature and indicators.
- **ECU3** receives the data from the other ECUs and displays it on the dashboard.

## What I used

- PIC18F4580 microcontroller
- Embedded C
- CAN protocol
- MPLAB X IDE with the XC8 compiler
- LCD for the dashboard display

## Project structure

Each ECU has its own folder with its source files:

- `ECU1/` code for ECU1
- `ECU2/` code for ECU2
- `ECU3/` code for ECU3

## Running it

1. Open an ECU folder in MPLAB X.
2. Build the project.
3. Program the hex file onto the matching PIC18F4580 board.
4. Connect all three boards to the CAN bus and power them on.

## What I learned

Working on this taught me how CAN messages are sent and received, how to split a system across multiple controllers, and how to debug communication between them.

## Author

Vaibhavi Patil

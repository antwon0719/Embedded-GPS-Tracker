
# Embedded GPS Tracker

## Project Overview

An embedded GPS tracking system developed using an Adafruit Feather M0 Proto microcontroller, an Adafruit Ultimate GPS FeatherWing, and a SparkFun Micro OLED display.

The system receives and processes satellite positioning data, displaying latitude, longitude, satellite count, and GPS fix quality directly on an OLED screen.

## Features

- Latitude and longitude display
- GPS satellite count monitoring
- GPS fix quality indicator
- Automatic display updates at 1 Hz
- GPS connection status detection
- UART and I²C communication
- Non-blocking display refresh scheduling
- Serial diagnostics

## Hardware Components

| Component | Purpose |
|---|---|
| Adafruit Feather M0 Proto (ATSAMD21) | Main microcontroller |
| Adafruit Ultimate GPS FeatherWing | Receives GPS positioning data |
| SparkFun Qwiic Micro OLED | Displays GPS information |

### Hardware Links

- [Adafruit Feather M0 Proto](https://www.adafruit.com/product/2772)
- [Adafruit Ultimate GPS FeatherWing](https://www.adafruit.com/product/3133)
- [SparkFun Qwiic Micro OLED](https://www.sparkfun.com/sparkfun-micro-oled-breakout-qwiic-lcd-22495.html)

## Software and Technologies

- C++
- Arduino IDE
- UART
- I²C
- NMEA 0183
- Adafruit GPS Library
- SparkFun Qwiic OLED Arduino Library

## System Architecture

```text
Ultimate GPS FeatherWing
           |
          UART
           |
  Adafruit Feather M0
           |
          I²C
           |
  SparkFun Micro OLED
```

## How It Works

1. The GPS module receives positioning information from satellites.
2. The GPS module transmits NMEA RMC and GGA messages to the Feather M0 through UART.
3. The microcontroller processes the incoming data using the Adafruit GPS Library.
4. Latitude, longitude, satellite count, and GPS fix quality are extracted.
5. The information is sent to the OLED display through I²C.
6. The display refreshes every second.
7. If a valid GPS position is unavailable, the display shows "No GPS fix" and the satellite count.

## Example Display

```text
45.5945
-121.1787
Sats 8
Qual 1
```

These values are illustrative examples. Satellite count and fix quality indicate positioning reliability rather than direct radio signal strength.

## Challenges and Lessons Learned

### Hardware and Library Integration

One of the main challenges was integrating three different hardware components and their supporting libraries into a single embedded system.

This involved troubleshooting library compatibility, configuring UART and I²C communication, and ensuring that the microcontroller could communicate with both the GPS module and OLED display.

### Learning the GPS Library

Another significant challenge was learning how the Adafruit GPS Library operates. I had to understand how GPS messages are received, how NMEA data is parsed, and how to access specific information such as geographic coordinates, satellite count, and GPS fix quality.

Working through these challenges improved my ability to read technical documentation, understand unfamiliar libraries, and troubleshoot hardware and software integration issues.

## Technical Specifications

| Parameter | Configuration |
|---|---|
| GPS communication | UART |
| GPS baud rate | 9600 |
| OLED communication | I²C |
| GPS update rate | 1 Hz |
| Display refresh interval | 1000 ms |
| Serial debugging baud rate | 115200 |
| Programming language | C++ |

## Installation and Setup

1. Install Arduino IDE.
2. Install board support for the Adafruit Feather M0.
3. Install the Adafruit GPS Library and SparkFun Qwiic OLED Arduino Library.
4. Connect the GPS module and OLED display to the microcontroller.
5. Open `gps_oled_display1.ino` in Arduino IDE.
6. Select the appropriate board and serial port.
7. Compile and upload the firmware.
8. Allow the GPS module to acquire a satellite fix.

## Skills Demonstrated

- Embedded systems programming
- C++ firmware development
- Microcontroller programming
- Library integration
- UART and I²C communication
- Hardware and software debugging
- GPS data processing
- Technical documentation
- Hardware integration

## Future Improvements

- GPS data logging
- Speed and altitude monitoring
- Battery-powered portable enclosure
- Wireless data transmission
- Route tracking and visualization

## Author

Anthony Santana Ortega

Computer Engineering Student  
Northeastern University

GitHub: https://github.com/antwon0719

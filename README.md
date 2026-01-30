# Smart Dustbin with Odor Neutralizer

## Overview

A unique twist on waste bins. This smart dustbin not only detects when it's full but also activates a small fan with a charcoal filter to neutralize odors, keeping your space fresh. This project is perfect for kitchens, bathrooms, or any area where trash odors can be problematic.

## Features

- **Full-bin Detection**: Uses ultrasonic sensor to detect trash fill level
- **Automatic Odor Neutralization**: Activates fan with charcoal filter when odors are detected
- **Hygiene Improvement**: Reduces unpleasant smells and bacterial growth
- **Visual Indicators**: LED status indicators for bin status
- **Alert System**: Buzzer alerts when bin needs emptying
- **IoT Ready (ESP32)**: WiFi connectivity for remote monitoring and notifications

## Tech Stack

- **Arduino Version**: Arduino Uno/Nano with ultrasonic sensor, DC fan, LED, and buzzer
- **ESP32 Version**: Adds WiFi connectivity for IoT features and remote monitoring
- **Ultrasonic Sensor**: HC-SR04 for distance measurement
- **DC Fan**: 5V brushless fan for air circulation through charcoal filter
- **Charcoal Filter**: Activated carbon filter for odor absorption

## Hardware Components

### Required Components
| Component | Quantity | Purpose |
|-----------|----------|---------|
| Arduino Uno/Nano or ESP32 | 1 | Main controller |
| Ultrasonic Sensor (HC-SR04) | 1 | Distance/fill level detection |
| DC Fan (5V) | 1 | Air circulation for odor neutralization |
| Activated Carbon Filter | 1 | Odor absorption |
| LED (Green/Red) | 2 | Status indicators |
| Buzzer | 1 | Audio alerts |
| Relay Module (5V) | 1 | Fan control |
| Jumper Wires | As needed | Connections |
| Breadboard/PCB | 1 | Circuit assembly |
| Power Supply (5V/2A) | 1 | Power for Arduino/fan |

### Optional Components
- RGB LED for status
- LCD display for distance display
- WiFi module (for Arduino version)
- Battery backup

## Circuit Diagram

```
ARDUINO/ESP32 PINOUT:
=====================

Ultrasonic Sensor:
  - VCC → 5V
  - GND → GND
  - TRIG → Digital Pin 9
  - ECHO → Digital Pin 10

DC Fan (via Relay):
  - IN → Digital Pin 8
  - VCC → 5V
  - GND → GND
  - NC → Fan Positive
  - COM → 5V Power Supply

Status LEDs:
  - Green LED → Digital Pin 6 (through 220Ω resistor)
  - Red LED → Digital Pin 7 (through 220Ω resistor)

Buzzer:
  - Positive → Digital Pin 5
  - Negative → GND

Optional LCD Display:
  - SDA → A4
  - SCL → A5
```

## How It Works

### Odor Neutralization Process
1. **Detection Phase**: The ultrasonic sensor continuously measures the distance from the bin lid to the trash surface
2. **Level Calculation**: The controller calculates fill level based on distance measurements
3. **Fan Activation**: When fill level exceeds threshold OR manual activation, the fan turns on
4. **Air Circulation**: Fan draws air through the activated charcoal filter
5. **Odor Removal**: Charcoal filter absorbs and neutralizes odors
6. **Status Indication**: LEDs show current bin status (Green = OK, Yellow = Filling, Red = Full)

### Threshold Levels
- **Empty Zone**: 0-30% full - Normal operation
- **Filling Zone**: 30-70% full - Warning indicator
- **Full Zone**: 70-100% full - Alert + Fan activated

## Installation

### Arduino Version
1. Connect components according to circuit diagram
2. Open `src/Arduino/smart_dustbin_odor_neutralizer.ino` in Arduino IDE
3. Select correct board and port
4. Upload the sketch
5. Power on the system

### ESP32 Version
1. Connect components according to circuit diagram
2. Open project in PlatformIO or Arduino IDE with ESP32 support
3. Configure WiFi credentials in code
4. Select ESP32 board and upload
5. Monitor serial output for connection status

## Configuration

### Adjustable Parameters (Arduino Code)
```cpp
#define TRIGGER_DISTANCE 15    // Distance in cm to activate fan
#define FULL_DISTANCE 5        // Distance in cm for "full" alert
#define MEASUREMENT_DELAY 500  // Delay between measurements in ms
```

### WiFi Configuration (ESP32)
```cpp
const char* wifi_ssid = "YOUR_WIFI_SSID";
const char* wifi_password = "YOUR_WIFI_PASSWORD";
```

## Usage

### Normal Operation
1. Power on the system
2. Green LED indicates normal operation
3. Fan activates automatically when trash level rises above threshold

### Emptying the Bin
1. When bin is full (Red LED + Buzzer), empty the trash
2. System resets automatically when distance increases

### Manual Fan Activation
- Press the reset button or power cycle to restart

## Project Structure

```
smart-dustbin-odor-neutralizer/
├── README.md                 # This file
├── TODO.md                   # Development tracker
├── src/
│   ├── Arduino/
│   │   └── smart_dustbin_odor_neutralizer.ino
│   └── ESP/
│       └── main.cpp
└── docs/
    ├── Arduino/
    │   └── README.md
    └── ESP/
        └── README.md
```

## Troubleshooting

| Issue | Possible Cause | Solution |
|-------|---------------|----------|
| Fan not working | Relay not connected | Check relay connections |
| Wrong distance readings | Sensor dirty | Clean ultrasonic sensor |
| Constant buzzer | Threshold too low | Adjust FULL_DISTANCE value |
| No power | Incorrect wiring | Verify all connections |

## Maintenance

1. **Weekly**: Clean ultrasonic sensor with dry cloth
2. **Monthly**: Check fan operation and clean dust
3. **Every 3 months**: Replace charcoal filter
4. **As needed**: Empty bin before overflow

## Safety Notes

- Use proper voltage ratings for all components
- Ensure fan is rated for continuous operation
- Keep electronic components away from moisture
- Use proper insulation for all connections

## License

This project is open source and available under the MIT License.

## Contributing

Feel free to contribute by:
- Adding new features
- Improving documentation
- Reporting bugs
- Suggesting enhancements

## Author

Created as part of IoT and embedded systems learning projects.


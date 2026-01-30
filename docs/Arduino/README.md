# Smart Dustbin Odor Neutralizer - Arduino Documentation

## Overview

This document provides detailed instructions for setting up and using the Arduino version of the Smart Dustbin Odor Neutralizer.

## Hardware Requirements

### Required Components
| Component | Specification | Quantity |
|-----------|---------------|----------|
| Arduino Board | Uno, Nano, or compatible | 1 |
| Ultrasonic Sensor | HC-SR04 | 1 |
| DC Fan | 5V, 0.15-0.25A | 1 |
| Relay Module | 5V, single channel | 1 |
| LED | 5mm, any color | 2 |
| Buzzer | Active, 5V | 1 |
| Resistors | 220Ω | 2 |
| Jumper Wires | Male-Male, Male-Female | As needed |
| Breadboard | Standard size | 1 |
| Power Supply | 5V, 2A | 1 |

### Optional Components
- RGB LED (for status indication)
- LCD Display (16x2) for distance display
- Push button (for manual fan control)

## Pin Configuration

### Default Pin Assignment
```
Arduino Pin | Component          | Notes
------------|--------------------|---------------------------
Pin 9       | HC-SR04 TRIG       | Ultrasonic trigger
Pin 10      | HC-SR04 ECHO       | Ultrasonic echo
Pin 8       | Relay IN           | Fan control (active HIGH)
Pin 6       | Green LED          | Status indicator
Pin 7       | Red LED            | Full alert indicator
Pin 5       | Buzzer             | Audio alerts
5V          | VCC                | Sensor and relay power
GND         | GND                | Common ground
```

## Wiring Instructions

### Step 1: Ultrasonic Sensor (HC-SR04)
```
HC-SR04 Pin  → Arduino Pin
VCC          → 5V
GND          → GND
TRIG         → Pin 9
ECHO         → Pin 10
```

### Step 2: Relay Module
```
Relay Module  → Arduino Pin
VCC           → 5V
GND           → GND
IN            → Pin 8
```

### Step 3: Status LEDs
```
Green LED:
  Anode (+) → Pin 6 (through 220Ω resistor)
  Cathode (-) → GND

Red LED:
  Anode (+) → Pin 7 (through 220Ω resistor)
  Cathode (-) → GND
```

### Step 4: Buzzer
```
Buzzer (+) → Pin 5
Buzzer (-) → GND
```

### Step 5: DC Fan (via Relay)
```
Fan (+) → Relay NO (Normally Open)
Fan (-) → 5V Power Supply
Relay COM → 5V Power Supply
```

## Installation

### Software Setup
1. Download and install [Arduino IDE](https://www.arduino.cc/en/software)
2. Connect Arduino board via USB
3. Open `src/Arduino/smart_dustbin_odor_neutralizer.ino`
4. Select correct board: **Tools → Board → Arduino Uno/Nano**
5. Select correct port: **Tools → Port**
6. Click **Upload** button

### Configuration
Modify the following constants at the top of the sketch:

```cpp
#define TRIGGER_DISTANCE 15    // Fan activates at this distance (cm)
#define FULL_DISTANCE 5        // "Full" alert distance (cm)
#define MEASUREMENT_DELAY 500  // Measurement interval (ms)
#define FAN_RUN_TIME 3000      // Fan run duration (ms)
```

## Calibration

The system can be calibrated when the bin is empty:

1. Ensure the bin is completely empty
2. Open Serial Monitor (Tools → Serial Monitor)
3. The system will display current distance readings
4. Note the "empty distance" value
5. Modify `EMPTY_DISTANCE` constant in code if needed

## Operation

### Status Indicators
| LED State | Meaning |
|-----------|---------|
| Green ON, Red OFF | Normal operation |
| Green OFF, Red ON | Bin filling - fan may activate |
| Green OFF, Red FLASHING | Bin full - needs emptying |
| Both LEDs OFF | System error or powering up |

### Buzzer Alerts
- **Short beep (200ms)**: Bin is full
- **Repeated beeps**: System requires attention

### Serial Monitor Output
Open Serial Monitor (115200 baud) to see:
- Distance measurements
- Fill percentage
- Fan status
- System state

## Troubleshooting

### Common Issues

#### Fan Not Working
- Check relay connections
- Verify relay is getting 5V
- Test with multimeter
- Ensure FAN_PIN is not damaged

#### Incorrect Distance Readings
- Clean ultrasonic sensor
- Check for obstructions
- Verify TRIG_PIN and ECHO_PIN connections
- Increase MEASUREMENT_DELAY for stability

#### Constant Buzzer
- Empty the bin
- Check FULL_DISTANCE value
- Verify ultrasonic sensor position

#### LEDs Not Lighting
- Check resistor values (220Ω)
- Verify LED polarity
- Check pin connections

### Technical Support
- Check Serial Monitor for error messages
- Verify all connections
- Ensure proper power supply (5V, 2A minimum)

## Maintenance

### Weekly
- Clean ultrasonic sensor with dry cloth
- Check fan operation

### Monthly
- Clean dust from fan and filter
- Test relay operation

### Every 3 Months
- Replace activated charcoal filter
- Check all connections

## Safety Precautions

1. **Power**: Use proper voltage ratings
2. **Isolation**: Keep electronics away from moisture
3. **Fan**: Ensure fan is rated for continuous operation
4. **Connections**: Use proper insulation
5. **Heat**: Allow adequate ventilation

## Schematic

```
                    +5V
                     |
     +--------------+-----------------+
     |              |                 |
    +++            +++               +++
    | |            | |               | | 220Ω
    | | R1         | | R2            | |  (x2)
    +++            +++               +++
     |              |                 |
    LED            LED              BUZ
    (G)            (R)               |
     |              |                 |
    Pin6           Pin7             Pin5
     |              |                 |
    +--------------+-----------------+
     |              |                 |
    GND            GND              GND
```

## Performance Tips

1. **Mounting**: Position ultrasonic sensor at top of bin
2. **Angle**: Ensure sensor points straight down
3. **Filtering**: Use foam or felt around sensor to reduce echoes
4. **Ventilation**: Mount fan and filter for optimal air flow
5. **Power**: Use dedicated power supply for fan

## Code Functions

| Function | Description |
|----------|-------------|
| `measureDistance()` | Returns distance in cm |
| `calculateFillPercentage()` | Returns fill level as % |
| `updateSystemState()` | Updates LED and fan states |
| `startFan()` | Activates fan |
| `stopFan()` | Deactivates fan |
| `beepBuzzer()` | Sounds buzzer briefly |
| `calibrateEmptyDistance()` | Calibrates empty bin distance |

## References

- [Arduino IDE Documentation](https://www.arduino.cc/en/Guide/HomePage)
- [HC-SR04 Datasheet](https://cdn.sparkfun.com/datasheets/Sensors/Proximity/HCSR04.pdf)
- [Arduino Relay Tutorial](https://www.arduino.cc/en/Tutorial/RelayTutorial)


# Smart Dustbin Odor Neutralizer - ESP32 Documentation

## Overview

This document provides detailed instructions for setting up and using the ESP32 version of the Smart Dustbin Odor Neutralizer with IoT capabilities.

## Hardware Requirements

### Required Components
| Component | Specification | Quantity |
|-----------|---------------|----------|
| ESP32 Dev Board | ESP32-WROOM-32 | 1 |
| Ultrasonic Sensor | HC-SR04 | 1 |
| DC Fan | 5V, 0.15-0.25A | 1 |
| Relay Module | 5V, single channel | 1 |
| LED | 5mm, any color | 2 |
| Buzzer | Active, 5V | 1 |
| Resistors | 220Ω | 2 |
| Jumper Wires | Assorted | As needed |
| Breadboard | Standard size | 1 |
| Power Supply | 5V, 2A | 1 |

### Optional Components
- RGB LED (WS2812B) for status
- I2C LCD Display for local status
- External WiFi antenna (for better range)

## Pin Configuration

### Default Pin Assignment (GPIO)
```
ESP32 Pin     | Component          | Notes
--------------|--------------------|---------------------------
GPIO 25       | HC-SR04 TRIG       | Ultrasonic trigger
GPIO 26       | HC-SR04 ECHO       | Ultrasonic echo
GPIO 14       | Relay IN           | Fan control
GPIO 27       | Green LED          | Status indicator
GPIO 12       | Red LED            | Full alert indicator
GPIO 13       | Buzzer             | Audio alerts
GPIO 2        | Built-in LED       | WiFi status
3.3V          | Sensor VCC         | HC-SR04 power
5V            | Relay VCC          | Relay power
GND           | Common ground      | All GND connections
```

## Wiring Instructions

### Step 1: ESP32 Pin Connections
```
ESP32 Pin     → Component          → Arduino Pin Equivalent
--------------|--------------------|---------------------------
GPIO 25       → HC-SR04 TRIG       → Pin 9
GPIO 26       → HC-SR04 ECHO       → Pin 10
GPIO 14       → Relay IN           → Pin 8
GPIO 27       → Green LED          → Pin 6
GPIO 12       → Red LED            → Pin 7
GPIO 13       → Buzzer             → Pin 5
```

### Step 2: Power Connections
```
3.3V  → HC-SR04 VCC
5V    → Relay VCC
GND   → All GND connections
```

### Step 3: Fan Connections (via Relay)
```
5V Power Supply → Relay COM
Fan (+)         → Relay NO
Fan (-)         → 5V Power Supply
```

## Software Setup

### Option 1: Arduino IDE
1. Install [Arduino IDE](https://www.arduino.cc/en/software)
2. Add ESP32 board support:
   - File → Preferences → Additional Board Manager URLs
   - Add: `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
   - Tools → Board → Board Manager → Install "ESP32"
3. Open `src/ESP/main.cpp`
4. Select board: **Tools → Board → ESP32 Dev Module**
5. Select port
6. Upload

### Option 2: PlatformIO (Recommended)
1. Install [PlatformIO IDE](https://platformio.org/platformio-ide)
2. Create new project for ESP32
3. Copy code to `src/main.cpp`
4. Build and upload

### Required Libraries
```
ArduinoJson by Benoit Blanchon
PubSubClient by Nick O'Leary
WebServer by ESP32 Team
WiFi by ESP32 Team
```

## WiFi Configuration

Modify the following constants in the code:

```cpp
const char* wifi_ssid = "YOUR_WIFI_SSID";
const char* wifi_password = "YOUR_WIFI_PASSWORD";
```

### WiFi Best Practices
- Use 2.4GHz network (ESP32 doesn't support 5GHz)
- Ensure strong signal at installation location
- Use static IP for reliable operation

## Web Dashboard

Once connected to WiFi, access the dashboard:

1. Find ESP32 IP address (shown in Serial Monitor)
2. Open browser to `http://<IP_ADDRESS>/`
3. View real-time status
4. Control fan remotely

### API Endpoints
| Endpoint | Method | Description |
|----------|--------|-------------|
| `/` | GET | Main dashboard HTML |
| `/status` | GET | Auto-refresh status page |
| `/api/status` | GET | JSON status data |
| `/api/fan/on` | GET | Turn fan ON |
| `/api/fan/off` | GET | Turn fan OFF |

### Example API Response
```json
{
  "distance": 12,
  "fillPercentage": 40,
  "fanRunning": true,
  "isFull": false,
  "wifiConnected": true,
  "wifiRSSI": -45
}
```

## MQTT Integration

Configure MQTT for home automation:

```cpp
const char* mqtt_server = "YOUR_MQTT_BROKER_IP";
const int mqtt_port = 1883;
const char* mqtt_user = "MQTT_USERNAME";
const char* mqtt_password = "MQTT_PASSWORD";
const char* mqtt_topic = "home/dustbin/status";
```

### MQTT Topics
- **Publish**: `home/dustbin/status` - Status updates
- **Subscribe**: `home/dustbin/control` - Commands

### MQTT Commands
| Command | Action |
|---------|--------|
| `FAN_ON` | Turn fan on |
| `FAN_OFF` | Turn fan off |
| `STATUS` | Request status update |

### Example Home Assistant Integration
```yaml
# configuration.yaml
binary_sensor:
  - platform: mqtt
    name: "Dustbin Full"
    state_topic: "home/dustbin/status"
    value_template: "{{ value_json.isFull }}"
    device_class: problem

sensor:
  - platform: mqtt
    name: "Dustbin Fill Level"
    state_topic: "home/dustbin/status"
    value_template: "{{ value_json.fillPercentage }}"
    unit_of_measurement: "%"
```

## Blynk Integration (Optional)

1. Create Blynk project at [blynk.io](https://blynk.io)
2. Get Auth Token
3. Uncomment `#define USE_BLYNK`
4. Update template and auth credentials:

```cpp
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_DEVICE_NAME "SmartDustbin"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
```

### Blynk Virtual Pins
| Pin | Data | Description |
|-----|------|-------------|
| V0 | Distance | Current distance in cm |
| V1 | Fill % | Fill percentage |
| V2 | Fan | Fan ON/OFF status |
| V3 | Alert | Full bin notification |

## Configuration Options

### Threshold Settings
```cpp
#define TRIGGER_DISTANCE 15    // Fan activates (cm)
#define FULL_DISTANCE 5         // Full alert (cm)
#define EMPTY_DISTANCE 20       // Empty bin distance (cm)
```

### Timing Settings
```cpp
#define MEASUREMENT_DELAY 500   // Measurement interval (ms)
#define FAN_RUN_TIME 3000       // Fan run duration (ms)
#define WIFI_RETRY_DELAY 5000   // WiFi reconnect (ms)
```

## OTA Updates

ESP32 supports Over-The-Air updates:

1. Enable OTA in code:
   ```cpp
   #include <ArduinoOTA.h>
   ```
2. Add in `setup()`:
   ```cpp
   ArduinoOTA.begin();
   ```
3. Add in `loop()`:
   ```cpp
   ArduinoOTA.handle();
   ```
4. Upload via WiFi in Arduino IDE

## Troubleshooting

### WiFi Connection Issues
- Verify SSID and password
- Check 2.4GHz network
- Reduce distance to router
- Check WiFi signal strength (RSSI)

### MQTT Not Connecting
- Verify broker address and port
- Check authentication credentials
- Ensure broker is running
- Check firewall settings

### Web Server Not Accessible
- Verify IP address
- Check firewall settings
- Ensure ESP32 is on same network
- Ping ESP32 IP to verify connectivity

### Sensor Reading Issues
- Check power supply voltage
- Verify pin connections
- Clean sensor surface
- Increase MEASUREMENT_DELAY

## Advanced Features

### Custom Status Page
Modify `handleRoot()` function in code to customize HTML.

### Multiple ESP32 Control
Use MQTT to coordinate multiple dustbins.

### Data Logging
Integrate with InfluxDB or similar for long-term data.

## Performance Optimization

1. **WiFi**: Use static IP to reduce connection time
2. **MQTT**: Increase publish interval for less load
3. **Deep Sleep**: Use for battery-powered operation
4. **Power**: Use dedicated 5V/2A supply

## Power Consumption

| Mode | Current |
|------|---------|
| Idle | ~80mA |
| WiFi Active | ~120mA |
| Fan Running | +150mA |

## Maintenance

### Weekly
- Check WiFi signal strength
- Clean ultrasonic sensor

### Monthly
- Update firmware if available
- Check relay operation

### Quarterly
- Replace charcoal filter
- Clean fan and vent

## Safety Notes

1. **Power Supply**: Use stable 5V/2A source
2. **Isolation**: Keep ESP32 away from moisture
3. **Fan Rating**: Ensure continuous duty rated
4. **Connections**: Use proper gauge wires for fan

## References

- [ESP32 Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/)
- [Arduino-ESP32 Library](https://github.com/espressif/arduino-esp32)
- [MQTT Protocol](https://mqtt.org/)
- [Home Assistant MQTT Integration](https://www.home-assistant.io/integrations/mqtt/)


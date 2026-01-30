/*
  Smart Dustbin Odor Neutralizer - ESP32 Version
  =================================================
  Author: Smart Home Projects
  Version: 1.0
  Date: 2024
  
  Description:
  This sketch implements a smart dustbin with automatic odor neutralization
  and WiFi connectivity for IoT integration. It supports remote monitoring,
  Blynk app integration, and real-time notifications.
  
  Features:
  - Ultrasonic distance measurement for fill level detection
  - Automatic fan activation when bin is full
  - WiFi connectivity for remote monitoring
  - Blynk IoT app integration
  - Web dashboard for status monitoring
  - MQTT support for home automation
  - OTA (Over-The-Air) updates capability
  
  Pin Configuration:
  - TRIG_PIN: GPIO 25
  - ECHO_PIN: GPIO 26
  - FAN_PIN: GPIO 14 (through relay)
  - GREEN_LED_PIN: GPIO 27
  - RED_LED_PIN: GPIO 12
  - BUZZER_PIN: GPIO 13
*/

// ============================================
// INCLUDES
// ============================================

#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include <PubSubClient.h>

// Uncomment to enable Blynk integration
// #define USE_BLYNK
#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_DEVICE_NAME "SmartDustbin"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"

// ============================================
// CONFIGURATION
// ============================================

// WiFi Configuration - UPDATE THESE VALUES
const char* wifi_ssid = "YOUR_WIFI_SSID";
const char* wifi_password = "YOUR_WIFI_PASSWORD";

// MQTT Configuration (optional - for home automation)
const char* mqtt_server = "mqtt broker IP";
const int mqtt_port = 1883;
const char* mqtt_user = "mqtt username";
const char* mqtt_password = "mqtt password";
const char* mqtt_topic = "home/dustbin/status";

// Web Server on port 80
WebServer server(80);

// MQTT Client
WiFiClient espClient;
PubSubClient mqttClient(espClient);

// Threshold distances (in cm)
#define TRIGGER_DISTANCE 15      // Distance at which fan activates
#define FULL_DISTANCE 5          // Distance at which bin is considered "full"
#define EMPTY_DISTANCE 20        // Distance when bin is empty

// Timing configuration
#define MEASUREMENT_DELAY 500    // Delay between measurements (milliseconds)
#define FAN_RUN_TIME 3000        // How long fan runs when activated (ms)
#define WIFI_RETRY_DELAY 5000    // WiFi reconnect delay

// Pin definitions (GPIO numbers)
const int TRIG_PIN = 25;         // Ultrasonic sensor trigger
const int ECHO_PIN = 26;         // Ultrasonic sensor echo
const int FAN_PIN = 14;          // Fan control (relay)
const int GREEN_LED_PIN = 27;    // Green LED
const int RED_LED_PIN = 12;      // Red LED
const int BUZZER_PIN = 13;       // Buzzer

// Built-in LED (for status)
#define BUILTIN_LED 2

// ============================================
// GLOBAL VARIABLES
// ============================================

long duration;                   // Duration of ultrasonic pulse
int distance;                    // Calculated distance
int fillPercentage;              // Fill level as percentage
bool fanRunning = false;         // Fan state
bool isFull = false;             // Bin full status
bool wifiConnected = false;      // WiFi connection status

unsigned long lastMeasurementTime = 0;
unsigned long fanStartTime = 0;
unsigned long lastBuzzerTime = 0;
unsigned long lastWifiRetry = 0;

// ============================================
// SETUP
// ============================================

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println(F(""));
  Serial.println(F("================================================"));
  Serial.println(F("Smart Dustbin Odor Neutralizer - ESP32 Version"));
  Serial.println(F("================================================"));
  Serial.println();
  
  // Initialize GPIO pins
  initGPIO();
  
  // Connect to WiFi
  initWiFi();
  
  // Initialize MQTT (if configured)
  initMQTT();
  
  // Setup web server routes
  setupWebServer();
  
  // Print configuration
  printConfiguration();
  
  Serial.println(F("System initialized and ready!"));
  Serial.println();
}

// ============================================
// MAIN LOOP
// ============================================

void loop() {
  // Get current time
  unsigned long currentTime = millis();
  
  // Handle WiFi
  handleWiFi();
  
  // Handle MQTT
  handleMQTT();
  
  // Handle web server
  server.handleClient();
  
  // Measure distance at specified interval
  if (currentTime - lastMeasurementTime >= MEASUREMENT_DELAY) {
    lastMeasurementTime = currentTime;
    
    // Measure distance
    distance = measureDistance();
    
    // Calculate fill percentage
    fillPercentage = calculateFillPercentage(distance);
    
    // Update system state
    updateSystemState();
    
    // Publish status to MQTT
    publishStatus();
    
    // Print debug information
    printStatus();
    
    // Update Blynk (if enabled)
    #ifdef USE_BLYNK
    updateBlynk();
    #endif
  }
  
  // Handle fan timer
  if (fanRunning && (currentTime - fanStartTime >= FAN_RUN_TIME)) {
    stopFan();
  }
  
  // Handle buzzer for full bin
  if (isFull && !fanRunning && (currentTime - lastBuzzerTime >= 1000)) {
    lastBuzzerTime = currentTime;
    beepBuzzer();
  }
  
  // Small delay for stability
  delay(10);
}

// ============================================
// GPIO INITIALIZATION
// ============================================

void initGPIO() {
  // Configure ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  // Configure output pins
  pinMode(FAN_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUILTIN_LED, OUTPUT);
  
  // Initialize outputs to LOW
  digitalWrite(FAN_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(BUILTIN_LED, LOW);
  
  // Set initial states
  fanRunning = false;
  isFull = false;
}

// ============================================
// WIFI FUNCTIONS
// ============================================

void initWiFi() {
  Serial.print(F("Connecting to WiFi"));
  
  WiFi.begin(wifi_ssid, wifi_password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(F("."));
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println(F(" Connected!"));
    Serial.print(F("IP Address: "));
    Serial.println(WiFi.localIP());
    
    // Blink built-in LED to indicate success
    for (int i = 0; i < 3; i++) {
      digitalWrite(BUILTIN_LED, HIGH);
      delay(200);
      digitalWrite(BUILTIN_LED, LOW);
      delay(200);
    }
  } else {
    wifiConnected = false;
    Serial.println(F(" Failed!"));
    Serial.println(F("Continuing in offline mode..."));
  }
}

void handleWiFi() {
  if (!wifiConnected && millis() - lastWifiRetry >= WIFI_RETRY_DELAY) {
    lastWifiRetry = millis();
    Serial.println(F("Retrying WiFi connection..."));
    WiFi.reconnect();
  }
  
  // Update WiFi status LED
  digitalWrite(BUILTIN_LED, wifiConnected ? HIGH : LOW);
}

// ============================================
// MQTT FUNCTIONS
// ============================================

void initMQTT() {
  if (strlen(mqtt_server) == 0 || strcmp(mqtt_server, "mqtt broker IP") == 0) {
    Serial.println(F("MQTT not configured - skipping"));
    return;
  }
  
  mqttClient.setServer(mqtt_server, mqtt_port);
  mqttClient.setCallback(mqttCallback);
  
  Serial.println(F("MQTT client initialized"));
}

void handleMQTT() {
  if (strlen(mqtt_server) == 0 || strcmp(mqtt_server, "mqtt broker IP") == 0) {
    return;
  }
  
  if (!mqttClient.connected() && wifiConnected) {
    reconnectMQTT();
  }
  
  mqttClient.loop();
}

void reconnectMQTT() {
  String clientId = "ESP32-Dustbin-";
  clientId += String(WiFi.macAddress());
  
  if (mqttClient.connect(clientId.c_str(), mqtt_user, mqtt_password)) {
    Serial.println(F("MQTT Connected"));
    mqttClient.subscribe(mqtt_topic);
  } else {
    Serial.print(F("MQTT Connection Failed, rc="));
    Serial.println(mqttClient.state());
  }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print(F("Message arrived ["));
  Serial.print(topic);
  Serial.print(F("] "));
  
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);
  
  // Parse command
  if (message == "FAN_ON") {
    startFan();
  } else if (message == "FAN_OFF") {
    stopFan();
  } else if (message == "STATUS") {
    publishStatus();
  }
}

void publishStatus() {
  if (!mqttClient.connected() || !wifiConnected) {
    return;
  }
  
  StaticJsonDocument<200> doc;
  doc["distance"] = distance;
  doc["fillPercentage"] = fillPercentage;
  doc["fanRunning"] = fanRunning;
  doc["isFull"] = isFull;
  doc["wifiRSSI"] = WiFi.RSSI();
  
  String payload;
  serializeJson(doc, payload);
  
  mqttClient.publish(mqtt_topic, payload.c_str());
}

// ============================================
// WEB SERVER FUNCTIONS
// ============================================

void setupWebServer() {
  server.on("/", handleRoot);
  server.on("/status", handleStatus);
  server.on("/api/status", handleAPIStatus);
  server.on("/api/fan/on", handleFanOn);
  server.on("/api/fan/off", handleFanOff);
  server.onNotFound(handleNotFound);
  
  server.begin();
  Serial.println(F("HTTP server started"));
}

void handleRoot() {
  String html = F("<!DOCTYPE html><html><head>");
  html += F("<title>Smart Dustbin Status</title>");
  html += F("<meta name='viewport' content='width=device-width, initial-scale=1'>");
  html += F("<style>body{font-family:Arial,sans-serif;margin:20px;background:#f5f5f5}");
  html += F(".container{max-width:600px;margin:0 auto;background:white;padding:20px;border-radius:10px;box-shadow:0 2px 10px rgba(0,0,0,0.1)}");
  html += F(".status{margin:20px 0;padding:15px;border-radius:5px}");
  html += F(".full{background:#ffebee;border-left:5px solid #f44336}");
  html += F(".filling{background:#fff3e0;border-left:5px solid #ff9800}");
  html += F(".normal{background:#e8f5e9;border-left:5px solid #4caf50}");
  html += F(".button{background:#2196f3;color:white;padding:10px 20px;border:none;border-radius:5px;cursor:pointer;margin:5px}");
  html += F(".button:hover{background:#1976d2}");
  html += F("</style></head><body>");
  html += F("<div class='container'><h1>Smart Dustbin Status</h1>");
  html += F("<div id='statusContainer'>");
  
  if (isFull) {
    html += F("<div class='status full'><h3>⚠️ BIN IS FULL!</h3>");
  } else if (distance <= TRIGGER_DISTANCE) {
    html += F("<div class='status filling'><h3>🟡 Filling Up - Fan Active</h3>");
  } else {
    html += F("<div class='status normal'><h3>✅ Normal Operation</h3>");
  }
  
  html += F("<p>Distance: ") + String(distance) + F(" cm</p>");
  html += F("<p>Fill Level: ") + String(fillPercentage) + F("%</p>");
  html += F("<p>Fan Status: ") + (fanRunning ? F("ON") : F("OFF")) + F("</p>");
  html += F("</div>");
  html += F("<button class='button' onclick=\"location.href='/api/fan/on'\">Turn Fan ON</button>");
  html += F("<button class='button' onclick=\"location.href='/api/fan/off'\">Turn Fan OFF</button>");
  html += F("<br><br><button class='button' onclick=\"location.reload()\">Refresh Status</button>");
  html += F("</div></body></html>");
  
  server.send(200, "text/html", html);
}

void handleStatus() {
  String html = F("<!DOCTYPE html><html><head>");
  html += F("<meta http-equiv='refresh' content='5'>");
  html += F("<title>Smart Dustbin - Auto Refresh</title>");
  html += F("<style>body{font-family:Arial;text-align:center;padding:50px}");
  html += F(".value{font-size:48px;color:#2196f3}");
  html += F(".label{font-size:18px;color:#666}");
  html += F(".warning{color:#ff5722}</style></head><body>");
  
  html += F("<div class='label'>Fill Level</div>");
  html += F("<div class='value'>") + String(fillPercentage) + F("%</div>");
  html += F("<br>");
  html += F("<div class='label'>Distance</div>");
  html += F("<div class='value'>") + String(distance) + F(" cm</div>");
  html += F("<br>");
  html += F("<div class='label'>Fan Status</div>");
  html += F("<div class='value ") + (fanRunning ? F("warning") : F("")) + F("'>") + (fanRunning ? F("ON") : F("OFF")) + F("</div>");
  
  server.send(200, "text/html", html);
}

void handleAPIStatus() {
  StaticJsonDocument<200> doc;
  doc["distance"] = distance;
  doc["fillPercentage"] = fillPercentage;
  doc["fanRunning"] = fanRunning;
  doc["isFull"] = isFull;
  doc["wifiConnected"] = wifiConnected;
  doc["wifiRSSI"] = WiFi.RSSI();
  
  String response;
  serializeJson(doc, response);
  
  server.send(200, "application/json", response);
}

void handleFanOn() {
  startFan();
  server.send(200, "text/plain", "Fan turned ON");
}

void handleFanOff() {
  stopFan();
  server.send(200, "text/plain", "Fan turned OFF");
}

void handleNotFound() {
  server.send(404, "text/plain", "Not found");
}

// ============================================
// ULTRASONIC SENSOR FUNCTIONS
// ============================================

int measureDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  duration = pulseIn(ECHO_PIN, HIGH, 30000);  // 30ms timeout
  
  int dist = duration / 58.2;
  
  if (dist < 0 || dist > 400) {
    dist = 400;
  }
  
  return dist;
}

int calculateFillPercentage(int dist) {
  int percentage = map(dist, FULL_DISTANCE, EMPTY_DISTANCE, 100, 0);
  percentage = constrain(percentage, 0, 100);
  return percentage;
}

// ============================================
// SYSTEM CONTROL FUNCTIONS
// ============================================

void updateSystemState() {
  if (distance <= FULL_DISTANCE) {
    isFull = true;
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
    
    if (!fanRunning) {
      startFan();
    }
  } else if (distance <= TRIGGER_DISTANCE && !fanRunning) {
    startFan();
    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(RED_LED_PIN, HIGH);
  } else {
    isFull = false;
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);
  }
}

void startFan() {
  fanRunning = true;
  fanStartTime = millis();
  digitalWrite(FAN_PIN, HIGH);
  Serial.println(F(">>> FAN ACTIVATED <<<"));
}

void stopFan() {
  fanRunning = false;
  digitalWrite(FAN_PIN, LOW);
  Serial.println(F(">>> FAN STOPPED <<<"));
}

void beepBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);
}

// ============================================
// UTILITY FUNCTIONS
// ============================================

void printConfiguration() {
  Serial.println(F("Configuration:"));
  Serial.println(F("-------------"));
  Serial.print(F("WiFi SSID: "));
  Serial.println(wifi_ssid);
  Serial.print(F("MQTT Server: "));
  Serial.println(mqtt_server);
  Serial.print(F("Trigger Distance: "));
  Serial.print(TRIGGER_DISTANCE);
  Serial.println(F(" cm"));
  Serial.print(F("Full Distance: "));
  Serial.print(FULL_DISTANCE);
  Serial.println(F(" cm"));
  Serial.println();
}

void printStatus() {
  Serial.print(F("DIST: "));
  Serial.print(distance);
  Serial.print(F(" cm | FILL: "));
  Serial.print(fillPercentage);
  Serial.print(F("% | FAN: "));
  Serial.print(fanRunning ? F("ON ") : F("OFF"));
  Serial.print(F(" | RSSI: "));
  Serial.print(WiFi.RSSI());
  Serial.print(F(" dBm | "));
  
  if (isFull) {
    Serial.println(F("FULL!"));
  } else if (distance <= TRIGGER_DISTANCE) {
    Serial.println(F("FILLING"));
  } else {
    Serial.println(F("NORMAL"));
  }
}

#ifdef USE_BLYNK
// ============================================
// BLYNK FUNCTIONS (Optional)
// ============================================

#include <BlynkSimpleEsp32.h>

void updateBlynk() {
  Blynk.virtualWrite(V0, distance);        // Distance
  Blynk.virtualWrite(V1, fillPercentage);  // Fill %
  Blynk.virtualWrite(V2, fanRunning);      // Fan status
  Blynk.virtualWrite(V3, isFull);          // Full alert
  
  if (isFull) {
    Blynk.notify("⚠️ Smart Dustbin is FULL!");
  }
}

void Blynk_Run() {
  Blynk.run();
}
#endif

// ============================================
// END OF CODE
// ============================================


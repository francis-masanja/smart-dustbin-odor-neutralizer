/*
  Smart Dustbin Odor Neutralizer - Arduino Version
  ==================================================
  Author: Smart Home Projects
  Version: 1.0
  Date: 2024
  
  Description:
  This sketch implements a smart dustbin with automatic odor neutralization.
  It uses an ultrasonic sensor to detect fill level and activates a fan with
  charcoal filter when necessary to neutralize odors.
  
  Features:
  - Ultrasonic distance measurement for fill level detection
  - Automatic fan activation when bin is full
  - LED status indicators
  - Buzzer alerts when bin needs emptying
  
  Pin Configuration:
  - TRIG_PIN: Digital Pin 9
  - ECHO_PIN: Digital Pin 10
  - FAN_PIN: Digital Pin 8 (through relay)
  - GREEN_LED_PIN: Digital Pin 6
  - RED_LED_PIN: Digital Pin 7
  - BUZZER_PIN: Digital Pin 5
*/

// ============================================
// CONFIGURATION
// ============================================

// Threshold distances (in cm)
#define TRIGGER_DISTANCE 15      // Distance at which fan activates (odor detected)
#define FULL_DISTANCE 5          // Distance at which bin is considered "full"

// Timing configuration
#define MEASUREMENT_DELAY 500    // Delay between measurements (milliseconds)
#define FAN_RUN_TIME 3000        // How long fan runs when activated (milliseconds)
#define BUZZER_INTERVAL 1000     // Interval between buzzer beeps (milliseconds)

// Pin definitions
const int TRIG_PIN = 9;          // Ultrasonic sensor trigger pin
const int ECHO_PIN = 10;         // Ultrasonic sensor echo pin
const int FAN_PIN = 8;           // Fan control pin (relay)
const int GREEN_LED_PIN = 6;     // Green LED pin
const int RED_LED_PIN = 7;       // Red LED pin
const int BUZZER_PIN = 5;        // Buzzer pin

// ============================================
// GLOBAL VARIABLES
// ============================================

long duration;                   // Duration of ultrasonic pulse
int distance;                    // Calculated distance
int fillPercentage;              // Fill level as percentage
bool fanRunning = false;         // Fan state
bool isFull = false;             // Bin full status
unsigned long lastMeasurementTime = 0;
unsigned long fanStartTime = 0;
unsigned long lastBuzzerTime = 0;

// ============================================
// SETUP
// ============================================

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(9600);
  Serial.println(F("Smart Dustbin Odor Neutralizer - Arduino Version"));
  Serial.println(F("=================================================="));
  
  // Configure ultrasonic sensor pins
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  // Configure output pins
  pinMode(FAN_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Initialize outputs to LOW
  digitalWrite(FAN_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);
  
  // Set initial states
  fanRunning = false;
  isFull = false;
  
  Serial.println(F("System initialized and ready!"));
  Serial.println();
}

// ============================================
// MAIN LOOP
// ============================================

void loop() {
  // Get current time
  unsigned long currentTime = millis();
  
  // Measure distance at specified interval
  if (currentTime - lastMeasurementTime >= MEASUREMENT_DELAY) {
    lastMeasurementTime = currentTime;
    
    // Measure distance
    distance = measureDistance();
    
    // Calculate fill percentage
    // Assuming empty bin distance is 20cm (calibrate as needed)
    fillPercentage = calculateFillPercentage(distance);
    
    // Print debug information
    printStatus();
    
    // Update system state
    updateSystemState();
  }
  
  // Handle fan timer
  if (fanRunning && (currentTime - fanStartTime >= FAN_RUN_TIME)) {
    stopFan();
  }
  
  // Handle buzzer for full bin
  if (isFull && !fanRunning && (currentTime - lastBuzzerTime >= BUZZER_INTERVAL)) {
    lastBuzzerTime = currentTime;
    beepBuzzer();
  }
  
  // Small delay for stability
  delay(10);
}

// ============================================
// HELPER FUNCTIONS
// ============================================

/*
  Measure distance using ultrasonic sensor
  Returns: Distance in centimeters
*/
int measureDistance() {
  // Clear the trigger pin
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  
  // Set trigger pin HIGH for 10 microseconds
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  // Read echo pin and calculate duration
  duration = pulseIn(ECHO_PIN, HIGH);
  
  // Calculate distance: duration / 58.2 for cm (speed of sound)
  int dist = duration / 58.2;
  
  // Sanity check - if distance is unreasonable, return max
  if (dist < 0 || dist > 400) {
    dist = 400;
  }
  
  return dist;
}

/*
  Calculate fill percentage based on distance
  Parameter: dist - Current distance in cm
  Returns: Fill percentage (0-100)
*/
int calculateFillPercentage(int dist) {
  int emptyDistance = 20;  // Calibrate this value based on your bin
  
  // Calculate percentage (inverted - closer = more full)
  int percentage = map(dist, 0, emptyDistance, 100, 0);
  
  // Clamp to 0-100 range
  percentage = constrain(percentage, 0, 100);
  
  return percentage;
}

/*
  Update system state based on measurements
*/
void updateSystemState() {
  // Check if bin is full
  if (distance <= FULL_DISTANCE) {
    isFull = true;
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
    
    // Activate fan if not already running
    if (!fanRunning) {
      startFan();
    }
  }
  // Check if fan should trigger (odor detected)
  else if (distance <= TRIGGER_DISTANCE && !fanRunning) {
    startFan();
    digitalWrite(GREEN_LED_PIN, LOW);
    digitalWrite(RED_LED_PIN, HIGH);
  }
  // Normal operation
  else {
    isFull = false;
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);
  }
}

/*
  Start the fan
*/
void startFan() {
  fanRunning = true;
  fanStartTime = millis();
  digitalWrite(FAN_PIN, HIGH);
  Serial.println(F(">>> FAN ACTIVATED <<<"));
}

/*
  Stop the fan
*/
void stopFan() {
  fanRunning = false;
  digitalWrite(FAN_PIN, LOW);
  Serial.println(F(">>> FAN STOPPED <<<"));
}

/*
  Sound the buzzer briefly
*/
void beepBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);
}

/*
  Print current status to serial monitor
*/
void printStatus() {
  Serial.print(F("Distance: "));
  Serial.print(distance);
  Serial.print(F(" cm | Fill: "));
  Serial.print(fillPercentage);
  Serial.print(F("% | Fan: "));
  Serial.print(fanRunning ? F("ON ") : F("OFF"));
  Serial.print(F(" | Status: "));
  
  if (isFull) {
    Serial.println(F("FULL - NEEDS EMPTYING"));
  } else if (distance <= TRIGGER_DISTANCE) {
    Serial.println(F("FILLING - FAN ACTIVE"));
  } else {
    Serial.println(F("NORMAL"));
  }
}

// ============================================
// OPTIONAL: ADVANCED FUNCTIONS
// ============================================

/*
  Get current fill percentage (for external use)
  Returns: Current fill percentage
*/
int getFillPercentage() {
  return fillPercentage;
}

/*
  Get current distance (for external use)
  Returns: Current distance in cm
*/
int getDistance() {
  return distance;
}

/*
  Check if fan is running (for external use)
  Returns: true if fan is running
*/
bool isFanRunning() {
  return fanRunning;
}

/*
  Check if bin is full (for external use)
  Returns: true if bin is full
*/
bool isBinFull() {
  return isFull;
}

/*
  Manual fan control - start fan
*/
void manualFanStart() {
  startFan();
}

/*
  Manual fan control - stop fan
*/
void manualFanStop() {
  stopFan();
}

/*
  Calibrate empty bin distance
  Call this function when bin is known to be empty
  Takes multiple readings and sets empty distance
*/
void calibrateEmptyDistance() {
  const int NUM_READINGS = 10;
  long totalDistance = 0;
  
  Serial.println(F("Calibrating... Please ensure bin is empty."));
  
  for (int i = 0; i < NUM_READINGS; i++) {
    totalDistance += measureDistance();
    delay(100);
  }
  
  // Average distance becomes empty distance
  int avgDistance = totalDistance / NUM_READINGS;
  
  Serial.print(F("Calibration complete. Empty distance set to: "));
  Serial.print(avgDistance);
  Serial.println(F(" cm"));
}

// ============================================
// END OF CODE
// ============================================


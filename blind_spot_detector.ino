// Pin Definitions for Left Blind Spot Sensor & Alert System
#define trigPin1 13
#define echoPin1 12
#define buzzerPin1 6

// Pin Definitions for Right Blind Spot Sensor & Alert System
#define trigPin2 11
#define echoPin2 10
#define buzzerPin2 7

// Pin Definition for Visual Indicator
#define led 8

void setup() {
  // Initialize Serial Communication for debugging at 9600 baud rate
  Serial.begin(9600);
  
  // Configure Output Pins
  pinMode(led, OUTPUT);
  pinMode(trigPin1, OUTPUT);
  pinMode(buzzerPin1, OUTPUT);
  pinMode(trigPin2, OUTPUT);
  pinMode(buzzerPin2, OUTPUT);
  
  // Configure Input Pins
  pinMode(echoPin1, INPUT);
  pinMode(echoPin2, INPUT);
  
  // Configure Pin 2 as Ground reference
  pinMode(2, OUTPUT);
  digitalWrite(2, LOW);
}

void loop() {
  // Process Left Sensor Signal & Alarm Logic
  calculateDistance(echoPin1, trigPin1, buzzerPin1);
  
  // Process Right Sensor Signal & Alarm Logic
  calculateDistance(echoPin2, trigPin2, buzzerPin2);
}

/**
 * Calculates proximity distance from ultrasonic sensor telemetry
 * and triggers dynamic audio-visual alerts.
 */
void calculateDistance(int echo, int trigger, int buzzer) {
  long duration, distance;
  
  // Send a 10-microsecond pulse to trigger pin
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  
  // Read returning echo pulse length in microseconds
  duration = pulseIn(echo, HIGH);
  
  // Calculate distance in centimeters (Speed of sound = 340 m/s or 29.1 us/cm)
  distance = (duration / 2) / 29.1;
  
  // Evaluate range threshold (Target zone: 0 cm to 100 cm)
  if (distance >= 100 || distance <= 0) {
    Serial.println("Out of range");
  } 
  else {
    // Generate 2000Hz frequency tone for 25ms
    tone(buzzer, 2000, 25);
    
    // Flash visual LED indicator
    digitalWrite(led, HIGH);
    delay(100);
    digitalWrite(led, LOW);
    delay(100);
    
    // Dynamic feedback delay: beep frequency increases as object gets closer
    delay(distance * 10);
    
    // Output telemetry data to Serial Monitor
    Serial.print(distance);
    Serial.println(" cm");
  }
}

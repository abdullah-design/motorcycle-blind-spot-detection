// Blind Spot Detection System for Motorcycles
// Project Code based on Final Thesis Report

#define trigPin1 13
#define echoPin1 12
#define buzzerPin1 6

#define trigPin2 11
#define echoPin2 10
#define buzzerPin2 7

#define led 8

void setup() {
  Serial.begin(9600);
  pinMode(led, OUTPUT);
  
  pinMode(trigPin1, OUTPUT);
  pinMode(echoPin1, INPUT);
  pinMode(buzzerPin1, OUTPUT);
  
  pinMode(trigPin2, OUTPUT);
  pinMode(echoPin2, INPUT);
  pinMode(buzzerPin2, OUTPUT);
  
  // Pin 2 used as Ground in setup
  pinMode(2, OUTPUT);
  digitalWrite(2, LOW);
}

void loop() {
  calculateDistance(echoPin1, trigPin1, buzzerPin1); // Left Sensor
  calculateDistance(echoPin2, trigPin2, buzzerPin2); // Right Sensor
}

void calculateDistance(int echo, int trigger, int buzzer) {
  long duration, distance;
  
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  
  duration = pulseIn(echo, HIGH);
  distance = (duration / 2) / 29.1; // Distance in cm
  
  if (distance >= 100 || distance <= 0) {
    Serial.println("Out of range");
  } else {
    tone(buzzer, 2000, 25);
    digitalWrite(led, HIGH);
    delay(100);
    digitalWrite(led, LOW);
    delay(100);
    delay(distance * 10);
    
    Serial.print(distance);
    Serial.println(" cm");
  }
}

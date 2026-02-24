#include <Arduino.h>

const int echoPin = 10;
const int trigPin = 9;
const int motorPin = 12;

const float distanceCmThreshLow = 150.0;
const float distanceCmThreshClose = 110.0;
const float distanceCmThreshAlert = 40.0;
const float distanceCmThreshDanger = 5.0;
const float speedOS = 0.0343;

float getDistance();

void setup() {
  Serial.begin(115200);
  pinMode(echoPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(motorPin, OUTPUT);
  Serial.println("System Ready!");
  delay(2000);
}

void loop() {
  float distance = getDistance();
  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > distanceCmThreshClose && distance <= distanceCmThreshLow) {
    digitalWrite(motorPin, HIGH);
    delay(350);
    digitalWrite(motorPin, LOW);
    delay(300);
  }
  else if (distance > distanceCmThreshAlert && distance <= distanceCmThreshClose) {
    digitalWrite(motorPin, HIGH);
    delay(200);
    digitalWrite(motorPin, LOW);
    delay(150);
  }
  else if (distance > distanceCmThreshDanger && distance <= distanceCmThreshAlert) {
    digitalWrite(motorPin, HIGH);
    delay(80);
    digitalWrite(motorPin, LOW);
    delay(50);
  }
  else if (distance > 0 && distance <= distanceCmThreshDanger) {
    digitalWrite(motorPin, HIGH);
    delay(50);
  }
  else {
    digitalWrite(motorPin, LOW);
    delay(50);
  }
}

float getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) return 0;

  return (duration * speedOS) / 2;
}
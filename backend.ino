#include <Servo.h>

const int trigPin = 8;
const int echoPin = 9;
long duration;
int distance;

Servo myServo;

// LED pins
const int led1 = 2;  
const int led2 = 3;  
const int led3 = 4;  
const int led4 = 5;  

// Buzzer pin
const int buzzer = 6;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(led4, OUTPUT);
  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);
  myServo.attach(10);
}

void loop() {
  for (int i = 15; i <= 165; i++) {  
    myServo.write(i);
    delay(30);
    distance = calculateDistance();
    alertSystem(distance);
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }

  for (int i = 165; i > 15; i--) {  
    myServo.write(i);
    delay(30);
    distance = calculateDistance();
    alertSystem(distance);
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}

int calculateDistance() { 
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH); 
  distance = duration * 0.034 / 2;
  return distance;
}

void alertSystem(int d) {
  // Reset all LEDs + buzzer
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);
  digitalWrite(led4, LOW);
  digitalWrite(buzzer, LOW);

  if (d <= 10) {
    // 4 LEDs ON + buzzer continuous
    digitalWrite(led1, HIGH);
    digitalWrite(led2, HIGH);
    digitalWrite(led3, HIGH);
    digitalWrite(led4, HIGH);
    digitalWrite(buzzer, HIGH); // continuous
  }
  else if (d <= 20) {
    // 3 LEDs ON + buzzer 3 beeps
    digitalWrite(led1, HIGH);
    digitalWrite(led2, HIGH);
    digitalWrite(led3, HIGH);
    beepBuzzer(3);
  }
  else if (d <= 30) {
    // 2 LEDs ON + buzzer 2 beeps
    digitalWrite(led1, HIGH);
    digitalWrite(led2, HIGH);
    beepBuzzer(2);
  }
  else if (d <= 40) {
    // 1 LED ON + buzzer 1 beep
    digitalWrite(led1, HIGH);
    beepBuzzer(1);
  }
}

void beepBuzzer(int times) {
  for (int i = 0; i < times; i++) {
    digitalWrite(buzzer, HIGH);
    delay(150);
    digitalWrite(buzzer, LOW);
    delay(150);
  }
}

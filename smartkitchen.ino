#include <Servo.h>

const int pinMq2 = A0;
const int ledHijau = 5;
const int ledMerah = 6;
const int trigPin = 9;    
const int echoPin = 10;   
const int servoPin1 = 11; 

int gasThreshold = 300;  

Servo servo1;  

void setup() {
    Serial.begin(9600);
  pinMode(pinMq2, INPUT);
  pinMode(ledHijau, OUTPUT);
  pinMode(ledMerah, OUTPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  servo1.attach(servoPin1);
  servo1.write(0);  
}

void loop() {
  int gasValue = analogRead(pinMq2);

  Serial.print("Gas Value: ");
  Serial.println(gasValue);

  Serial.print("Current Threshold: ");
  Serial.println(gasThreshold);


  if (gasValue > gasThreshold) {
        digitalWrite(ledMerah, HIGH);
    digitalWrite(ledHijau, LOW);
  } else {
    digitalWrite(ledMerah, LOW);
    digitalWrite(ledHijau, HIGH);
  }

  long duration, distance;

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  distance = duration * 0.034 / 2;

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance < 8) {
    servo1.write(90);  
  } else {
    servo1.write(0);   
  }
  delay(300);
}

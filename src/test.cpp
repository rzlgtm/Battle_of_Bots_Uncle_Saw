#include <Arduino.h>
#include <ESP32Servo.h>

#define IN1 12
#define IN2 14
#define IN3 27
#define IN4 26
#define SERVO_PIN 33

#define SERVO_MIN 0
#define SERVO_MAX 90

Servo testServo;

void stopDrive() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void setLeftMotor(int dir) {
  if (dir > 0) {
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
  } else if (dir < 0) {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
  } else {
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, LOW);
  }
}

void setRightMotor(int dir) {
  if (dir > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
  } else if (dir < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
  } else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
  }
}


void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopDrive();

  testServo.attach(SERVO_PIN, 500, 2500);
  testServo.write(SERVO_MIN);

  Serial.println("Bench test started.");
}

void loop() {
  Serial.println("1. Left motor forward");
  setLeftMotor(1);
  setRightMotor(0);
  delay(1000);

  Serial.println("2. Left motor reverse");
  setLeftMotor(-1);
  setRightMotor(0);
  delay(1000);

  Serial.println("3. Right motor forward");
  setLeftMotor(0);
  setRightMotor(1);
  delay(1000);

  Serial.println("4. Right motor reverse");
  setLeftMotor(0);
  setRightMotor(-1);
  delay(1000);

  Serial.println("5. Both motors forward");
  setLeftMotor(-1);
  setRightMotor(1);
  delay(1000);

  Serial.println("6. Stop drive + sweep servo to MAX");
  stopDrive();
  testServo.write(SERVO_MAX);
  delay(1000);

  Serial.println("7. Sweep servo back to MIN");
  testServo.write(SERVO_MIN);
  delay(1500);
}
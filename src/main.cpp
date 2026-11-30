#include <Arduino.h>
#include <BluetoothSerial.h>
#include <ESP32Servo.h>


enum ControlMode{
    BLUETOOTH,
    RADIO
};

void readBluetooth();
void readRadio();

ControlMode currentMode = BLUETOOTH;
BluetoothSerial SerialBT;
String receivedData = "";
int leftState = 0;
int rightState = 0;
int flipperState = 0;
int sawState = 0;
bool connected = false;

//pins
#define IN1 0
#define IN2 0
#define IN3 0
#define IN4 0
#define SERVO_PIN 0

//SERVO PARAMETERS
#define SERVO_MAX 180
#define SERVO_MIN 0
#define SERVO_STEP 4
#define SERVO_DELAY 20
Servo servo;
int currentServoAngle = SERVO_MIN;
int targetServoAngle = 0;

//SAW Parameters
Servo sawEsc;
#define SAW_PIN 0              
#define SAW_IDLE_US 1000        // 1000 for one-way ESC; 1500 for bidirectional center-stop
#define SAW_BOOST_US 1950       // High throttle burst to spin up fast
#define SAW_CRUISE_US 1550      // Safe continuous throttle after boost
#define SAW_BOOST_MS 400        // Max boost duration before stepping down
int prevSawState = 0;
unsigned long sawBoostStartMillis = 0;

//setting up
void setup_servo();
void setup_communication();
void setup_saw();

//control
void handleDrive();
void handleServo();
void handleSaw();
void hardBreak();


unsigned long prevMillis = 0;
unsigned long currentMillis = 0;

void setup() {
  Serial.begin(115200);

  pinMode(SERVO_PIN, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  setup_communication();
  setup_servo();
  hardBreak();

}

void idleServo(){
  servo.write(SERVO_MIN);
}

void hardBreak(){
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, HIGH);
}
void loop() {
  currentMillis = millis();

  if (currentMode == BLUETOOTH) {
        readBluetooth();
    } else {
        readRadio();
    }

  if (connected) {
        handleDrive();
        handleServo();
        handleSaw();
    } else {
        hardBreak();
        idleServo();
    }

}


//SERVO SETTINGS
void setup_servo(){
  servo.attach(SERVO_PIN);
  servo.write(SERVO_MIN);
}

void handleServo() {

  if (currentMillis - prevMillis >= SERVO_DELAY) {
    prevMillis = currentMillis;

    if (currentServoAngle < targetServoAngle) {
      currentServoAngle += SERVO_STEP;

      if (currentServoAngle > targetServoAngle)
        currentServoAngle = targetServoAngle;
    }

    else if (currentServoAngle > targetServoAngle) {
      currentServoAngle -= SERVO_STEP;

      if (currentServoAngle < targetServoAngle)
        currentServoAngle = targetServoAngle;
    }

    servo.write(currentServoAngle);
  }
}

//MOTOR SETTINGS
void setMotor(int forwardPin, int reversePin, int state) {
  if (state > 0) {
    digitalWrite(forwardPin, HIGH);
    digitalWrite(reversePin, LOW);
  } else if (state < 0) {
    digitalWrite(forwardPin, LOW);
    digitalWrite(reversePin, HIGH);
  } else {
    digitalWrite(forwardPin, LOW);
    digitalWrite(reversePin, LOW);
  }
}

void handleDrive() {
  setMotor(IN1, IN2, rightState);
  setMotor(IN3, IN4, leftState);
}

//SAW SETTINGS
void setup_saw() {
  sawEsc.attach(SAW_PIN, 1000, 2000);
  sawEsc.writeMicroseconds(SAW_IDLE_US);
}

void handleSaw() {
  if (sawState == 1 && prevSawState == 0) {
    sawBoostStartMillis = currentMillis;
  }
  prevSawState = sawState;

  if (sawState == 1) {
    if (currentMillis - sawBoostStartMillis <= SAW_BOOST_MS) {
      sawEsc.writeMicroseconds(SAW_BOOST_US);
    } else {
      sawEsc.writeMicroseconds(SAW_CRUISE_US);
    }
  } else {
    sawEsc.writeMicroseconds(SAW_IDLE_US);
  }
}

//COMMUNICATION SETTINGS
void setup_communication(){

}
void readBluetooth() {
  while (SerialBT.available()) {
    char c = SerialBT.read();
    
    //left, right, servo, saw
    if (c == '\n') {
      int firstComma = receivedData.indexOf(',');
      int secondComma = receivedData.indexOf(',', firstComma + 1);
      int thirdComma = receivedData.indexOf(',', secondComma + 1);

      if (firstComma != -1 && secondComma != -1 && thirdComma != -1) {
        leftState = receivedData.substring(0, firstComma).toInt();

        rightState = receivedData.substring(
          firstComma + 1, secondComma
        ).toInt();

        flipperState = receivedData.substring(
          secondComma + 1, thirdComma
        ).toInt();
        sawState = receivedData.substring(
          thirdComma+1
        ).toInt();
      }

      receivedData = "";
    }
    else if (receivedData.length() < 40) {
      receivedData += c;
    }
  }
}

void readRadio(){

}
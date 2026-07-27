/*
  ================================================================================
  VOICE & MANUAL CONTROLLED ROBOT CAR - ARDUINO UNO / NANO
  MOTOR DRIVER: Arduino L293D Motor Driver Shield (v1 / AFMotor Library)
  ================================================================================
  
  REQUIRED LIBRARY:
  -----------------
  Install "Adafruit Motor Shield library" (AFMotor.h) in Arduino IDE:
  Sketch -> Include Library -> Manage Libraries -> Search "Adafruit Motor Shield" -> Install (v1 version / AFMotor)

  WIRING / PIN CONNECTIONS:
  -------------------------
  Bluetooth Module (HC-05 / HC-06):
    - HC-05 TX  --> Arduino Pin A0 (SoftwareSerial RX - Analog pin header on shield)
    - HC-05 RX  --> Arduino Pin A1 (SoftwareSerial TX - Analog pin header on shield)
    - HC-05 VCC --> 5V pin on Shield
    - HC-05 GND --> GND pin on Shield

  Motors:
    - Left Front Motor  --> M1 Terminal on Shield
    - Left Rear Motor   --> M2 Terminal on Shield (if 4-wheel drive)
    - Right Front Motor --> M3 Terminal on Shield
    - Right Rear Motor  --> M4 Terminal on Shield (if 4-wheel drive)

  Power Supply:
    - EXT_PWR terminal on Shield (+) and (-) --> 7.4V - 12V Battery Pack
    - Remove PWR Jumper if supplying power to Shield separately from Arduino

  COMMAND PROTOCOL (From Flutter App & Serial Bluetooth Terminal):
    1 or 'F' or '1' -> Forward
    2 or 'B' or '2' -> Backward
    3 or 'L' or '3' -> Turn Left
    4 or 'R' or '4' -> Turn Right
    5 or 'S' or '5' -> Stop
    Value > 20     -> Set Speed (21 to 255)
  ================================================================================
*/

#include <AFMotor.h>
#include <SoftwareSerial.h>

// Create SoftwareSerial for Bluetooth using Analog pins A0 and A1
// (Pins 3 to 12 are occupied by the L293D shield logic)
SoftwareSerial BT_Serial(A0, A1); // RX = A0, TX = A1

// Define Motors (Supports 2-motor or 4-motor chassis)
AF_DCMotor motor1(1); // Left Front Motor (M1)
AF_DCMotor motor2(2); // Left Rear Motor (M2)
AF_DCMotor motor3(3); // Right Front Motor (M3)
AF_DCMotor motor4(4); // Right Rear Motor (M4)

int bt_data = 0;        // Received byte/char from Bluetooth
int currentSpeed = 150;  // Default speed (0 to 255)

void setup() {
  // Initialize Serial Monitor and Bluetooth Serial
  Serial.begin(9600);
  BT_Serial.begin(9600);

  // Set initial speed for all motors
  setMotorSpeeds(currentSpeed);

  // Stop all motors at startup
  stopMotors();

  Serial.println("L293D Motor Shield Robot Car Ready. Waiting for Bluetooth commands...");
}

void loop() {
  // Check for incoming Bluetooth data
  if (BT_Serial.available() > 0) {
    bt_data = BT_Serial.read();
    Serial.print("Received Command: ");
    Serial.println(bt_data);

    // Speed Adjustment Check (Value > 20)
    if (bt_data > 20) {
      currentSpeed = bt_data;
      if (currentSpeed > 255) currentSpeed = 255;
      setMotorSpeeds(currentSpeed);
      Serial.print("Speed updated to: ");
      Serial.println(currentSpeed);
    }
    // Directional Commands
    else if (bt_data == 1 || bt_data == '1' || bt_data == 'F' || bt_data == 'f') {
      moveForward();
    }
    else if (bt_data == 2 || bt_data == '2' || bt_data == 'B' || bt_data == 'b') {
      moveBackward();
    }
    else if (bt_data == 3 || bt_data == '3' || bt_data == 'L' || bt_data == 'l') {
      turnLeft();
    }
    else if (bt_data == 4 || bt_data == '4' || bt_data == 'R' || bt_data == 'r') {
      turnRight();
    }
    else if (bt_data == 5 || bt_data == '5' || bt_data == 'S' || bt_data == 's') {
      stopMotors();
    }
  }

  delay(10);
}

// Set motor speeds helper function
void setMotorSpeeds(int speedVal) {
  motor1.setSpeed(speedVal);
  motor2.setSpeed(speedVal);
  motor3.setSpeed(speedVal);
  motor4.setSpeed(speedVal);
}

// Direction control functions using AFMotor API
void moveForward() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void moveBackward() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void turnLeft() {
  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void turnRight() {
  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void stopMotors() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

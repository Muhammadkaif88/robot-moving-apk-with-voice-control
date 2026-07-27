/*
  ================================================================================
  VOICE & MANUAL CONTROLLED ROBOT CAR - ARDUINO UNO / NANO
  MOTOR DRIVER: 2A Dual L298N Motor Driver Module with PWM Control
  ================================================================================
  
  WIRING / PIN CONNECTIONS:
  -------------------------
  Bluetooth Module (HC-05 / HC-06):
    - HC-05 TX  --> Arduino Pin D2 (SoftwareSerial RX)
    - HC-05 RX  --> Arduino Pin D3 (SoftwareSerial TX) [Use 1k/2k ohm resistor voltage divider if needed]
    - HC-05 VCC --> Arduino 5V
    - HC-05 GND --> Arduino GND

  L298N Motor Driver Module:
    - ENA  --> Arduino Pin D10 (PWM Speed Control Motor A / Left)
    - IN1  --> Arduino Pin D9  (Direction Motor A)
    - IN2  --> Arduino Pin D8  (Direction Motor A)
    - IN3  --> Arduino Pin D7  (Direction Motor B)
    - IN4  --> Arduino Pin D6  (Direction Motor B)
    - ENB  --> Arduino Pin D5  (PWM Speed Control Motor B / Right)
    - 12V  --> External Battery (+) [7.4V - 12V DC]
    - GND  --> External Battery (-) AND Arduino GND (COMMON GROUND IS MANDATORY)
    - 5V   --> Arduino 5V (if 5V jumper enabled on L298N)

  COMMAND PROTOCOL (From Flutter App & Serial Bluetooth Terminal):
    1 or 'F' or '1' -> Forward
    2 or 'B' or '2' -> Backward
    3 or 'L' or '3' -> Turn Left
    4 or 'R' or '4' -> Turn Right
    5 or 'S' or '5' -> Stop
    Value > 20     -> Set Speed (21 to 255)
  ================================================================================
*/

#include <SoftwareSerial.h>

// Create SoftwareSerial object for Bluetooth (RX=2, TX=3)
SoftwareSerial BT_Serial(2, 3);

// L298N Motor Driver Pins
#define ENA 10  // Enable A (PWM Speed)
#define IN1 9   // Motor Left direction 1
#define IN2 8   // Motor Left direction 2
#define IN3 7   // Motor Right direction 1
#define IN4 6   // Motor Right direction 2
#define ENB 5   // Enable B (PWM Speed)

int bt_data = 0;       // Data received from Bluetooth
int currentSpeed = 150; // Default motor speed (0 to 255)

void setup() {
  // Motor control pins as outputs
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  // Initialize Serial Monitor and Bluetooth Serial
  Serial.begin(9600);
  BT_Serial.begin(9600);

  // Initial state: Stop motors
  stopMotors();
  
  Serial.println("L298N Robot Car Ready. Waiting for Bluetooth commands...");
}

void loop() {
  // Check if data is available from Bluetooth
  if (BT_Serial.available() > 0) {
    bt_data = BT_Serial.read();
    Serial.print("Received Command: ");
    Serial.println(bt_data);

    // Speed Control Check (Value > 20)
    if (bt_data > 20) {
      currentSpeed = bt_data;
      if (currentSpeed > 255) currentSpeed = 255;
      Serial.print("Speed updated to: ");
      Serial.println(currentSpeed);
    }
    // Directional Commands (Supports raw bytes 1-5 and ASCII characters '1'-'5', 'F', 'B', 'L', 'R', 'S')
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

  // Update PWM output to motor enable pins continuously
  analogWrite(ENA, currentSpeed);
  analogWrite(ENB, currentSpeed);

  delay(10);
}

// Motor Motion Helper Functions
void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

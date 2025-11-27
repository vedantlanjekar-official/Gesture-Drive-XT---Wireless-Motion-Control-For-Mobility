/*
 * Gesture-Controlled Car - Receiver
 * Arduino Nano + NRF24L01 + L298N Motor Driver
 * 
 * Receives gesture commands via NRF24L01
 * Controls 4 DC motors using L298N motor driver
 */

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// NRF24L01 Pin Configuration
#define CE_PIN 9
#define CSN_PIN 10

// L298N Motor Driver Pin Configuration
// Motor A (Left Side)
#define MOTOR_A_IN1 2
#define MOTOR_A_IN2 3
#define MOTOR_A_ENA 5  // PWM pin

// Motor B (Right Side)
#define MOTOR_B_IN3 4
#define MOTOR_B_IN4 6
#define MOTOR_B_ENB 8  // PWM pin

// Motor Speed (PWM value: 0-255)
const int MOTOR_SPEED = 200;  // Adjust speed as needed (0-255)

// Command Definitions (must match transmitter)
enum Command {
  CMD_STOP = 0,
  CMD_FORWARD = 1,
  CMD_BACKWARD = 2,
  CMD_LEFT = 3,
  CMD_RIGHT = 4
};

// RF24 Radio Object
RF24 radio(CE_PIN, CSN_PIN);

// Radio Address (must match transmitter)
const byte address[6] = "00001";

// Command data structure (must match transmitter)
struct CommandData {
  byte command;
};

void setup() {
  // Initialize Serial for debugging (optional)
  Serial.begin(9600);
  
  // Configure motor control pins as outputs
  pinMode(MOTOR_A_IN1, OUTPUT);
  pinMode(MOTOR_A_IN2, OUTPUT);
  pinMode(MOTOR_A_ENA, OUTPUT);
  pinMode(MOTOR_B_IN3, OUTPUT);
  pinMode(MOTOR_B_IN4, OUTPUT);
  pinMode(MOTOR_B_ENB, OUTPUT);
  
  // Initialize all motors to stop
  stopMotors();
  
  // Initialize NRF24L01
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_MIN);  // Set power level (MIN, LOW, HIGH, MAX)
  radio.setDataRate(RF24_250KBPS); // Set data rate
  radio.startListening();  // Set as receiver
  
  Serial.println("Receiver initialized");
}

void loop() {
  // Check if data is available
  if (radio.available()) {
    CommandData cmdData;
    radio.read(&cmdData, sizeof(cmdData));
    
    // Execute command
    executeCommand(cmdData.command);
    
    // Optional: Print for debugging
    Serial.print("Received command: ");
    Serial.println(cmdData.command);
  }
  
  delay(10);  // Small delay for stability
}

/*
 * Executes motor control based on received command
 */
void executeCommand(byte command) {
  switch (command) {
    case CMD_FORWARD:
      moveForward();
      break;
      
    case CMD_BACKWARD:
      moveBackward();
      break;
      
    case CMD_LEFT:
      turnLeft();
      break;
      
    case CMD_RIGHT:
      turnRight();
      break;
      
    case CMD_STOP:
    default:
      stopMotors();
      break;
  }
}

/*
 * Motor Control Functions
 */

void moveForward() {
  // Left side forward
  digitalWrite(MOTOR_A_IN1, HIGH);
  digitalWrite(MOTOR_A_IN2, LOW);
  analogWrite(MOTOR_A_ENA, MOTOR_SPEED);
  
  // Right side forward
  digitalWrite(MOTOR_B_IN3, HIGH);
  digitalWrite(MOTOR_B_IN4, LOW);
  analogWrite(MOTOR_B_ENB, MOTOR_SPEED);
}

void moveBackward() {
  // Left side backward
  digitalWrite(MOTOR_A_IN1, LOW);
  digitalWrite(MOTOR_A_IN2, HIGH);
  analogWrite(MOTOR_A_ENA, MOTOR_SPEED);
  
  // Right side backward
  digitalWrite(MOTOR_B_IN3, LOW);
  digitalWrite(MOTOR_B_IN4, HIGH);
  analogWrite(MOTOR_B_ENB, MOTOR_SPEED);
}

void turnLeft() {
  // Left side backward
  digitalWrite(MOTOR_A_IN1, LOW);
  digitalWrite(MOTOR_A_IN2, HIGH);
  analogWrite(MOTOR_A_ENA, MOTOR_SPEED);
  
  // Right side forward
  digitalWrite(MOTOR_B_IN3, HIGH);
  digitalWrite(MOTOR_B_IN4, LOW);
  analogWrite(MOTOR_B_ENB, MOTOR_SPEED);
}

void turnRight() {
  // Left side forward
  digitalWrite(MOTOR_A_IN1, HIGH);
  digitalWrite(MOTOR_A_IN2, LOW);
  analogWrite(MOTOR_A_ENA, MOTOR_SPEED);
  
  // Right side backward
  digitalWrite(MOTOR_B_IN3, LOW);
  digitalWrite(MOTOR_B_IN4, HIGH);
  analogWrite(MOTOR_B_ENB, MOTOR_SPEED);
}

void stopMotors() {
  // Stop left side
  digitalWrite(MOTOR_A_IN1, LOW);
  digitalWrite(MOTOR_A_IN2, LOW);
  analogWrite(MOTOR_A_ENA, 0);
  
  // Stop right side
  digitalWrite(MOTOR_B_IN3, LOW);
  digitalWrite(MOTOR_B_IN4, LOW);
  analogWrite(MOTOR_B_ENB, 0);
}


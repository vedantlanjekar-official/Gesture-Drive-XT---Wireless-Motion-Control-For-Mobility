/*
 * Gesture-Controlled Car - Transmitter
 * Arduino Nano + ADXL335 + NRF24L01
 * 
 * Reads X/Y axis from ADXL335 accelerometer
 * Maps gestures to commands (FORWARD, BACKWARD, LEFT, RIGHT, STOP)
 * Transmits commands via NRF24L01
 */

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

// NRF24L01 Pin Configuration
#define CE_PIN 9
#define CSN_PIN 10

// ADXL335 Pin Configuration
#define X_AXIS_PIN A0
#define Y_AXIS_PIN A1

// Command Definitions
enum Command {
  CMD_STOP = 0,
  CMD_FORWARD = 1,
  CMD_BACKWARD = 2,
  CMD_LEFT = 3,
  CMD_RIGHT = 4
};

// Gesture Thresholds (fixed values, no calibration)
const int NEUTRAL_MIN = 480;  // Lower neutral zone boundary
const int NEUTRAL_MAX = 540;  // Upper neutral zone boundary
const int FORWARD_THRESHOLD = 600;   // Y-axis forward threshold
const int BACKWARD_THRESHOLD = 420;  // Y-axis backward threshold
const int LEFT_THRESHOLD = 420;      // X-axis left threshold
const int RIGHT_THRESHOLD = 600;     // X-axis right threshold

// RF24 Radio Object
RF24 radio(CE_PIN, CSN_PIN);

// Radio Address (must match receiver)
const byte address[6] = "00001";

// Command data structure
struct CommandData {
  byte command;
};

void setup() {
  // Initialize Serial for debugging (optional)
  Serial.begin(9600);
  
  // Initialize ADXL335 analog pins
  pinMode(X_AXIS_PIN, INPUT);
  pinMode(Y_AXIS_PIN, INPUT);
  
  // Initialize NRF24L01
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);  // Set power level (MIN, LOW, HIGH, MAX)
  radio.setDataRate(RF24_250KBPS); // Set data rate
  radio.stopListening();  // Set as transmitter
  
  Serial.println("Transmitter initialized");
}

void loop() {
  // Read accelerometer values
  int xValue = analogRead(X_AXIS_PIN);
  int yValue = analogRead(Y_AXIS_PIN);
  
  // Map accelerometer values to command
  CommandData cmdData;
  cmdData.command = mapGestureToCommand(xValue, yValue);
  
  // Transmit command
  radio.write(&cmdData, sizeof(cmdData));
  
  // Optional: Print for debugging
  Serial.print("X: ");
  Serial.print(xValue);
  Serial.print(" Y: ");
  Serial.print(yValue);
  Serial.print(" Command: ");
  Serial.println(cmdData.command);
  
  delay(50);  // Small delay for stability
}

/*
 * Maps X and Y accelerometer values to movement commands
 * Returns: Command enum value
 */
byte mapGestureToCommand(int xValue, int yValue) {
  // Check if within neutral zone
  if (xValue >= NEUTRAL_MIN && xValue <= NEUTRAL_MAX &&
      yValue >= NEUTRAL_MIN && yValue <= NEUTRAL_MAX) {
    return CMD_STOP;
  }
  
  // Check forward/backward (Y-axis)
  if (yValue > FORWARD_THRESHOLD) {
    return CMD_FORWARD;
  }
  if (yValue < BACKWARD_THRESHOLD) {
    return CMD_BACKWARD;
  }
  
  // Check left/right (X-axis)
  if (xValue < LEFT_THRESHOLD) {
    return CMD_LEFT;
  }
  if (xValue > RIGHT_THRESHOLD) {
    return CMD_RIGHT;
  }
  
  // Default to stop
  return CMD_STOP;
}


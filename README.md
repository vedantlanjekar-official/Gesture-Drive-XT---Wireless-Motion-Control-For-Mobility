# Gesture-Controlled Car Project

<img width="1024" height="1024" alt="Logo" src="https://github.com/user-attachments/assets/a9e94f28-cfe3-4671-a60a-88cefc56cdb4" />

A complete wireless gesture-controlled car system using Arduino Nano, ADXL335 accelerometer, NRF24L01 transceivers, and L298N motor driver. Control your car wirelessly by simply tilting the transmitter module in different directions.

## Table of Contents

- [Project Overview](#project-overview)
- [System Architecture](#system-architecture)
- [Hardware Components](#hardware-components)
- [System Requirements](#system-requirements)
- [Project Structure](#project-structure)
- [How It Works](#how-it-works)
- [Installation & Setup](#installation--setup)
- [Wiring Guide](#wiring-guide)
- [Configuration](#configuration)
- [Usage Instructions](#usage-instructions)
- [Troubleshooting](#troubleshooting)
- [Technical Specifications](#technical-specifications)
- [Safety Notes](#safety-notes)
- [Future Enhancements](#future-enhancements)

## Project Overview

This project implements a wireless gesture control system for a 4-wheeled car. The system consists of two main modules:

1. **Transmitter Module**: Reads gesture data from an ADXL335 accelerometer and wirelessly transmits movement commands
2. **Receiver Module**: Receives commands and controls 4 DC motors via an L298N motor driver

The system uses fixed threshold values for gesture detection, eliminating the need for calibration. Simply tilt the transmitter module to control the car's movement in real-time.

## System Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    TRANSMITTER MODULE                       │
│  ┌──────────┐      ┌──────────┐      ┌──────────────┐     │
│  │ ADXL335  │─────▶│  Arduino │─────▶│   NRF24L01   │     │
│  │Accelero- │      │   Nano   │      │  Transmitter │     │
│  │  meter   │      │          │      │              │     │
│  └──────────┘      └──────────┘      └──────────────┘     │
│       │                  │                    │            │
│    X/Y Axis          Processing          RF Transmission   │
│   Analog Read      Command Mapping      (2.4GHz)          │
└─────────────────────────────────────────────────────────────┘
                              │
                              │ Wireless Communication
                              │ (NRF24L01)
                              ▼
┌─────────────────────────────────────────────────────────────┐
│                    RECEIVER MODULE                          │
│  ┌──────────────┐      ┌──────────┐      ┌──────────┐    │
│  │   NRF24L01   │─────▶│  Arduino │─────▶│   L298N   │    │
│  │   Receiver   │      │   Nano   │      │   Motor   │    │
│  │              │      │          │      │  Driver   │    │
│  └──────────────┘      └──────────┘      └──────────┘    │
│       │                    │                    │          │
│   RF Reception      Command Processing    Motor Control    │
│   (2.4GHz)         Motor Logic Mapping    (4 DC Motors)    │
└─────────────────────────────────────────────────────────────┘
```

## Hardware Components

### Transmitter Module

| Component | Quantity | Description |
|-----------|----------|-------------|
| Arduino Nano | 1 | Microcontroller for processing accelerometer data |
| ADXL335 Accelerometer | 1 | 3-axis analog accelerometer for gesture detection |
| NRF24L01 Module | 1 | 2.4GHz wireless transceiver (transmitter mode) |
| Jumper Wires | ~10 | For connections |
| Breadboard (optional) | 1 | For prototyping |
| USB Cable | 1 | For programming and power |

### Receiver Module

| Component | Quantity | Description |
|-----------|----------|-------------|
| Arduino Nano | 1 | Microcontroller for motor control |
| NRF24L01 Module | 1 | 2.4GHz wireless transceiver (receiver mode) |
| L298N Motor Driver | 1 | Dual H-bridge motor driver module |
| DC Motors (12V) | 4 | Motors for car movement (2 per side) |
| Motor Wheels | 4 | Wheels attached to motors |
| External Power Supply | 1 | 7-12V DC power supply for motors |
| Jumper Wires | ~15 | For connections |
| Breadboard (optional) | 1 | For prototyping |
| USB Cable | 1 | For programming |

### Car Chassis

| Component | Quantity | Description |
|-----------|----------|-------------|
| Car Chassis Frame | 1 | Base frame for mounting components |
| Battery Holder | 1 | For receiver module power (optional) |
| Mounting Hardware | As needed | Screws, standoffs, etc. |

## System Requirements

### Software
- **Arduino IDE** (version 1.8.x or later)
- **RF24 Library** by TMRh20 (install via Library Manager)
- **SPI Library** (built-in with Arduino IDE)

### Hardware Requirements
- **Power Supply**: 
  - Transmitter: USB power or 5V via USB cable
  - Receiver: USB for Arduino + External 7-12V for motors
- **Operating Range**: Up to 100 meters (line of sight, depends on environment)
- **Operating Voltage**: 
  - Arduino Nano: 5V
  - NRF24L01: 3.3V (critical!)
  - Motors: 7-12V DC

## Project Structure

```
Gesture Drive/
│
├── README.md                 (This file - main project documentation)
│
├── transmitter/              (Transmitter module code and docs)
│   ├── main.ino             (Transmitter Arduino sketch)
│   └── README.md            (Transmitter-specific wiring and setup)
│
└── receiver/                 (Receiver module code and docs)
    ├── main.ino             (Receiver Arduino sketch)
    └── README.md            (Receiver-specific wiring and setup)
```

## How It Works

### Data Flow

1. **Gesture Detection (Transmitter)**
   - ADXL335 accelerometer continuously reads X and Y axis tilt values
   - Values range from 0-1023 (10-bit ADC on Arduino Nano)
   - Neutral position: ~512 (middle of range)

2. **Command Mapping (Transmitter)**
   - X and Y values are compared against fixed thresholds:
     - **FORWARD**: Y > 600 (tilt forward)
     - **BACKWARD**: Y < 420 (tilt backward)
     - **LEFT**: X < 420 (tilt left)
     - **RIGHT**: X > 600 (tilt right)
     - **STOP**: Both X and Y within 480-540 (neutral zone)
   - Command is encoded as a single byte (0-4)

3. **Wireless Transmission (Transmitter → Receiver)**
   - Command byte is packaged into a struct
   - NRF24L01 transmits at 2.4GHz using RF24 library
   - Transmission rate: ~50ms intervals
   - Radio address: "00001" (must match on both modules)

4. **Command Reception (Receiver)**
   - NRF24L01 receives command byte
   - Arduino processes the command

5. **Motor Control (Receiver)**
   - Command is mapped to L298N control signals:
     - **FORWARD**: Both sides forward (IN1/IN3 HIGH, IN2/IN4 LOW)
     - **BACKWARD**: Both sides backward (IN1/IN3 LOW, IN2/IN4 HIGH)
     - **LEFT**: Right forward, left backward (pivot left)
     - **RIGHT**: Left forward, right backward (pivot right)
     - **STOP**: All motors off (all IN pins LOW, ENA/ENB = 0)
   - PWM speed control via ENA/ENB pins (default: 200/255)

### Gesture Thresholds

The system uses fixed thresholds (no calibration needed):

| Gesture | Axis | Condition | Threshold Value |
|---------|------|-----------|-----------------|
| STOP | X & Y | Both within range | 480 - 540 |
| FORWARD | Y | Greater than | 600 |
| BACKWARD | Y | Less than | 420 |
| LEFT | X | Less than | 420 |
| RIGHT | X | Greater than | 600 |

**Note**: These values work for most cases. Adjust in code if your accelerometer readings differ.

## Installation & Setup

### Step 1: Install Arduino IDE

1. Download Arduino IDE from [arduino.cc](https://www.arduino.cc/en/software)
2. Install and launch Arduino IDE

### Step 2: Install Required Libraries

1. Open Arduino IDE
2. Go to **Tools → Manage Libraries**
3. Search for **"RF24"** by TMRh20
4. Click **Install**
5. **SPI** library is built-in (no installation needed)

### Step 3: Configure Arduino IDE for Nano

1. Go to **Tools → Board → Arduino Nano**
2. Select **Tools → Processor → ATmega328P** (or **ATmega328P (Old Bootloader)** if upload fails)
3. Select **Tools → Port → [Your COM Port]**

### Step 4: Upload Transmitter Code

1. Open `transmitter/main.ino` in Arduino IDE
2. Connect transmitter Arduino Nano via USB
3. Click **Upload** (or Ctrl+U)
4. Wait for "Done uploading" message
5. Keep USB connected for power (or use external 5V supply)

### Step 5: Upload Receiver Code

1. Open `receiver/main.ino` in Arduino IDE
2. Connect receiver Arduino Nano via USB
3. Click **Upload** (or Ctrl+U)
4. Wait for "Done uploading" message
5. Keep USB connected for Arduino power

### Step 6: Power Up Motors

1. Connect external 7-12V power supply to L298N VSS and GND
2. **Important**: Connect Arduino GND to L298N GND (common ground)
3. Remove L298N jumper if using external power supply

## Wiring Guide

### Quick Reference

**Transmitter:**
- ADXL335: VCC→5V, GND→GND, X→A0, Y→A1
- NRF24L01: VCC→3.3V, GND→GND, CE→9, CSN→10, SCK→13, MOSI→11, MISO→12

**Receiver:**
- NRF24L01: VCC→3.3V, GND→GND, CE→9, CSN→10, SCK→13, MOSI→11, MISO→12
- L298N: IN1→2, IN2→3, ENA→5, IN3→4, IN4→6, ENB→8, GND→GND
- Motors: Left motors to OUT1/OUT2, Right motors to OUT3/OUT4

For detailed wiring tables and diagrams, see:
- [Transmitter Wiring Guide](transmitter/README.md)
- [Receiver Wiring Guide](receiver/README.md)

## Configuration

### Adjusting Motor Speed

Edit `receiver/main.ino`:

```cpp
const int MOTOR_SPEED = 200;  // Change this value (0-255)
```

- **Lower values** (100-150): Slower, more controlled movement
- **Higher values** (200-255): Faster, more responsive movement
- **0**: Motors stopped

### Adjusting Gesture Thresholds

Edit `transmitter/main.ino`:

```cpp
const int NEUTRAL_MIN = 480;
const int NEUTRAL_MAX = 540;
const int FORWARD_THRESHOLD = 600;
const int BACKWARD_THRESHOLD = 420;
const int LEFT_THRESHOLD = 420;
const int RIGHT_THRESHOLD = 600;
```

**How to calibrate:**
1. Upload transmitter code
2. Open Serial Monitor (9600 baud)
3. Hold accelerometer in neutral position
4. Note X and Y values
5. Adjust thresholds based on your readings

### Changing Radio Address

Edit both `transmitter/main.ino` and `receiver/main.ino`:

```cpp
const byte address[6] = "00001";  // Change to match on both modules
```

**Important**: Transmitter and receiver must use the same address!

### Adjusting Transmission Rate

Edit `transmitter/main.ino`:

```cpp
delay(50);  // Change delay value (milliseconds)
```

- **Lower values** (20-30ms): Faster response, more data transmission
- **Higher values** (100-200ms): Slower response, less power consumption

## Usage Instructions

### Basic Operation

1. **Power On Transmitter**
   - Connect USB cable to transmitter Arduino Nano
   - LED on NRF24L01 should indicate power (if present)
   - Open Serial Monitor to see accelerometer values (optional)

2. **Power On Receiver**
   - Connect USB cable to receiver Arduino Nano
   - Connect external power supply to L298N (7-12V)
   - Ensure common ground between Arduino and L298N

3. **Control the Car**
   - **Forward**: Tilt transmitter forward (away from you)
   - **Backward**: Tilt transmitter backward (toward you)
   - **Left**: Tilt transmitter left
   - **Right**: Tilt transmitter right
   - **Stop**: Keep transmitter level (horizontal)

### Testing

1. **Test Transmitter**
   - Open Serial Monitor (9600 baud) on transmitter Arduino
   - Tilt accelerometer in different directions
   - Verify commands are being generated (0=STOP, 1=FORWARD, etc.)

2. **Test Receiver**
   - Open Serial Monitor (9600 baud) on receiver Arduino
   - Verify commands are being received
   - Check motor movement matches commands

3. **Test Motors Individually**
   - Temporarily modify code to test each motor separately
   - Verify correct motor direction (swap wires if needed)

## Troubleshooting

### Transmitter Issues

**Problem: No data transmission**
- ✅ Check NRF24L01 is powered with **3.3V** (not 5V!)
- ✅ Verify CE (pin 9) and CSN (pin 10) connections
- ✅ Check SPI pins (11, 12, 13) are connected correctly
- ✅ Ensure radio address matches receiver

**Problem: Wrong gestures detected**
- ✅ Open Serial Monitor to see actual accelerometer values
- ✅ Adjust threshold values in code based on readings
- ✅ Check ADXL335 connections (X→A0, Y→A1)

**Problem: Arduino not uploading**
- ✅ Select correct board (Arduino Nano)
- ✅ Select correct processor (ATmega328P or Old Bootloader)
- ✅ Check USB cable and COM port
- ✅ Try pressing reset button during upload

### Receiver Issues

**Problem: Motors not moving**
- ✅ Check external power supply is connected to L298N VSS
- ✅ Verify common ground (Arduino GND ↔ L298N GND)
- ✅ Check motor connections to OUT1-OUT4
- ✅ Verify IN1-IN4 and ENA/ENB pins are connected correctly
- ✅ Test motors directly with power supply (bypass L298N)

**Problem: Motors run in wrong direction**
- ✅ Swap motor wires on OUT1/OUT2 (left side)
- ✅ Swap motor wires on OUT3/OUT4 (right side)
- ✅ Or swap IN1/IN2 or IN3/IN4 in code

**Problem: NRF24L01 not receiving**
- ✅ Check NRF24L01 is powered with **3.3V** (not 5V!)
- ✅ Verify radio address matches transmitter
- ✅ Check CE (pin 9) and CSN (pin 10) connections
- ✅ Ensure transmitter is powered and transmitting

**Problem: L298N overheating**
- ✅ Use appropriate power supply voltage (7-12V, not higher)
- ✅ Check motor current ratings (should be < 2A per channel)
- ✅ Add heat sink to L298N if needed
- ✅ Ensure proper ventilation

### Communication Issues

**Problem: No communication between modules**
- ✅ Verify both modules use same radio address ("00001")
- ✅ Check both NRF24L01 modules are powered with 3.3V
- ✅ Ensure modules are within range (start close, then test distance)
- ✅ Check for interference (other 2.4GHz devices)
- ✅ Verify antenna connections on NRF24L01 modules

**Problem: Intermittent communication**
- ✅ Check power supply stability (use capacitors if needed)
- ✅ Reduce transmission distance
- ✅ Check for physical obstructions
- ✅ Verify antenna orientation

## Technical Specifications

### Arduino Nano
- **Microcontroller**: ATmega328P
- **Operating Voltage**: 5V
- **Input Voltage**: 7-12V (via VIN) or 5V (via USB)
- **Digital I/O Pins**: 14 (6 PWM)
- **Analog Input Pins**: 8 (10-bit ADC)
- **Clock Speed**: 16 MHz

### ADXL335 Accelerometer
- **Type**: 3-axis analog accelerometer
- **Range**: ±3g
- **Output**: Analog voltage (0-3V)
- **Sensitivity**: ~300mV/g
- **Power**: 3.3V or 5V (5V used in this project)

### NRF24L01 Module
- **Frequency**: 2.4GHz ISM band
- **Range**: Up to 100m (line of sight)
- **Data Rate**: 250kbps, 1Mbps, or 2Mbps (250kbps used)
- **Power**: 3.3V (critical - do not use 5V!)
- **Current**: ~12mA (transmit), ~13.5mA (receive)
- **Protocol**: SPI

### L298N Motor Driver
- **Driver IC**: L298N dual H-bridge
- **Motor Voltage**: 5-35V (7-12V recommended)
- **Logic Voltage**: 5V
- **Max Current**: 2A per channel (4A peak)
- **Control**: TTL compatible
- **Channels**: 2 (can drive 2 motors or 4 motors in parallel pairs)

### DC Motors
- **Voltage**: 6-12V (match power supply)
- **Current**: < 2A per motor (check L298N limits)
- **Type**: Brushed DC motors
- **Connection**: Parallel connection for 2 motors per side

## Safety Notes

### Electrical Safety
- ⚠️ **Never power NRF24L01 with 5V** - it requires 3.3V only!
- ⚠️ Always use external power supply for motors (not Arduino 5V)
- ⚠️ Ensure proper common ground between all components
- ⚠️ Disconnect power before making wiring changes
- ⚠️ Check polarity when connecting power supplies
- ⚠️ Use appropriate fuse or current limiting for motor power supply

### Mechanical Safety
- ⚠️ Secure all components properly to prevent short circuits
- ⚠️ Ensure motors are properly mounted and won't come loose
- ⚠️ Test in safe area away from obstacles
- ⚠️ Keep hands away from moving parts during operation

### Operational Safety
- ⚠️ Start with low motor speeds for initial testing
- ⚠️ Test communication range in controlled environment
- ⚠️ Monitor L298N temperature during extended use
- ⚠️ Stop operation if components become hot

## Future Enhancements

Potential improvements for advanced users:

1. **Battery Power**
   - Add rechargeable battery packs for both modules
   - Implement low battery detection

2. **Speed Control**
   - Variable speed based on tilt angle (not just on/off)
   - Smooth acceleration/deceleration

3. **Additional Features**
   - LED indicators for status
   - Buzzer for alerts
   - OLED display for debugging

4. **Advanced Control**
   - PID control for smoother movement
   - Obstacle avoidance sensors
   - Multiple car support (different addresses)

5. **Calibration Mode**
   - Automatic threshold calibration
   - Save calibration to EEPROM

6. **Range Extension**
   - External antennas for NRF24L01
   - Higher power modules (NRF24L01+PA+LNA)

## License

This project is provided as-is for educational and personal use.

## Contributing

Feel free to modify and improve this project. If you make significant improvements, consider sharing your enhancements!

## Support

For detailed module-specific information, refer to:
- [Transmitter Module Documentation](transmitter/README.md)
- [Receiver Module Documentation](receiver/README.md)

For Arduino and library documentation:
- [Arduino Reference](https://www.arduino.cc/reference/en/)
- [RF24 Library Documentation](https://github.com/nRF24/RF24)

---

**Happy Building! 🚗**


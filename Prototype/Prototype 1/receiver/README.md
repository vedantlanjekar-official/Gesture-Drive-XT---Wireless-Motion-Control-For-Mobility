# Gesture-Controlled Car - Receiver Module

## Overview
This module receives gesture commands via NRF24L01 and controls 4 DC motors using an L298N motor driver.

## Hardware Components
- Arduino Nano
- NRF24L01 Wireless Transceiver Module
- L298N Motor Driver Module
- 4x DC Motors (2 per side)
- External Power Supply (for motors, 7-12V recommended)

## Wiring Connections

### NRF24L01 → Arduino Nano

| NRF24L01 Pin | Arduino Nano Pin | Description |
|--------------|------------------|-------------|
| VCC          | 3.3V             | Power supply (3.3V required!) |
| GND          | GND              | Ground |
| CE           | 9                | Chip Enable |
| CSN          | 10               | Chip Select Not |
| SCK          | 13               | SPI Clock |
| MOSI         | 11               | SPI Master Out Slave In |
| MISO         | 12               | SPI Master In Slave Out |

**Important:** NRF24L01 requires 3.3V power supply. Use a voltage regulator or 3.3V pin on Arduino Nano.

### L298N → Arduino Nano

| L298N Pin | Arduino Nano Pin | Description |
|-----------|------------------|-------------|
| IN1       | 2                | Motor A direction control 1 |
| IN2       | 3                | Motor A direction control 2 |
| ENA       | 5                | Motor A speed control (PWM) |
| IN3       | 4                | Motor B direction control 1 |
| IN4       | 6                | Motor B direction control 2 |
| ENB       | 8                | Motor B speed control (PWM) |
| VCC       | 5V               | Logic power (optional, L298N can use motor supply) |
| GND       | GND              | Ground (common with Arduino) |

### L298N → Motors

| L298N Terminal | Motor Connection | Description |
|----------------|-------------------|-------------|
| OUT1           | Left Motor 1 (+)  | Left side motor terminal 1 |
| OUT2           | Left Motor 1 (-)  | Left side motor terminal 2 |
| OUT3           | Right Motor 1 (+) | Right side motor terminal 1 |
| OUT4           | Right Motor 1 (-) | Right side motor terminal 2 |

**Note:** For 4 motors (2 per side), connect motors in parallel:
- Left Motor 1 and Left Motor 2: Connect both to OUT1 and OUT2
- Right Motor 1 and Right Motor 2: Connect both to OUT3 and OUT4

### L298N Power Supply

| L298N Pin | Connection | Description |
|-----------|------------|-------------|
| VSS       | External 7-12V | Motor power supply (positive) |
| GND       | External GND | Motor power supply ground (common with Arduino GND) |

**Important:** 
- Use external power supply (7-12V) for motors, not Arduino 5V
- Connect Arduino GND to L298N GND (common ground)
- Remove jumper on L298N if using external power supply

## Circuit Diagram (ASCII)

```
                    Arduino Nano
                    ┌─────────────┐
                    │             │
     NRF24L01       │             │
    ┌────────┐      │             │
    │ VCC    │──────┤ 3.3V        │
    │ GND    │──────┤ GND         │
    │ CE     │──────┤ D9          │
    │ CSN    │──────┤ D10         │
    │ SCK    │──────┤ D13         │
    │ MOSI   │──────┤ D11         │
    │ MISO   │──────┤ D12         │
    └────────┘      │             │
                    │             │
     L298N          │             │
    ┌────────┐      │             │
    │ IN1    │──────┤ D2          │
    │ IN2    │──────┤ D3          │
    │ ENA    │──────┤ D5 (PWM)    │
    │ IN3    │──────┤ D4          │
    │ IN4    │──────┤ D6          │
    │ ENB    │──────┤ D8 (PWM)    │
    │ GND    │──────┤ GND         │
    │        │      │             │
    │ OUT1   │──────┤ Left Motor 1+ │
    │ OUT2   │──────┤ Left Motor 1- │
    │        │      │ (Left Motor 2 parallel) │
    │ OUT3   │──────┤ Right Motor 1+ │
    │ OUT4   │──────┤ Right Motor 1- │
    │        │      │ (Right Motor 2 parallel) │
    │ VSS    │──────┤ External 7-12V │
    │ GND    │──────┤ External GND │
    └────────┘      └─────────────┘
```

## How It Works

### Data Flow
1. **NRF24L01 Reception**: Receives command byte from transmitter
2. **Command Processing**: Interprets command (FORWARD, BACKWARD, LEFT, RIGHT, STOP)
3. **L298N Motor Control**: 
   - **FORWARD**: Both motor sides rotate forward
   - **BACKWARD**: Both motor sides rotate backward
   - **LEFT**: Right side forward, left side backward (pivot left)
   - **RIGHT**: Left side forward, right side backward (pivot right)
   - **STOP**: All motors stop

### Motor Control Logic

**Motor A (Left Side):**
- Forward: IN1=HIGH, IN2=LOW, ENA=PWM speed
- Backward: IN1=LOW, IN2=HIGH, ENA=PWM speed
- Stop: IN1=LOW, IN2=LOW, ENA=0

**Motor B (Right Side):**
- Forward: IN3=HIGH, IN4=LOW, ENB=PWM speed
- Backward: IN3=LOW, IN4=HIGH, ENB=PWM speed
- Stop: IN3=LOW, IN4=LOW, ENB=0

**Speed Control:**
- PWM value set to 200 (0-255 range)
- Adjust `MOTOR_SPEED` constant in code to change speed

## Dependencies

### Required Libraries
Install via Arduino IDE Library Manager:

1. **RF24** by TMRh20
   - Tools → Manage Libraries → Search "RF24" → Install

2. **SPI** (Built-in)
   - Already included with Arduino IDE

## Upload Instructions

1. Connect Arduino Nano via USB
2. Select board: **Tools → Board → Arduino Nano**
3. Select processor: **Tools → Processor → ATmega328P (Old Bootloader)** or **ATmega328P** (depending on your Nano)
4. Select port: **Tools → Port → [Your COM Port]**
5. Click Upload

## Testing

1. Power on the receiver module
2. Ensure transmitter is powered and sending commands
3. Open Serial Monitor (9600 baud) to see received commands
4. Test each movement direction:
   - Tilt transmitter forward → car moves forward
   - Tilt backward → car moves backward
   - Tilt left → car turns left
   - Tilt right → car turns right
   - Keep level → car stops

## Troubleshooting

- **Motors not moving**: 
  - Check external power supply connection to L298N VSS
  - Verify common ground between Arduino and L298N
  - Check motor connections to OUT1-OUT4
  
- **Motors run in wrong direction**: 
  - Swap motor wires on OUT1/OUT2 or OUT3/OUT4
  
- **NRF24L01 not receiving**: 
  - Ensure 3.3V power supply (not 5V)
  - Check CE and CSN pin connections
  - Verify transmitter and receiver use same address
  
- **Motors too fast/slow**: 
  - Adjust `MOTOR_SPEED` value in code (0-255)
  
- **L298N overheating**: 
  - Use appropriate power supply voltage (7-12V)
  - Ensure proper heat sinking if needed
  - Check motor current ratings

## Safety Notes

- Always use external power supply for motors (do not power from Arduino)
- Ensure proper common ground between all components
- Check motor current ratings match L298N specifications
- Disconnect power when making wiring changes


# Gesture-Controlled Car - Transmitter Module

## Overview
This module reads gesture data from an ADXL335 accelerometer and transmits movement commands via NRF24L01 to the receiver module.

## Hardware Components
- Arduino Nano
- ADXL335 3-Axis Accelerometer
- NRF24L01 Wireless Transceiver Module

## Wiring Connections

### ADXL335 → Arduino Nano

| ADXL335 Pin | Arduino Nano Pin | Description |
|-------------|------------------|-------------|
| VCC         | 5V               | Power supply |
| GND         | GND              | Ground |
| X_OUT       | A0               | X-axis analog output |
| Y_OUT       | A1               | Y-axis analog output |
| Z_OUT       | (Not used)       | Z-axis (unused) |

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

## Circuit Diagram (ASCII)

```
                    Arduino Nano
                    ┌─────────────┐
                    │             │
     ADXL335        │             │
    ┌────────┐      │             │
    │ VCC    │──────┤ 5V          │
    │ GND    │──────┤ GND         │
    │ X_OUT  │──────┤ A0          │
    │ Y_OUT  │──────┤ A1          │
    └────────┘      │             │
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
                    └─────────────┘
```

## How It Works

### Data Flow
1. **ADXL335 Accelerometer**: Reads X and Y axis tilt values (analog 0-1023)
2. **Gesture Mapping**: Converts accelerometer values to 5 commands:
   - **FORWARD**: Y-axis > 600 (tilt forward)
   - **BACKWARD**: Y-axis < 420 (tilt backward)
   - **LEFT**: X-axis < 420 (tilt left)
   - **RIGHT**: X-axis > 600 (tilt right)
   - **STOP**: Values within neutral zone (480-540)
3. **NRF24L01 Transmission**: Sends command byte wirelessly to receiver

### Command Thresholds
- Neutral Zone: 480-540 (both X and Y)
- Forward Threshold: Y > 600
- Backward Threshold: Y < 420
- Left Threshold: X < 420
- Right Threshold: X > 600

These are fixed thresholds - no calibration required. Adjust values in code if needed.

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

1. Open Serial Monitor (9600 baud) to see accelerometer values and commands
2. Tilt the ADXL335 module in different directions
3. Verify commands are being transmitted (check Serial output)

## Troubleshooting

- **NRF24L01 not working**: Ensure 3.3V power supply (not 5V)
- **No data transmission**: Check CE and CSN pin connections
- **Wrong commands**: Adjust threshold values in code if gestures are not detected correctly
- **SPI errors**: Verify all SPI pins (11, 12, 13) are connected correctly


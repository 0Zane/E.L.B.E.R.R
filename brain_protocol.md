# Brain Protocol

A 4-byte protocol used for communication between the ESP32, STM32, and Raspberry Pi.

## Packet format

| Position | Name | Description |
|:---------|:-----|:------------|
| 1 | Starting byte | Identifies the transmitting device |
| 2 | Command byte | Identifies the command or data type |
| 3 | Value byte | Contains a value or command parameter |
| 4 | Verification byte | Contains the checksum |

```text
| 0xAA | 0xBB | 0xCC | 0xDD |
|------|------|------|------|
| Start| Command | Value | Checksum |
```

## Starting bytes

| Value | Transmitter |
|:-----:|:------------|
| `0x16` | ESP32 |
| `0x15` | STM32 |
| `0x14` | Raspberry Pi |

## Commands and values

### `0x00` - Status code

| Command | Value | Meaning |
|:-------:|:-----:|:--------|
| `0x00` | `0x00` | Initialized |
| `0x00` | `0x01` | OK |
| `0x00` | `0x02` | SPI error |
| `0x00` | `0x03` | I2C error |
| `0x00` | `0x04` | Internal error |
| `0x00` | `0x05` | Invalid command |
| `0x00` | `0x42` | Unknown error |

### `0x01` - Temperature

| Command | Value | Meaning |
|:-------:|:-----:|:--------|
| `0x01` | `0x{value}` | Temperature value |

### `0x02` - Skull state

| Command | Value | Meaning |
|:-------:|:-----:|:--------|
| `0x02` | `0x00` | Can't be found |
| `0x02` | `0x01` | Closed |
| `0x02` | `0x02` | Not fixed |
| `0x02` | `0x03` | Opened |

### `0x03` - Surrounding Wi-Fi AP

| Command | Value | Meaning |
|:-------:|:-----:|:--------|
| `0x03` | `0x{value}` | Wi-Fi access-point value |

### `0x04` - Servo control

| Command | Value | Action |
|:-------:|:-----:|:-------|
| `0x04` | `0x00` | No action |
| `0x04` | `0x01` | Talk |
| `0x04` | `0x02` | Scream |
| `0x04` | `0x03` | Close eyes |
| `0x04` | `0x04` | Open eyes |

### `0x05` - Diagnosis request

| Command | Value | Meaning |
|:-------:|:-----:|:--------|
| `0x05` | `-` | Request diagnosis |

## Verification byte

The verification byte is the 8-bit checksum of the first three bytes. The receiver calculates the same sum and accepts the packet only if it matches the verification byte.

The checksum is the sum of the three bytes, expressed in hexadecimal.

### Example: ESP32 temperature packet

An ESP32 sends a temperature of `20 °C`:

```text
0x16  0x01  0x20  0x37
 ^     ^     ^     ^
 |     |     |     +-- Checksum
 |     |     +-------- Temperature: 32 decimal / 20 hexadecimal
 |     +-------------- Command: temperature
 +-------------------- ESP32 starting byte
```

Calculation:

```text
0x16 + 0x01 + 0x20
  22 +    1 +   32 = 55 decimal = 0x37 hexadecimal
```

## Test bytes

```text
0x42  0x42  0x42  0x42
```
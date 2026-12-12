#pragma once

#include "Arduino.h"

#define UART_BAUDRATE 9600
#define UART_RP_BAUDRATE 115200
#define STARTING_BYTE 0x16
#define I2C_CLOCK_RATE 400000L

#define UART_TIMEOUT 50

enum commandsbytes {
    STATUS_BYTE = 0x00,
    TEMPERATURE_BYTE = 0x01,
    SKULL_STATE_BYTE = 0x02,
    AP_COUNT_BYTE = 0x03,
    SERVO_CONTROL_BYTE = 0x04,
    DIAGNOSIS_REQ_BYTE = 0x05,
    CPU_MODEL_BYTE
};

enum ErrorType {

    SPI_ERROR = 0x02,
    I2C_ERROR = 0x03,
    INTERNAL_ERROR = 0x04,
    COMMAND_ERROR = 0x05,
    UNKNOWN_ERROR = 0x42
};


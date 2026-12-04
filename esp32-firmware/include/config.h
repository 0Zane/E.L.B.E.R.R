#pragma once

#include "Arduino.h"

#define UART_BAUDRATE 9600
#define UART2_BAUDRATE 115200
#define STARTING_BYTE 0x16
#define SPI_CLOCK_RATE 400000L

#define UART_TIMEOUT 50

enum commandsbytes {
    STATUS_BYTE = 0x00,
    TEMPERATURE_BYTE = 0x01,
    SKULL_STATE_BYTE = 0x02,
    AP_NUMBER_BYTE = 0x03,
    SERVO_CONTROL_BYTE = 0x04
};


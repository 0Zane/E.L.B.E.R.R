#include <Arduino.h>
#include <HardwareSerial.h>
#include <math.h>
#include <WiFi.h>

#include "pins.h"
#include "temperature.h"
#include "body.h"
#include "wififeatures.h"
#include "config.h"

HardwareSerial rp5Serial(2);
uint8_t init_message[4] = {0x16, 0x00, 0x00, 0x22};

void uartBegin() {
    rp5Serial.begin(UART2_BAUDRATE, SERIAL_8N1, UART1_RX_PIN, UART1_TX_PIN);
    rp5Serial.setTimeout(UART_TIMEOUT);
}

void sendInit() {
    rp5Serial.write(init_message, 4);
}


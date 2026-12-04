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

static uint8_t testBuffer[4];
uint8_t testByte[4] = {0x42, 0x42, 0x42, 0x42};

uint8_t calculateLastByte(uint8_t buffer[4]){
    return buffer[0] + buffer[1] + buffer[2]; //Sum of 3 first bytes
}

void uartBegin() {
    rp5Serial.begin(UART2_BAUDRATE, SERIAL_8N1, UART1_RX_PIN, UART1_TX_PIN);
    rp5Serial.setTimeout(UART_TIMEOUT);
}

void sendInit() {
    uint8_t buffer[4] = {STARTING_BYTE, STATUS_BYTE, 0x00, 0x00};
    buffer[3] = calculateLastByte(buffer);
    rp5Serial.write(buffer, 4);
    
}

void sendTemperature() {
    uint8_t buffer[4] = {STARTING_BYTE, TEMPERATURE_BYTE, (uint8_t)readTemperature(), 0x00};
    buffer[3] = calculateLastByte(buffer);
    rp5Serial.write(buffer, 4);
}

void sendSkullState() {
    uint8_t buffer[4] = {STARTING_BYTE, SKULL_STATE_BYTE, skullstate(), 0x00};
    buffer[3] = calculateLastByte(buffer);
    rp5Serial.write(buffer, 4);
}

void sendCountWiFi() {
    uint8_t buffer[4] = {STARTING_BYTE, AP_COUNT_BYTE, countAPs(), 0x00};
    buffer[3] = calculateLastByte(buffer);
    rp5Serial.write(buffer, 4);
}

void sendDiagnosis(){

    //SEND CHIP MODEL
    
    //SEND MEMORY DIAGNOSIS

    //SEND SENSOR DATA

}

void sendError(ErrorType error){
    uint8_t buffer[] =  {STARTING_BYTE, STATUS_BYTE, error, 0x00};
    buffer[3] = calculateLastByte(buffer);
    rp5Serial.write(buffer, 4);
}

bool checkLastByte(uint8_t buffer[4]){
    return (calculateLastByte(buffer) == buffer[3]);
}
void handleCommands(){
    if (rp5Serial.available()) {

        uint8_t buffer_rx[4];
        rp5Serial.readBytes(buffer_rx, 4);
        
        if (buffer_rx[0] != 0x16 || !checkLastByte(buffer_rx)) { //verifying Starting byte and verification byte
            sendError(ErrorType::COMMAND_ERROR);
        }

        switch (buffer_rx[1])
        {

        case 0x42: //Test byte
            rp5Serial.write(testByte, 4);
            break;

        case DIAGNOSIS_REQ_BYTE:
            sendTemperature();
            sendSkullState();
            break;
        
        default:
            break;

        }

    }
}

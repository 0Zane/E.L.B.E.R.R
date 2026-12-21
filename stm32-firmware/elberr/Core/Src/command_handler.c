#include "main.h"
#include "command_handler.h"
#include "servo.h"
#include <stdbool.h>

uint8_t calculateLastByte(uint8_t buffer[4]){
    return buffer[0] + buffer[1] + buffer[2]; //Sum of 3 first bytes
}


bool checkLastByte(uint8_t buffer[4]){
    return (calculateLastByte(buffer) == buffer[3]);
}

void handle_command(uint8_t buffer[4]){
    if (buffer[0] == 0x14 && checkLastByte(buffer)){ //if buffer is from RPI and is verified by checksum
        
        
        if (buffer[1] == 0x04){ //Servo control
            switch (buffer[2])
            {
            case 0x01: //talk
                HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
                AnimateJaw(20);
                AnimateJaw(0);
                HAL_Delay(200);
                AnimateJaw(30);
                
                //send_message(ok_buffer);
                break;
            
            case 0x02:
                AnimateJaw(80);
                HAL_Delay(600);
                AnimateJaw(0);
                break;

            case 0x03:
                //close eyes
                CloseEyes();
                break;
            
            case 0x04:
                //open eyes
                OpenEyes();
                break;

            default:
                break;
            }
        }

    }
}
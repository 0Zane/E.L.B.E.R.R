/*
 * uart.c
 *
 *  Created on: Nov 27, 2026
 *      Author: Zane
 */

#include "uart.h"

char tx_boot_message[] = "STM_INIT";


void send_boot_message(){
	HAL_UART_Transmit(&huart1, (uint8_t*)tx_boot_message, sizeof(tx_boot_message), HAL_MAX_DELAY);
	HAL_UART_Transmit(&huart1, (uint8_t*)tx_boot_message, sizeof(tx_boot_message), HAL_MAX_DELAY);
}

void send_message(uint8_t* message){
	HAL_UART_Transmit(&huart2, message, sizeof(message), HAL_MAX_DELAY);

}

/*
void read_mmessage(){

//READING UART AND TRANSMITTING
HAL_UART_Receive_IT(&huart2, (uint8_t*)rx_data, sizeof(rx_data));
HAL_UART_Transmit(&huart2, (uint8_t*)tx_data, sizeof(tx_data), HAL_MAX_DELAY);
}
*/




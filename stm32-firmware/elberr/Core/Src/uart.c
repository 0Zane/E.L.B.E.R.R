/*
 * uart.c
 *
 *  Created on: Nov 27, 2026
 *      Author: Zane
 */

#include "uart.h"
#include <stdio.h>

char tx_boot_message[] = "STM_INIT";
uint8_t ok_buffer[4] = {0x00, 0x01, 0x00, 0x00};

UartRxResult uart_receive_and_print(void){
	UartRxResult result = {0};
	result.status = HAL_UART_Receive(&huart1, result.buffer, sizeof(result.buffer), 10);

	if (result.status == HAL_OK){
		printf("RX:");
		for (uint32_t i = 0; i < sizeof(result.buffer); i++){
			printf(" %02X", (unsigned int)result.buffer[i]);
		}
		printf("\r\n");
	} else if (result.status != HAL_TIMEOUT){
		printf("UART receive failed: %d\r\n", (int)result.status);
	}

	return result;
}


void send_boot_message(){
	HAL_UART_Transmit(&huart1, (uint8_t*)tx_boot_message, sizeof(tx_boot_message), HAL_MAX_DELAY);
	HAL_UART_Transmit(&huart1, (uint8_t*)tx_boot_message, sizeof(tx_boot_message), HAL_MAX_DELAY);
}

void send_message(uint8_t* message){
	HAL_UART_Transmit(&huart1, message, sizeof(message), HAL_MAX_DELAY);

}

void send_test(){
	uint8_t test_buffer[4] = {0x42, 0x42, 0x42, 0x42};
	HAL_UART_Transmit(&huart1, test_buffer, 4, HAL_MAX_DELAY);
}

/*
void read_mmessage(){

//READING UART AND TRANSMITTING
HAL_UART_Receive_IT(&huart2, (uint8_t*)rx_data, sizeof(rx_data));
HAL_UART_Transmit(&huart2, (uint8_t*)tx_data, sizeof(tx_data), HAL_MAX_DELAY);
}
*/




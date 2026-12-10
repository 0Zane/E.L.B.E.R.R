/*
 * uart.h
 *
 *  Created on: Nov 27, 2026
 *      Author: Zane
 */

#ifndef INC_UART_H_
#define INC_UART_H_

#include "main.h"

#define UART_RX_BUFFER_SIZE 4U

typedef struct {
	uint8_t buffer[UART_RX_BUFFER_SIZE];
	HAL_StatusTypeDef status;
} UartRxResult;

extern uint8_t ok_buffer[4];

void send_boot_message();
void send_message(uint8_t* message);
void send_test();
UartRxResult uart_receive_and_print(void);
#endif /* INC_UART_H_ */

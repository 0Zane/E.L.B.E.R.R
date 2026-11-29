/*
 * uart.h
 *
 *  Created on: Nov 27, 2026
 *      Author: Zane
 */

#ifndef INC_UART_H_
#define INC_UART_H_

#include "main.h"

void send_boot_message();
void send_message(uint8_t* message);

#endif /* INC_UART_H_ */

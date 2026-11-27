/*
 * servo.h
 *
 *  Created on: Nov 27, 2026
 *      Author: Zane
 */

#ifndef INC_SERVO_H_
#define INC_SERVO_H_

#include "main.h"

void Set_Servo_Angle(TIM_HandleTypeDef *htim, uint32_t channel, uint8_t angle );
void Blink(uint8_t InitialAngle);
void AnimateJaw(int amplitude);

#endif /* INC_SERVO_H_ */

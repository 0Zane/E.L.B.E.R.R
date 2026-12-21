/*
 * servo.h
 *
 *  Created on: Nov 27, 2026
 *      Author: Zane
 */

#ifndef INC_SERVO_H_
#define INC_SERVO_H_

#include "main.h"
#include <stdbool.h>

extern bool eyes_closed;

void Set_Servo_Angle(TIM_HandleTypeDef *htim, uint32_t channel, uint8_t angle );
void Blink(uint8_t InitialAngle);
void AnimateJaw(int amplitude);
void CloseEyes();
void OpenEyes();

#endif /* INC_SERVO_H_ */

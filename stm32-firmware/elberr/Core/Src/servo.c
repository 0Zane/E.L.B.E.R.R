/*
 * servo.c
 *
 *  Created on: Nov 27, 2026
 *      Author: Zane
 */


#include "servo.h"
#include "main.h"
#include <stdbool.h>

bool eyes_closed = false;

void Set_Servo_Angle(TIM_HandleTypeDef *htim, uint32_t channel, uint8_t angle ){
	//500 to 2500 counts
	uint32_t pulse_length = 500 + (angle *(2500-500)/180);
	__HAL_TIM_SET_COMPARE(htim, channel, pulse_length);
}

void Blink(uint8_t InitialAngle){
	if (!eyes_closed){
		Set_Servo_Angle( &htim2, TIM_CHANNEL_1, 100 );
		Set_Servo_Angle( &htim2, TIM_CHANNEL_2, 100 );
		HAL_Delay(200);
		Set_Servo_Angle( &htim2, TIM_CHANNEL_1, InitialAngle );
		Set_Servo_Angle( &htim2, TIM_CHANNEL_2, InitialAngle );
	}
}

void CloseEyes(){
	if (!eyes_closed){
		Set_Servo_Angle( &htim2, TIM_CHANNEL_1, 100 );
		Set_Servo_Angle( &htim2, TIM_CHANNEL_2, 100 );
		eyes_closed = true;
	}
}

void OpenEyes(){
	if (eyes_closed){
		Set_Servo_Angle( &htim2, TIM_CHANNEL_1, 0 );
		Set_Servo_Angle( &htim2, TIM_CHANNEL_2, 0 );
	}
	eyes_closed = false;
}


void AnimateJaw(int amplitude){
	int open_angle;
	int step;
	const int steps = 4;

	if (amplitude < 0) {
		amplitude = 0;
	} else if (amplitude > 30) {
		amplitude = 30;
	}
	open_angle = 70 - amplitude / 2;

	Set_Servo_Angle(&htim3, TIM_CHANNEL_1, 100);
	Set_Servo_Angle(&htim3, TIM_CHANNEL_2, 60);
	HAL_Delay(100);

	for (step = 1; step <= steps; step++) {
		int lower_angle = 100 + (open_angle - 100) * step / steps;
		int upper_angle = 60 + (75 - 60) * step / steps;

		Set_Servo_Angle(&htim3, TIM_CHANNEL_1, (uint8_t)lower_angle);
		Set_Servo_Angle(&htim3, TIM_CHANNEL_2, (uint8_t)upper_angle);
		HAL_Delay(20);
	}

	HAL_Delay(250);

	for (step = steps - 1; step >= 0; step--) {
		int lower_angle = 100 + (open_angle - 100) * step / steps;
		int upper_angle = 60 + (75 - 60) * step / steps;

		Set_Servo_Angle(&htim3, TIM_CHANNEL_1, (uint8_t)lower_angle);
		Set_Servo_Angle(&htim3, TIM_CHANNEL_2, (uint8_t)upper_angle);
		HAL_Delay(20);
	}

	HAL_Delay(70);
}

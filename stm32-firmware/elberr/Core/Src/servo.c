/*
 * servo.c
 *
 *  Created on: Nov 27, 2026
 *      Author: Zane
 */


#include "servo.h"
#include "main.h"

void Set_Servo_Angle(TIM_HandleTypeDef *htim, uint32_t channel, uint8_t angle ){
	//500 to 2500 counts
	uint32_t pulse_length = 500 + (angle *(2500-500)/180);
	__HAL_TIM_SET_COMPARE(htim, channel, pulse_length);
}

void Blink(uint8_t InitialAngle){
	Set_Servo_Angle( &htim2, TIM_CHANNEL_1, 100 );
	Set_Servo_Angle( &htim2, TIM_CHANNEL_2, 100 );
	HAL_Delay(200);
	Set_Servo_Angle( &htim2, TIM_CHANNEL_1, InitialAngle );
	Set_Servo_Angle( &htim2, TIM_CHANNEL_2, InitialAngle );
}


  void AnimateJaw(int amplitude){
    Set_Servo_Angle( &htim3, TIM_CHANNEL_1, 100 ); //Lower JAW
    Set_Servo_Angle( &htim3, TIM_CHANNEL_2, 60 ); //Upper
    HAL_Delay(200);
    Set_Servo_Angle( &htim3, TIM_CHANNEL_1, 40-amplitude ); //lower
    Set_Servo_Angle( &htim3, TIM_CHANNEL_2, 90 ); //Upper
    HAL_Delay(200);
    Set_Servo_Angle( &htim3, TIM_CHANNEL_1, 100 ); //Lower JAW
    Set_Servo_Angle( &htim3, TIM_CHANNEL_2, 60 ); //Upper

  }

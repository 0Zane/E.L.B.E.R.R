/*
 * mpu.cpp
 *
 *  Created on: Dec 5, 2026
 *      Author: Zane
 */


#include "main.h"
#include "mpu.h"

#define MPU6050_ADDR 0xD0
#define SMPLRT_DIV_REG    0x19
#define GYRO_CONFIG_REG   0x1B
#define ACCEL_CONFIG_REG  0x1C
#define ACCEL_XOUT_H_REG  0x3B
#define TEMP_OUT_H_REG    0x41
#define GYRO_XOUT_H_REG   0x43
#define PWR_MGMT_1_REG    0x6B
#define WHO_AM_I_REG      0x75

uint16_t Gyro_X_RAW = 0;
uint16_t Gyro_Y_RAW = 0;
uint16_t Gyro_Z_RAW = 0;

uint8_t mpu_init_success = 0;

#include <stdio.h>

void MPU6050_I2C_Test(void)
{
    HAL_StatusTypeDef status;

    printf("\r\n========== I2C TEST ==========\r\n");

    status = HAL_I2C_IsDeviceReady(
        &hi2c2,
        MPU6050_ADDR,
        3,
        1000
    );

    printf("I2C Status: %d\r\n", status);
    printf("I2C Error Code: 0x%08lX\r\n",
           (unsigned long)HAL_I2C_GetError(&hi2c2));

    if (status == HAL_OK)
    {
        printf("[SUCCESS] I2C DEVICE DETECTED\r\n");
    }
    else
    {
        printf("[ERROR] I2C DEVICE NOT DETECTED\r\n");
    }

    printf("==============================\r\n");
}

void MPU6050_Register_Test(void)
{
    uint8_t data = 0;

    uint8_t registers[] = {
        0x75, // WHO_AM_I
        0x6B, // PWR_MGMT_1
        0x1B, // GYRO_CONFIG
        0x1C, // ACCEL_CONFIG
        0x19, // SMPLRT_DIV
    };

    printf("\r\n========== REGISTER SCAN ==========\r\n");

    for (int i = 0; i < sizeof(registers); i++)
    {
        HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
            &hi2c2,
            MPU6050_ADDR,
            registers[i],
            I2C_MEMADD_SIZE_8BIT,
            &data,
            1,
            1000
        );

        if (status == HAL_OK)
        {
            printf("REG 0x%02X = 0x%02X\r\n", registers[i], data);
        }
        else
        {
            printf("REG 0x%02X = READ ERROR\r\n", registers[i]);
        }
    }

    printf("===================================\r\n");
}

uint8_t MPU6050_WhoAmI_Test(void)
{
    uint8_t id = 0x00;

    HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        &hi2c2,
        MPU6050_ADDR,
        WHO_AM_I_REG,
        I2C_MEMADD_SIZE_8BIT,
        &id,
        1,
        1000
    );

    printf("\r\n========== MPU6050 TEST ==========\r\n");

    printf("Read Status: %d\r\n", status);
    printf("WHO_AM_I: 0x%02X\r\n", id);

    if (status == HAL_OK && id == 0x68)
    {
        printf("[SUCCESS] MPU6050 IDENTIFIED\r\n");
        return 1;
    }
    else
    {
        printf("[ERROR] MPU6050 IDENTIFICATION FAILED\r\n");
        return 0;
    }
}

void MPU6050_Init (void)
    {
    uint8_t check;
    uint8_t Data;

    HAL_I2C_Mem_Read (&hi2c2, MPU6050_ADDR, 0x75, 1, &check, 1, 1000);  // read WHO_AM_I
    if (check == 0x68)  // 0x68 will be returned by the sensor if everything goes well
        {
    		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);

            // power management register 0X6B we should write all 0's to wake the sensor up
            Data = 0;
            HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDR, 0x6B, 1, &Data, 1, 1000);

            // Set DATA RATE of 1KHz by writing SMPLRT_DIV register
            Data = 0x07;
            HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDR, 0x19, 1, &Data, 1, 1000);
            // Set accelerometer configuration in ACCEL_CONFIG Register
            Data = 0x00;  // XA_ST=0,YA_ST=0,ZA_ST=0, FS_SEL=0 -> <strong>±</strong> 2g
            HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDR, ACCEL_CONFIG_REG, 1, &Data, 1, 1000);

            // Set Gyroscopic configuration in GYRO_CONFIG Register
            Data = 0x00;  // XG_ST=0,YG_ST=0,ZG_ST=0, FS_SEL=0 -> <strong>±</strong> 250 ̐/s
            HAL_I2C_Mem_Write(&hi2c2, MPU6050_ADDR, GYRO_CONFIG_REG, 1, &Data, 1, 1000);
        }
    else{
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_6, GPIO_PIN_SET);
    }
    }



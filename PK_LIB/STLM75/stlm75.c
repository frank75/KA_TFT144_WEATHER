/**
 ******************************************************************************
 * @file		: stlm75.c
 * @brief		: This file provides a set of functions needed to manage the
 * 				: STLM75 Temperature Sensor.
 *
 * Created on	: 2022
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 * Thanks to	: MCD Application Team
 *
 ******************************************************************************
 */
/**
 ******************************************************************************
 * @attention
 *
 * <h2><center>&copy; Copyright (c) 2014 STMicroelectronics.
 * All rights reserved.</center></h2>
 *
 * This software component is licensed by ST under BSD 3-Clause license,
 * the "License"; You may not use this file except in compliance with the
 * License. You may obtain a copy of the License at:
 *                        opensource.org/licenses/BSD-3-Clause
 *
 ******************************************************************************
 */

#include "main.h"
#include "stlm75.h"
#include "i2c.h"

#include "stdint.h"

uint8_t date_write[2];
uint8_t date_read[2];

static void Write8( TSENSOR_InitTypeDef *stlm75, uint8_t Register, uint8_t Value );
//static void Write16(TSENSOR_InitTypeDef *stlm75, uint8_t Register, uint16_t Value);

//static uint8_t Read8(TSENSOR_InitTypeDef *stlm75, uint8_t Register);
static uint16_t Read16( TSENSOR_InitTypeDef *stlm75, uint8_t Register );

TSENSOR_DrvTypeDef Stlm75Drv =
{
		STLM75_Init,
		STLM75_IsReady,
		STLM75_ReadStatus,
		STLM75_ReadUncompTemp,
};

/**
 * @brief  Set STLM75 Initialization.
 * @param  DeviceAddr : Device ID address.
 * @param  pInitStruct: pointer to a STLM75_InitTypeDef structure
 *         that contains the configuration setting for the STLM75.
 * @retval None
 */
void STLM75_Init( TSENSOR_InitTypeDef *stlm75, I2C_HandleTypeDef *i2c, uint8_t Address )
{
	uint8_t confreg = 0;
//	uint16_t tempreg = 0;

	stlm75->stlm75_i2c = i2c;
	stlm75->Address = Address;

	stlm75->AlertMode = STLM75_INTERRUPT_MODE;
	stlm75->ConversionMode = STLM75_CONTINUOUS_MODE;

	stlm75->ConversionRate = 1;
	stlm75->ConversionResolution = 2;

	stlm75->TemperatureLimitHigh = 80;
	stlm75->TemperatureLimitLow = 75;

	/* Set the Configuration Register */
	confreg = (uint8_t)(stlm75->AlertMode | stlm75->ConversionMode);
//	TSENSOR_IO_Write(DeviceAddr, &confreg, LM75_REG_CONF, 1);
	Write8( stlm75, LM75_REG_CONF, confreg );

	/* Set the Temperature Registers */
	/* Keep the sign bit and shift the temperature value (as given value is integer, the 0.5 digit is not set) */
//	tempreg = (((stlm75->TemperatureLimitHigh & 0x7F) << 8)
//			| (stlm75->TemperatureLimitHigh & 0x80));
//	TSENSOR_IO_Write(DeviceAddr, (uint8_t*) (&tempreg), LM75_REG_TOS, 2);
//	tempreg = (((stlm75->TemperatureLimitLow & 0x7F) << 8)
//			| (stlm75->TemperatureLimitLow & 0x80));
//	TSENSOR_IO_Write(DeviceAddr, (uint8_t*) (&tempreg), LM75_REG_THYS, 2);
//	return 0;
}

/**
 * @brief  Check if STLM75 sensor is ready or not
 * @param  DeviceAddr : Device ID address.
 * @param  Trials: Number of trials
 * @retval READY or NOT
 */
uint8_t STLM75_IsReady( uint16_t DeviceAddr, uint32_t Trials )
{
	/* Configure the low level interface ---------------------------------------*/
	TSENSOR_IO_Init();

	/* Check is Temperature Sensor is Ready to use */
	return TSENSOR_IO_IsDeviceReady( DeviceAddr, Trials );
}

/**
 * @brief  Read The Temperature Sensor Status
 * @param  DeviceAddr : Device ID address.
 * @retval Status
 */
uint8_t STLM75_ReadStatus( uint16_t DeviceAddr )
{
	uint8_t tmp = 0;

	/* Read Status register */
	TSENSOR_IO_Read( DeviceAddr, &tmp, LM75_REG_CONF, 1 );

	/* Return Temperature Sensor Status */
	return (uint8_t)(tmp);
}

/**
 * @brief  Read temperature value of STLM75
 * @param  DeviceAddr: Device ID address
 * @retval temperature value
 */
uint16_t STLM75_ReadUncompTemp( TSENSOR_InitTypeDef *stlm75 )
{
	uint16_t tempreg = 0;
//  uint8_t Value = 0;
//  uint16_t tmp = 0;

	/* Read Temperature registers */
//  TSENSOR_IO_Read(DeviceAddr, (uint8_t*)&tempreg, LM75_REG_TEMP, 1);
	Write8( stlm75, LM75_REG_TEMP, 0x00 );
	tempreg = Read16( stlm75, LM75_REG_TEMP );

//  tmp = ((tempreg & 0x00FF) << 8) | ((tempreg & 0xFF00) >> 8);
//  tempreg = (((tmp & 0x7F80) >> 7) | (tmp & 0x8000));

	/* Return Temperature value */
//  return (float)tempreg;
	return tempreg;
}

float STLM75_GetTemp( TSENSOR_InitTypeDef *stlm75 )
{
	float tempreg;
	int16_t tmp = 0;

//	tmp = STLM75_ReadUncompTemp(stlm75);

	Write8( stlm75, LM75_REG_TEMP, 0x00 );
	tmp = Read16( stlm75, LM75_REG_TEMP );

	uint8_t tmp0 = (tmp >> 8) & 0xFF;
	uint8_t tmp1 = (tmp & 0xFF) >> 7;

	tmp = ((tmp0 << 1) | tmp1) << 7;

	tempreg = (float)(tmp / 256.0);

	return tempreg;
}

void Write8( TSENSOR_InitTypeDef *stlm75, uint8_t Register, uint8_t Value )
{
	HAL_I2C_Mem_Write( stlm75->stlm75_i2c, ((stlm75->Address) << 1), Register, 1, &Value, 1, LM75_I2C_TIMEOUT );
}

/*
 void Write16(TSENSOR_InitTypeDef *stlm75, uint8_t Register, uint16_t Value)
 {
 uint8_t buf[2];
 buf[0] = Value;

 HAL_I2C_Mem_Write(stlm75->stlm75_i2c, ((stlm75->Address) << 1), Register, 1,
 buf, 2, LM75_I2C_TIMEOUT);
 }
 */

/*
 uint8_t Read8(TSENSOR_InitTypeDef *stlm75, uint8_t Register)
 {
 uint8_t Value;

 HAL_I2C_Mem_Read(stlm75->stlm75_i2c, ((stlm75->Address) << 1), Register, 1,
 &Value, 1, LM75_I2C_TIMEOUT);

 return Value;
 }
 */

uint16_t Read16( TSENSOR_InitTypeDef *stlm75, uint8_t Register )
{
	uint8_t Value[2]; //Value[0] - MSB, Value[1] - LSB  (z datashit-u BMP180)

	HAL_I2C_Mem_Read( stlm75->stlm75_i2c, ((stlm75->Address) << 1), Register, 1, Value, 2, LM75_I2C_TIMEOUT );

	return ((Value[0] << 8) | Value[1]);

}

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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __TSENSOR_H
#define __TSENSOR_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

typedef struct
{
	I2C_HandleTypeDef *stlm75_i2c;
	uint8_t Address;
	uint8_t AlertMode; /* Alert Mode Temperature out of range*/
	uint8_t ConversionMode; /* Continuous/One Shot Mode */
	uint8_t ConversionResolution; /* Temperature Resolution */
	uint8_t ConversionRate; /* Number of measure per second */
	int8_t TemperatureLimitHigh; /* High Temperature Limit Range */
	int8_t TemperatureLimitLow; /* Low Temperature Limit Range */
} TSENSOR_InitTypeDef;

typedef struct
{
//  void       (*Init)(uint16_t, TSENSOR_InitTypeDef *);
	void (*Init)( TSENSOR_InitTypeDef*, I2C_HandleTypeDef*, uint8_t );
	uint8_t (*IsReady)( uint16_t, uint32_t );
	uint8_t (*ReadStatus)( uint16_t );
	uint16_t (*ReadUncompTemp)( TSENSOR_InitTypeDef* );
} TSENSOR_DrvTypeDef;

#ifdef __cplusplus
}
#endif

#endif /* __TSENSOR_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/

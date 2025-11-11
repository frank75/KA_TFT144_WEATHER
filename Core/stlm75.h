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

#ifndef __STLM75_H
#define __STLM75_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "tsensor.h"

/******************************************************************************/
/*************************** START REGISTER MAPPING  **************************/
/******************************************************************************/

#define LM75_I2C_TIMEOUT 1000

/***************************** Read Access Only *******************************/
#define LM75_REG_TEMP       0x00  /*!< Temperature Register of LM75 */

/***************************** Read/Write Access ******************************/
#define LM75_REG_CONF       0x01  /*!< Configuration Register of LM75 */
#define LM75_REG_THYS       0x02  /*!< Temperature Register of LM75 */
#define LM75_REG_TOS        0x03  /*!< Over-temp Shutdown threshold Register of LM75 */

/******************************************************************************/
/**************************** END REGISTER MAPPING  ***************************/
/******************************************************************************/
#define STLM75_CONTINUOUS_MODE                  ((uint8_t)0x00)
#define STLM75_ONE_SHOT_MODE                    ((uint8_t)0x01)
#define STLM75_COMPARATOR_MODE                  ((uint8_t)0x00)
#define STLM75_INTERRUPT_MODE                   ((uint8_t)0x02)

void STLM75_Init( TSENSOR_InitTypeDef *stlm75, I2C_HandleTypeDef *i2c, uint8_t Address );
uint8_t STLM75_IsReady( uint16_t DeviceAddr, uint32_t Trials );

/* Sensor Request Functions */
uint8_t STLM75_ReadStatus( uint16_t DeviceAddr );

uint16_t STLM75_ReadUncompTemp( TSENSOR_InitTypeDef *stlm75 );
float STLM75_GetTemp( TSENSOR_InitTypeDef *stlm75 );

/* Temperature Sensor driver structure */
extern TSENSOR_DrvTypeDef Stlm75Drv;

/* Temperature Sensor IO functions */
void TSENSOR_IO_Init( void );
void TSENSOR_IO_Write( uint16_t DevAddress, uint8_t *pBuffer, uint8_t WriteAddr, uint16_t Length );
void TSENSOR_IO_Read( uint16_t DevAddress, uint8_t *pBuffer, uint8_t ReadAddr, uint16_t Length );
uint16_t TSENSOR_IO_IsDeviceReady( uint16_t DevAddress, uint32_t Trials );


#ifdef __cplusplus
}
#endif

#endif


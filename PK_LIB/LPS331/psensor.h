/**
 ******************************************************************************
 * @file		: psensor.h
 * @brief		: LPS331 pressure sensor library
 *
 * Created on	: Jul 6, 2025
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __PSENSOR_H
#define __PSENSOR_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

typedef struct
{
	I2C_HandleTypeDef *lps331_i2c;
	uint8_t Address;
} PSENSOR_InitTypeDef;

#ifdef __cplusplus
}
#endif

#endif /* __PSENSOR_H */


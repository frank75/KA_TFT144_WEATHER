/*
 * hts221.h
 *
 *  Created on: Aug 24, 2022
 *      Author: frank75
 */

#ifndef COMMON_HSENSOR_H_
#define COMMON_HSENSOR_H_

typedef struct
{
  I2C_HandleTypeDef       *hts221_i2c;
  uint8_t                  Address;
} HSENSOR_InitTypeDef;

#endif /* COMMON_HSENSOR_H_ */

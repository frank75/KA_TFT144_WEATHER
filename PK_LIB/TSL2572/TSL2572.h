/**
 ******************************************************************************
 * @file		: TSL2572.c
 * @brief		: TSL2572 Light-to-Digital Converter library
 *
 * Created on	: Jun 15, 2023
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 * Thanks to	: based on: Adafruit TSL2591 Library 1.4.3
 *
 *
    @section LICENSE

    Software License Agreement (BSD License)

    Copyright (c) 2014 Adafruit Industries
    All rights reserved.

    Redistribution and use in source and binary forms, with or without
    modification, are permitted provided that the following conditions are met:
    1. Redistributions of source code must retain the above copyright
    notice, this list of conditions and the following disclaimer.
    2. Redistributions in binary form must reproduce the above copyright
    notice, this list of conditions and the following disclaimer in the
    documentation and/or other materials provided with the distribution.
    3. Neither the name of the copyright holders nor the
    names of its contributors may be used to endorse or promote products
    derived from this software without specific prior written permission.

    THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS ''AS IS'' AND ANY
    EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
    WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
    DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER BE LIABLE FOR ANY
    DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
    (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
    LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
    ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
    (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
   THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 ******************************************************************************
 */

#ifndef INC_TSL2572_H_
#define INC_TSL2572_H_

#define SENSOR_TYPE_LIGHT 		5

#define TSL2572_I2C_TIMEOUT 	1000
#define TSL2572_ERROR 			1		//Status TSL2572
#define TSL2572_OK				0 		//Status TSL2572

#define TSL2572_COMMAND_BIT     (0xA0) 	// 1010 0000: bits 7 and 5 for 'command normal'
#define TSL2572_CLEAR_INT 	    (0xE7)

#define TSL2572_ENABLE_POWEROFF (0x00)	// Flag for ENABLE register to disable
#define TSL2572_ENABLE_POWERON  (0x01)  // Flag for ENABLE register to enable
#define TSL2572_ENABLE_AEN      (0x02)	// ALS Enable. This field activates ALS function.
// Writing a one activates the ALS.
// Writing a zero disables the ALS.
#define TSL2572_ENABLE_WEN      (0x08)	// Wait enable. This bit activates the wait feature.
// Writing a 1 activates the wait timer.
// Writing a 0 disables the wait timer.
#define TSL2572_ENABLE_AIEN     (0x10)  // ALS Interrupt Enable. When asserted permits ALS interrupts to be generated,
// subject to the persist filter.
#define TSL2572_ENABLE_SAI      (0x20)  // Sleep after interrupt. When asserted, the device will power down at the end
// of an ALS cycle if an interrupt has been generated

#define TSL2572_LUX_DF 			(60.0F) //< Lux cooefficient
#define TSL2572_LUX_COEF1 		(1.87F) //< CH1 coefficient
#define TSL2572_LUX_COEF0 		(0.63F) //< CH0 coefficient

#define TSL2572_FULLSPECTRUM 	(0) 	//< channel 0
#define TSL2572_INFRARED 		(1)     //< channel 1

/// TSL2572 Register map
enum
{
	TSL2572_REGISTER_ENABLE = 0x00,          // Enable register
	TSL2572_REGISTER_ATIME = 0x01,			// ALS time
	TSL2572_REGISTER_WTIME = 0x03,			// Wait time
	TSL2572_REGISTER_THRESHOLD_AILTL = 0x04, // ALS low threshold lower byte
	TSL2572_REGISTER_THRESHOLD_AILTH = 0x05, // ALS low threshold upper byte
	TSL2572_REGISTER_THRESHOLD_AIHTL = 0x06, // ALS high threshold lower byte
	TSL2572_REGISTER_THRESHOLD_AIHTH = 0x07, // ALS high threshold upper byte
	TSL2572_REGISTER_PERSIST_FILTER = 0x0C, 	// Interrupt persistence filter
	TSL2572_REGISTER_CONFIG = 0x0D,			// Configuration register
	TSL2572_REGISTER_CONTROL = 0x0F,			// Control register
	TSL2572_REGISTER_DEVICE_ID = 0x12,      	// Device Identification
	TSL2572_REGISTER_DEVICE_STATUS = 0x13,  	// Internal Status
	TSL2572_REGISTER_CHAN0_LOW = 0x14,      	// Channel 0 data, low byte
	TSL2572_REGISTER_CHAN0_HIGH = 0x15,     	// Channel 0 data, high byte
	TSL2572_REGISTER_CHAN1_LOW = 0x16,      	// Channel 1 data, low byte
	TSL2572_REGISTER_CHAN1_HIGH = 0x17,     	// Channel 1 data, high byte
};

/// Enumeration for the sensor gain
typedef enum
{
	TSL2572_GAIN_LOW = 0x00,  				// low gain    (1x)
	TSL2572_GAIN_MED = 0x01,  				// medium gain (8x)
	TSL2572_GAIN_HIGH = 0x02, 				// high gain   (16x)
	TSL2572_GAIN_MAX = 0x03,  				// max gain    (120x)
} TSL2572Gain_t;

/// Enumeration for the sensor integration timing
typedef enum
{
	TSL2572_INTEGRATIONTIME_50MS = 0xED,
	TSL2572_INTEGRATIONTIME_100MS = 0xDB, // 100 millis
	TSL2572_INTEGRATIONTIME_200MS = 0xB6, // 200 millis
	TSL2572_INTEGRATIONTIME_300MS = 0x92, // 300 millis
	TSL2572_INTEGRATIONTIME_400MS = 0x6D, // 400 millis
	TSL2572_INTEGRATIONTIME_500MS = 0x48, // 500 millis
	TSL2572_INTEGRATIONTIME_600MS = 0x24, // 600 millis
} TSL2572IntegrationTime_t;

typedef struct
{
	char name[12]; 					// sensor name
	int32_t version; 				// version of the hardware + driver
	uint8_t sensor_id; 				// unique sensor identifier
	int32_t type; 					// this sensor's type (ex. SENSOR_TYPE_LIGHT)
	float max_value; 				// maximum value of this sensor's value in SI units
	float min_value; 				// minimum value of this sensor's value in SI units
	float resolution; 				// smallest difference between two values reported by thiss sensor
	int32_t min_delay; 				// min delay in microseconds between events. zero = not a constant rate
} sensor_t;

typedef struct
{
	I2C_HandleTypeDef *als_i2c;
	uint8_t Address;
	sensor_t sensor;
	TSL2572IntegrationTime_t integration;
	TSL2572Gain_t gain;
	uint8_t initializad;
} ALSSENSOR_InitTypeDef;

void ALS_i2cDriverInit( ALSSENSOR_InitTypeDef *als, I2C_HandleTypeDef *i2c, uint8_t Address );
uint8_t ALS_init( ALSSENSOR_InitTypeDef *als );

void ALS_setGain( ALSSENSOR_InitTypeDef *als, TSL2572Gain_t gain );
void ALS_setTiming( ALSSENSOR_InitTypeDef *als, TSL2572IntegrationTime_t integration );

void ALS_disable( ALSSENSOR_InitTypeDef *als );
void ALS_enable( ALSSENSOR_InitTypeDef *als );

uint8_t ALS_getStatus( ALSSENSOR_InitTypeDef *als );

uint32_t ALS_getFullLuminosity( ALSSENSOR_InitTypeDef *als );
uint16_t ALS_getLuminosity( ALSSENSOR_InitTypeDef *als, uint32_t FullLuminosity, uint8_t channel );
float ALS_calculateLux( ALSSENSOR_InitTypeDef *als, uint16_t ch0, uint16_t ch1 );

#endif /* INC_TSL2572_H_ */

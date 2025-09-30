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

#include "main.h"
#include "i2c.h"

#include "TSL2572.h"

#include <string.h>

static uint8_t Read8( ALSSENSOR_InitTypeDef *als, uint8_t Register );
static uint16_t Read16( ALSSENSOR_InitTypeDef *als, uint8_t Register );
static void Write8( ALSSENSOR_InitTypeDef *als, uint8_t Register, uint8_t Value );

void ALS_i2cDriverInit( ALSSENSOR_InitTypeDef *als, I2C_HandleTypeDef *i2c, uint8_t Address )
{
	als->als_i2c = i2c;
	als->Address = Address;
}


uint8_t ALS_init( ALSSENSOR_InitTypeDef *als )
{
	uint8_t sensor_id;

	ALS_i2cDriverInit( als, &hi2c1, TSL2572_ADDRESS );

	sensor_id = Read8( als, TSL2572_COMMAND_BIT | TSL2572_REGISTER_DEVICE_ID );

	if( 0x34 == sensor_id ) // 0x34 - TSL25721, 0x3D - TSL25723
	{
		/* Clear the sensor_t object */
		memset( &als->sensor, 0, sizeof(sensor_t) );

		/* Insert the sensor name in the fixed length char array */
		strncpy( als->sensor.name, "TSL25721", sizeof(als->sensor.name) - 1 );

		als->sensor.name[sizeof(als->sensor.name) - 1] = 0;
		als->sensor.version = 1;
		als->sensor.sensor_id = sensor_id;
		als->sensor.type = SENSOR_TYPE_LIGHT;
		als->sensor.min_delay = 0;
		als->sensor.max_value = 60000.0;
		als->sensor.min_value = 0.0;
		als->sensor.resolution = 0.001;

		als->initializad = 1;

		ALS_setGain( als, TSL2572_GAIN_LOW );
		ALS_setTiming( als, TSL2572_INTEGRATIONTIME_100MS );

		ALS_disable( als );

		return TSL2572_OK;
	}
	else
	{
		return TSL2572_ERROR;
	}
}


void ALS_disable( ALSSENSOR_InitTypeDef *als )
{
	if( als->initializad == 0 )
		return;
	// Disable the device by setting the control bit to 0x00
	Write8( als, TSL2572_COMMAND_BIT | TSL2572_REGISTER_ENABLE, TSL2572_ENABLE_POWEROFF );
}


void ALS_enable( ALSSENSOR_InitTypeDef *als )
{
	if( als->initializad == 0 )
		return;

	uint8_t cmd;

	cmd = (TSL2572_ENABLE_POWERON | TSL2572_ENABLE_AEN | TSL2572_ENABLE_AIEN);
	// Enable the device by setting the control bit to 0x01
	Write8( als, TSL2572_COMMAND_BIT | TSL2572_REGISTER_ENABLE, cmd );
}


uint8_t ALS_getStatus( ALSSENSOR_InitTypeDef *als )
{
	if( !als->initializad )
		return 13;

	uint8_t x;

	x = Read8( als, TSL2572_COMMAND_BIT | TSL2572_REGISTER_DEVICE_STATUS );

	return x & 0x01;
}


void ALS_setGain( ALSSENSOR_InitTypeDef *als, TSL2572Gain_t gain )
{
	if( !als->initializad )
		return;

	Write8( als, TSL2572_COMMAND_BIT | TSL2572_REGISTER_CONTROL, gain );

	als->gain = gain;
}


void ALS_setTiming( ALSSENSOR_InitTypeDef *als, TSL2572IntegrationTime_t integration )
{
	if( !als->initializad )
		return;

	Write8( als, TSL2572_COMMAND_BIT | TSL2572_REGISTER_ATIME, integration );

	als->integration = integration;
}


void ALS_getSensor( sensor_t *sensor )
{
	/* Clear the sensor_t object */
	memset( sensor, 0, sizeof(sensor_t) );

	/* Insert the sensor name in the fixed length char array */
	strncpy( sensor->name, "TSL2591", sizeof(sensor->name) - 1 );
	sensor->name[sizeof(sensor->name) - 1] = 0;
	sensor->version = 1;
	sensor->sensor_id = 0;
	sensor->type = SENSOR_TYPE_LIGHT;
	sensor->min_delay = 0;
	sensor->max_value = 60000.0;
	sensor->min_value = 0.0;
	sensor->resolution = 0.001;
}


float ALS_calculateLux( ALSSENSOR_InitTypeDef *als, uint16_t ch0, uint16_t ch1 )
{
	float atime, again;
	float cpl, lux;

	// Check for overflow conditions first
	if( (ch0 == 0xFFFF) | (ch1 == 0xFFFF) )
	{
		// Signal an overflow
		return -1;
	}

	// Note: This algorithm is based on preliminary coefficients
	// provided by AMS and may need to be updated in the future

	switch( als->integration )
	{
	case TSL2572_INTEGRATIONTIME_50MS:
		atime = 50.0F;
		break;
	case TSL2572_INTEGRATIONTIME_100MS:
		atime = 100.0F;
		break;
	case TSL2572_INTEGRATIONTIME_200MS:
		atime = 200.0F;
		break;
	case TSL2572_INTEGRATIONTIME_300MS:
		atime = 300.0F;
		break;
	case TSL2572_INTEGRATIONTIME_400MS:
		atime = 400.0F;
		break;
	case TSL2572_INTEGRATIONTIME_500MS:
		atime = 500.0F;
		break;
	case TSL2572_INTEGRATIONTIME_600MS:
		atime = 600.0F;
		break;
	default: // 50MS
		atime = 50.0F;
		break;
	}

	switch( als->gain )
	{
	case TSL2572_GAIN_LOW:
		again = 1.0F;
		break;
	case TSL2572_GAIN_MED:
		again = 8.0F;
		break;
	case TSL2572_GAIN_HIGH:
		again = 16.0F;
		break;
	case TSL2572_GAIN_MAX:
		again = 120.0F;
		break;
	default:
		again = 1.0F;
		break;
	}

	// cpl = (ATIME * AGAIN) / DF
	cpl = (atime * again) / TSL2572_LUX_DF;

	//Lux1 = (1 × C0DATA - 1.87 × C1DATA) / CPL
	//Lux2 = (0.63 × C0DATA - 1 × C1DATA) / CPL
	//Lux = MAX(Lux1, Lux2, 0)

	float lux1 = ((float)ch0 - ( TSL2572_LUX_COEF1 * (float)ch1)) / cpl;
	float lux2 = (( TSL2572_LUX_COEF0 * (float)ch0) - (float)ch1) / cpl;

	lux = lux1 > lux2 ? lux1 : lux2;

	// Signal I2C had no errors
	return lux;
}


uint32_t ALS_getFullLuminosity( ALSSENSOR_InitTypeDef *als )
{
	// CHAN0 must be read before CHAN1
	// See: https://forums.adafruit.com/viewtopic.php?f=19&t=124176
	uint32_t x;
	uint16_t y;
	y = Read16( als, TSL2572_COMMAND_BIT | TSL2572_REGISTER_CHAN0_LOW );
	x = Read16( als, TSL2572_COMMAND_BIT | TSL2572_REGISTER_CHAN1_LOW );
	x <<= 16;
	x |= y;

	return x;
}


uint16_t ALS_getLuminosity( ALSSENSOR_InitTypeDef *als, uint32_t FullLuminosity, uint8_t channel )
{
//	uint32_t x = ALS_getFullLuminosity(als);

	if( channel == TSL2572_FULLSPECTRUM )
	{
		// Reads two byte value from channel 0 (visible + infrared)
		return (FullLuminosity & 0xFFFF);
	}
	else if( channel == TSL2572_INFRARED )
	{
		// Reads two byte value from channel 1 (infrared)
		return (FullLuminosity >> 16);
	}
//	else if (channel == TSL2572_VISIBLE)
//	{
//		// Reads all and subtracts out just the visible!
//		return ((x & 0xFFFF) - (x >> 16));
//	}
	// unknown channel!
	return 0;
}


/*
 void ALS_registerInterrupt(uint16_t lowerThreshold, uint16_t upperThreshold, tsl2591Persist_t persist = TSL2591_PERSIST_ANY)
 {

 enable();
 write8(TSL2591_COMMAND_BIT | TSL2591_REGISTER_PERSIST_FILTER, persist);
 write8(TSL2591_COMMAND_BIT | TSL2591_REGISTER_THRESHOLD_AILTL, lowerThreshold);
 write8(TSL2591_COMMAND_BIT | TSL2591_REGISTER_THRESHOLD_AILTH, lowerThreshold >> 8);
 write8(TSL2591_COMMAND_BIT | TSL2591_REGISTER_THRESHOLD_AIHTL, upperThreshold);
 write8(TSL2591_COMMAND_BIT | TSL2591_REGISTER_THRESHOLD_AIHTH, upperThreshold >> 8);
 disable();
 }

 void ALS_clearInterrupt()
 {

 ALS_enable();
 write8(TSL2591_CLEAR_INT);
 ALS_disable();
 }
 */


static uint8_t Read8( ALSSENSOR_InitTypeDef *als, uint8_t Register )
{
	uint8_t Value;

	HAL_I2C_Mem_Read( als->als_i2c, ((als->Address) << 1), Register, 1, &Value, 1, TSL2572_I2C_TIMEOUT );

	return Value;
}


static void Write8( ALSSENSOR_InitTypeDef *als, uint8_t Register, uint8_t Value )
{
	HAL_I2C_Mem_Write( als->als_i2c, ((als->Address) << 1), Register, 1, &Value, 1, TSL2572_I2C_TIMEOUT );
}


static uint16_t Read16( ALSSENSOR_InitTypeDef *als, uint8_t Register )
{
	uint8_t Value[2]; //Value[0] - LSB, Value[1] - MSB

	HAL_I2C_Mem_Read( als->als_i2c, ((als->Address) << 1), Register, 1, Value, 2, TSL2572_I2C_TIMEOUT );

	return (Value[1] << 8 | Value[0]);
}


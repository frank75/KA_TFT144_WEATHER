/**
 ******************************************************************************
 * @file		: lps331.c
 * @brief		: LPS331 pressure sensor library
 *
 * Created on	: Jul 6, 2025
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 ******************************************************************************
 */

#include "main.h"
#include "lps331.h"
#include "i2c.h"

#ifdef PRESSURE_DRV_I2C
void pressure_i2cDriverInit( PSENSOR_InitTypeDef *lps331, I2C_HandleTypeDef *i2c, uint8_t Address )
{
	lps331->lps331_i2c = i2c;
	lps331->Address = Address;
}
#endif

/* Generic write the byte of data function */
void pressure_writeData( PSENSOR_InitTypeDef *lps331, uint8_t regAddress, uint8_t writeData )
{
	HAL_I2C_Mem_Write( lps331->lps331_i2c, ((lps331->Address) << 1), regAddress, 1, &writeData, 1, LPS331_I2C_TIMEOUT );
}

/* Generic read the byte of data function*/
uint8_t pressure_readData( PSENSOR_InitTypeDef *lps331, uint8_t regAddress )
{
	uint8_t Value;

	HAL_I2C_Mem_Read( lps331->lps331_i2c, (((lps331->Address) << 1) | 0x01), regAddress, 1, &Value, 1, LPS331_I2C_TIMEOUT );

	return Value;
}

/* Device ID read function */
uint8_t pressure_readID( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_DEVICE_ID_REG );

	return temp;
}

/* Set configuration function*/
void pressure_setConfiguration( PSENSOR_InitTypeDef *lps331, uint8_t configVal )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_RES_CONFIG );

	temp |= configVal;

	pressure_writeData( lps331, PRESSURE_RES_CONFIG, temp );
}

/* Get configuration function*/
uint8_t pressure_getConfiguration( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_RES_CONFIG );

	return temp;
}

/* Enable the device function*/
void pressure_enable( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	temp |= 0x80;

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* Disable the device function*/
void pressure_powerDown( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	temp &= 0x7F;

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* Set output data rate function*/
void pressure_setOutputDataRate( PSENSOR_InitTypeDef *lps331, uint8_t outDataRate )
{
	uint8_t temp;

	outDataRate %= 8;
	outDataRate <<= 4;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	temp &= 0x8F;
	temp |= outDataRate;

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* Enable interrupt circuit function*/
void pressure_enableInterruptCircuit( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	temp |= 0x08;

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* Disable interrupt function*/
void pressure_disableInterrupt( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	temp &= 0xF7;

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* Enable block data update function*/
void pressure_blockDataUpdate( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	temp |= 0x04;

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* Disable block data - continuous update function*/
void pressure_unblockDataUpdate( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	temp &= 0xFB;

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* Delta pressure enable function */
void pressure_enableDeltaPressure( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	temp |= 0x02;

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* Delta pressure disable function*/
void pressure_disableDeltaPressure( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	temp &= 0xFD;

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* SPI serial interface mode function*/
void pressure_spiSerialInterfaceMode( PSENSOR_InitTypeDef *lps331, uint8_t wireInterface )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	if( wireInterface == 4 )
	{
		temp &= 0xEF;
	}

	if( wireInterface == 3 )
	{
		temp |= 0x01;
	}

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, temp );
}

/* Reboot memory content mode function*/
void pressure_rebootMemoryMode( PSENSOR_InitTypeDef *lps331, uint8_t rmMode )
{
	uint8_t temp;

	rmMode %= 2;
	rmMode <<= 7;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG2 );

	temp |= rmMode;

	pressure_writeData( lps331, PRESSURE_CTRL_REG2, temp );
}

/*  Software reset function*/
void pressure_softReset( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_CTRL_REG2 );

	temp |= 0x04;

	pressure_writeData( lps331, PRESSURE_CTRL_REG2, temp );
}

/* Set interrupt configuration function*/
void pressure_setInterruptConfig( PSENSOR_InitTypeDef *lps331, uint8_t intConfigVal )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_INT_CFG_REG );

	temp |= intConfigVal;

	pressure_writeData( lps331, PRESSURE_CTRL_REG2, temp );
}

/* Get interrupt configuration function*/
uint8_t pressure_getInterruptConfig( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;

	temp = pressure_readData( lps331, PRESSURE_INT_CFG_REG );

	return temp;
}

/* Default configuration function */
uint8_t pressure_defaultCofig( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t temp;
	uint8_t err;

	err = 1;

	pressure_writeData( lps331, PRESSURE_RES_CONFIG, 0x78 );
	temp = pressure_readData( lps331, PRESSURE_RES_CONFIG );

	if( temp != 0x78 )
	{
		err = 0;
	}

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, 0x74 );
	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	if( temp != 0x74 )
	{
		err = 0;
	}

	pressure_writeData( lps331, PRESSURE_CTRL_REG1, 0xF4 );
	temp = pressure_readData( lps331, PRESSURE_CTRL_REG1 );

	if( temp != 0xF4 )
	{
		err = 0;
	}

	temp = pressure_readData( lps331, PRESSURE_DEVICE_ID_REG );

	if( temp != 0xBB )
	{
		err = 0;
	}

	return err;
}

/* Get pressure function */
float pressure_getPressure( PSENSOR_InitTypeDef *lps331 )
{
	uint32_t presVal;
	float pressure;
	uint8_t buffer[3];

	buffer[0] = pressure_readData( lps331, PRESSURE_PRESS_OUT_MSB );
	buffer[1] = pressure_readData( lps331, PRESSURE_PRESS_OUT_LSB );
	buffer[2] = pressure_readData( lps331, PRESSURE_PRESS_POUT_XLB_REH );

	presVal = buffer[0];
	presVal <<= 8;
	presVal |= buffer[1];
	presVal <<= 8;
	presVal |= buffer[2];

	presVal &= 0x00FFFFFF;

	pressure = (float)presVal;
	pressure /= 4096.0;

	return pressure;
}

/* Get temperature in degrees Celsius function */
float pressure_getTemperature( PSENSOR_InitTypeDef *lps331 )
{
	uint8_t buffer[2];
	int16_t tempVal;
	float temperature;

	buffer[0] = pressure_readData( lps331, PRESSURE_TEMP_OUT_MSB );
	buffer[1] = pressure_readData( lps331, PRESSURE_TEMP_OUT_LSB );

	tempVal = buffer[0];
	tempVal <<= 8;
	tempVal |= buffer[1];

	temperature = (float)tempVal;
	temperature /= 480.0;
	temperature += 42.5;

	return temperature;
}

/* Get interrupt state function */
//uint8_t pressure_getInterruptState( PSENSOR_InitTypeDef *lps331 )
//{
//    return hal_gpio_intGet();
//}

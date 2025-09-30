/**
 ******************************************************************************
 * @file		: HTS221_i2c_lib.c
 * @brief		: HTS221 relative humidity and temperature
 *
 * Created on	: Aug 24, 2022
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 * Thanks to	: based on: STM32 library for KAmodHTS221
 * 				: 2015 BTC Korporacja, http://kamami.com http://kamami.pl
 *
 ******************************************************************************
 */

#include "main.h"

#include "HTS221_i2c_lib.h"
#include "i2c.h"

unsigned char H0_rH_x2;
unsigned char H1_rH_x2;
unsigned short T0_degC_x8;
unsigned short T1_degC_x8;

short H0_T0_OUT;
short H1_T0_OUT;
short T0_OUT;
short T1_OUT;

float T0_DegC_cal;
float T1_DegC_cal;
float H0_RH_cal;
float H1_RH_cal;

#ifdef PRESSURE_DRV_I2C
void HTS221_i2cDriverInit( HSENSOR_InitTypeDef *hts221, I2C_HandleTypeDef *i2c, uint8_t Address )
{
	hts221->hts221_i2c = i2c;
	hts221->Address = Address;
}
#endif

void HTS221_I2C_Register_Read( HSENSOR_InitTypeDef *hts221, uint8_t regAddress, uint8_t *regval, uint8_t nob )
{
	uint8_t x;

	if( nob == 1 )
	{
		HAL_I2C_Mem_Read( hts221->hts221_i2c, (((hts221->Address) << 1) | 0x01), regAddress, 1, regval, 1, HTS221_I2C_TIMEOUT );
	}

	for ( x = 0; x < nob; x++ )
	{
		HAL_I2C_Mem_Read( hts221->hts221_i2c, (((hts221->Address) << 1) | 0x01), regAddress + x, 1, regval + x, 1, HTS221_I2C_TIMEOUT );
	}

}

void HTS221_I2C_Register_Write( HSENSOR_InitTypeDef *hts221, uint8_t regAddress, uint8_t *regval, uint8_t nob )
{
	uint8_t x;
	uint8_t *val;

	if( nob == 1 )
	{
		val = regval;
		HAL_I2C_Mem_Write( hts221->hts221_i2c, ((hts221->Address) << 1), regAddress, 1, val, 1, HTS221_I2C_TIMEOUT );
	}
	else
	{
		for ( x = 0; x < nob; x++ )
		{
			val = regval + x;
			HAL_I2C_Mem_Write( hts221->hts221_i2c, ((hts221->Address) << 1), regAddress + x, 1, val, 1, HTS221_I2C_TIMEOUT );
		}
	}
}

unsigned char HTS221_I2C_Who_Am_I( HSENSOR_InitTypeDef *hts221 )
{
	unsigned char who_am_i[1];

	HTS221_I2C_Register_Read( hts221, HTS221_WHO_AM_I, &who_am_i[0], 1 );

	if( who_am_i[0] == 0xBC )
	{
		return HTS221_OK;
	}
	else
	{
		return HTS221_ERROR;
	}
}

unsigned char HTS221_I2C_Init( HSENSOR_InitTypeDef *hts221 )
{

	unsigned char RegVal[3];

	if( HTS221_I2C_Who_Am_I( hts221 ) )
		return HTS221_ERROR;

	RegVal[0] = AVGT_16 | AVGH_32;
	HTS221_I2C_Register_Write( hts221, HTS221_AV_CONF, &RegVal[0], 1 );

//	RegVal[0] = PD_ACTIVE_MODE | BDU_CONTINUOUS_UPDATE_DISABLE | ODR_1HZ; //dla CR1
	RegVal[0] = PD_ACTIVE_MODE | BDU_CONTINUOUS_UPDATE_DISABLE | ODR_OS; //dla CR1
	RegVal[1] = BOOT_NORMAL_MODE | HEATER_DISABLE | ONE_SHOT_DISABLE; //dla CR2
	RegVal[2] = DRDY_H_L_ACTIVE_HIGH | PP_OD_PP | DRDY_EN_ENABLE; //dla CR3

	HTS221_I2C_Register_Write( hts221, HTS221_CTRL_REG1, &RegVal[0], 3 );

	HTS221_I2C_Calib( hts221 );

	HTS221_I2C_Register_Read( hts221, HTS221_CTRL_REG1, &RegVal[0], 1 );

	RegVal[0] = RegVal[0] & 0x87;
//	if (RegVal[0] == (PD_ACTIVE_MODE | BDU_CONTINUOUS_UPDATE_DISABLE | ODR_1HZ)) {
	if( RegVal[0] == (PD_ACTIVE_MODE | BDU_CONTINUOUS_UPDATE_DISABLE | ODR_OS) )
	{
		return HTS221_OK;
	}
	else
	{
		return HTS221_ERROR;
	}

}

void HTS221_I2C_SetOneShot( HSENSOR_InitTypeDef *hts221 )
{

	unsigned char RegVal;
	RegVal = BOOT_NORMAL_MODE | HEATER_DISABLE | ONE_SHOT_ENABLE; //dla CR2

	HTS221_I2C_Register_Write( hts221, HTS221_CTRL_REG2, &RegVal, 1 );
}

void HTS221_I2C_Calib( HSENSOR_InitTypeDef *hts221 )
{

	uint8_t cal_data[16];

	HTS221_I2C_Register_Read( hts221, HTS221_H0_RH_X2, &cal_data[0], 16 );

	H0_rH_x2 = cal_data[0];
	H1_rH_x2 = cal_data[1];
	T0_degC_x8 = ((cal_data[5] & 0x03) << 8) + cal_data[2];
	T1_degC_x8 = ((cal_data[5] & 0x0C) << 6) + cal_data[3];

	H0_T0_OUT = (cal_data[7] << 8) + cal_data[6];
	H1_T0_OUT = (cal_data[11] << 8) + cal_data[10];
	T0_OUT = (cal_data[13] << 8) + cal_data[12];
	T1_OUT = (cal_data[15] << 8) + cal_data[14];

	if( H0_T0_OUT & 0x8000 )
		H0_T0_OUT = -1 * (0x8000 - (0x7fff & H0_T0_OUT));
	if( H1_T0_OUT & 0x8000 )
		H1_T0_OUT = -1 * (0x8000 - (0x7fff & H1_T0_OUT));
	if( T0_OUT & 0x8000 )
		T0_OUT = -1 * (0x8000 - (0x7fff & T0_OUT));
	if( T1_OUT & 0x8000 )
		T1_OUT = -1 * (0x8000 - (0x7fff & T1_OUT));

	T0_DegC_cal = (float)T0_degC_x8 / 8;
	T1_DegC_cal = (float)T1_degC_x8 / 8;
	H0_RH_cal = (float)H0_rH_x2 / 2;
	H1_RH_cal = (float)H1_rH_x2 / 2;
}

uint8_t HTS221_I2C_GetStatus( HSENSOR_InitTypeDef *hts221 )
{

	uint8_t status_data[1];

	HTS221_I2C_Register_Read( hts221, HTS221_STATUS_REG, &status_data[0], 1 );

	if( status_data[0] == 0x03 )
	{
		return 1;
	}

	return 0;
}

void HTS221_I2C_Read_Temp_Humi( HSENSOR_InitTypeDef *hts221, float *pTemp, float *pHumi )
{

	unsigned char sensor_data[4];
	short H_OUT;
	short T_OUT;

	sensor_data[0] = 0;

	while( !(sensor_data[0] & 0x03) )
	{
		HTS221_I2C_Register_Read( hts221, HTS221_STATUS_REG, &sensor_data[0], 1 );
	}

	HTS221_I2C_Register_Read( hts221, HTS221_HUMIDITY_OUT_L, &sensor_data[0], 4 );

	H_OUT = (sensor_data[1] << 8) + sensor_data[0];
	T_OUT = (sensor_data[3] << 8) + sensor_data[2];

	if( H_OUT & 0x8000 )
		H_OUT = -(0x8000 - (0x7fff & H_OUT));
	if( T_OUT & 0x8000 )
		T_OUT = -(0x8000 - (0x7fff & T_OUT));

	*pTemp = HTS221_I2C_Linear_Interpolation( T0_OUT, T0_DegC_cal, T1_OUT, T1_DegC_cal, T_OUT );
	*pHumi = HTS221_I2C_Linear_Interpolation( H0_T0_OUT, H0_RH_cal, H1_T0_OUT, H1_RH_cal, H_OUT );

	if( ((int)*pHumi > HTS221_MaxHumi - 1) | ((int)*pHumi == -72) )
		*pHumi = HTS221_MaxHumi;
	if( (int)*pHumi < HTS221_MinHumi )
		*pHumi = HTS221_MinHumi;
	if( (int)*pTemp > HTS221_MaxTemp - 1 )
		*pTemp = HTS221_MaxTemp;
	if( (int)*pTemp < HTS221_MinTemp )
		*pTemp = HTS221_MinTemp;
}

float HTS221_I2C_Linear_Interpolation( short x0, float y0, short x1, float y1, float mes )
{
	float a = (float)((y1 - y0) / (x1 - x0));
	float b = (float)-a * x0 + y0;
	float cal = (float)a * mes + b;
	return cal;
}


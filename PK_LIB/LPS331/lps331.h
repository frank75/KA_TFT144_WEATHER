/**
 ******************************************************************************
 * @file		: lps331.h
 * @brief		: LPS331 pressure sensor library
 *
 * Created on	: Jul 6, 2025
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 ******************************************************************************
 */

#ifndef INC_LPS331_H_
#define INC_LPS331_H_

#include "psensor.h"

//#define T_PRESSURE_P    const uint8_t*

//#define   PRESSURE_DRV_SPI
#define PRESSURE_DRV_I2C

#define PRESSURE_I2C_SELECT				0
#define PRESSURE_SPI_SELECT				1

#define PRESSURE_REF_P_XLB				0x08                 //  Reference pressure  (LSB)
#define PRESSURE_REF_P_LSB				0x09                 //  Reference pressure  (middle)
#define PRESSURE_REF_P_MSB				0x0A                 //  Reference pressure  (MSB)

#define PRESSURE_DEVICE_ID_REG			0x0F                 //  Device identification

#define PRESSURE_RES_CONFIG				0x10                 //  Pressure resolution
#define PRESSURE_DEFAULT_CONFIG			0xFA                 //  Pressure resolution default value

#define PRESSURE_CTRL_REG1				0x20                 //  Control register 1
#define PRESSURE_CTRL_REG2				0x21                 //  Control register 2
#define PRESSURE_CTRL_REG3				0x22                 //  Control register 3

#define PRESSURE_INT_CFG_REG			0x23                 //  Interrupt configuration
#define PRESSURE_INT_SOURCE_REG			0x24                 //  Interrupt source

#define PRESSURE_THS_P_LSB_REG			0x25                 //  Treshold pressure (LSB)
#define PRESSURE_THS_P_MSB_REG			0x26                 //  Treshold pressure (MSB)

#define PRESSURE_STATUS_REG				0x27                 //  Status register

#define PRESSURE_PRESS_POUT_XLB_REH		0x28                 //  Pressure data (LSB)
#define PRESSURE_PRESS_OUT_LSB			0x29                 //  Pressure data (middle)
#define PRESSURE_PRESS_OUT_MSB			0x2A                 //  Pressure data (MSB)

#define PRESSURE_TEMP_OUT_LSB			0x2B                 //  Temperature data (LSB)
#define PRESSURE_TEMP_OUT_MSB			0x2C                 //  Temperature data (MSB)

#define PRESSURE_AMP_CTRL				0x30                 //  Analog front ned control

//#define PRESSURE_I2C_ADDRESS_0			0x5C
//#define PRESSURE_I2C_ADDRESS_1			0x5D                 //  Slave address

#define LPS331_I2C_TIMEOUT 1000

void pressure_i2cDriverInit( PSENSOR_InitTypeDef *lps331, I2C_HandleTypeDef *i2c, uint8_t Address );

/**
 * @brief Generic write the byte of data function
 *
 * @param[in] regAddress                Register address
 *
 * @param[in] writeData                 Byte of data to write
 *
 * Function write the 8-bit data to the
 * target 8-bit register address of LPS331AP sensor on Pressure click board.
 */
void pressure_writeData( PSENSOR_InitTypeDef *lps331, uint8_t regAddress, uint8_t writeData );

/**
 * @brief Generic read the byte of data function
 *
 * @param[in] regAddress                Register address
 *
 * @return
 * 8-bit read data
 *
 * Function read the 8-bit data from the
 * target 8-bit register address of LPS331AP sensor on Pressure click board.
 */
uint8_t pressure_readData( PSENSOR_InitTypeDef *lps331, uint8_t regAddress );

/**
 * @brief Device ID read function
 *
 * @return
 * 8-bit read ID value
 *
 * Function read the 8-bit ID value from the
 * target 8-bit _PRESSURE_DEVICE_ID_REG register of LPS331AP sensor on Pressure click board.
 */
uint8_t pressure_readID( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Set configuration function
 *
 * @param[in] configVal                 8-bit configuratio value
 *
 * Function set configuration by write 8-bit configVal data to the
 * target 8-bit _PRESSURE_RES_CONFIG register of LPS331AP sensor on Pressure click board.
 */
void pressure_setConfiguration( PSENSOR_InitTypeDef *lps331, uint8_t configVal );

/**
 * @brief Get configuration function
 *
 * @return
 * 8-bit read configuratio value
 *
 * Function get configuration by rad 8-bit config data from the
 * target 8-bit _PRESSURE_RES_CONFIG register of LPS331AP sensor on Pressure click board.
 */
uint8_t pressure_getConfiguration( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Enable the device function
 *
 * Function enable the device by set bit7 to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
void pressure_enable( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Disable the device function
 *
 * Function disable the device by clear bit7 to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
void pressure_powerDown( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Set output data rate function
 *
 * @param[in] outDataRate
 * - 0 : Pressure : One shot; Temperature : One shot
 * - 1 : Pressure : 1 Hz    ; Temperature : 1 Hz
 * - 2 : Pressure : 7 Hz    ; Temperature : 1 Hz
 * - 3 : Pressure : 12.5 Hz ; Temperature : 1 Hz
 * - 4 : Pressure : 25 Hz   ; Temperature : 1 Hz
 * - 5 : Pressure : 7 Hz    ; Temperature : 7 Hz
 * - 6 : Pressure : 12.5 Hz ; Temperature : 12.5 Hz
 * - 7 : Pressure : 25 Hz   ; Temperature : 25 Hz
 *
 * Function set output data rate by write output data rate value to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
void pressure_setOutputDataRate( PSENSOR_InitTypeDef *lps331, uint8_t outDataRate );

/**
 * @brief Enable interrupt function
 *
 * Function enable interrupt circuit by set bit3 to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
void pressure_enableInterruptCircuit( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Disable interrupt function
 *
 * Function disable interrupt circuit by clear bit3 to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
void pressure_disableInterrupt( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Enable block data update function
 *
 * Function enable interrupt circuit by set bit2 to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
void pressure_blockDataUpdate( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Disable block data - continuous update function
 *
 * Function disable block data - continuous update circuit by clear bit2 to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
void pressure_unblockDataUpdate( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Delta pressure enable function
 *
 * Function enable delta pressure by set bit1 to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
void pressure_enableDeltaPressure( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Delta pressure disable function
 *
 * Function disable delta pressure by clear bit1 to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
void pressure_disableDeltaPressure( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief SPI serial interface mode function
 *
 * @param[in] wireInterface
 * - 3 : 3-wire interface
 * - 3 : 4-wire interface;
 *
 * Function SPI serial interface mode by write wireInterface value to the
 * target 8-bit _PRESSURE_CTRL_REG1 register of LPS331AP sensor on Pressure click board.
 */
//void pressure_spiSerialInterfaceMode( uint8_t wireInterface );
/**
 * @brief Reboot memory content mode function
 *
 * @param[in] rmMode
 * - 0 : normal mode;
 * - 3 : reboot memory content;
 *
 * Function reboot memory content mode by write rmMode value to the
 * target 8-bit _PRESSURE_CTRL_REG2 register of LPS331AP sensor on Pressure click board.
 */
void pressure_rebootMemoryMode( PSENSOR_InitTypeDef *lps331, uint8_t rmMode );

/**
 * @brief Software reset function
 *
 * Function software reset by set bit2 to the
 * target 8-bit _PRESSURE_CTRL_REG2 register of LPS331AP sensor on Pressure click board.
 */
void pressure_softReset( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Set interrupt configuration function
 *
 * @param[in] intConfigVal
 * 8-bit interrupt configuration value:
 * - [ bit2 ] : Latch Interrupt request into INT_SOURCE register ( Default value: 0 )
 *            - 0 : interrupt request not latched;
 *            - 1 : interrupt request latched;
 * - [ bit1 ] : Enable interrupt generation on differential pressure low event ( Default value: 0 )
 *            - 0 : disable interrupt request;
 *            - 1 : enable interrupt request on measured differential pressure value lower than preset threshold;
 * - [ bit0 ] : Enable interrupt generation on differential pressure high event ( Default value: 0 )
 *            - 0 : disable interrupt request;
 *            - 1 : enable interrupt request on measured differential pressure value higher than preset threshold
 *
 * Function set interrupt configuration by write intConfigVal value to the
 * target 8-bit _PRESSURE_INT_CFG_REG register of LPS331AP sensor on Pressure click board.
 */
void pressure_setInterruptConfig( PSENSOR_InitTypeDef *lps331, uint8_t intConfigVal );

/**
 * @brief Get interrupt configuration function
 *
 * @return
 * 8-bit interrupt configuration value
 *
 * Function get interrupt configuration by read value from the
 * target 8-bit _PRESSURE_INT_CFG_REG register of LPS331AP sensor on Pressure click board.
 */
uint8_t pressure_getInterruptConfig( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Default configuration function
 *
 * @return
 * - 0 : ERROR configuration;
 * - 1 : OK;
 *
 * Function set default configuration by write default configuration value to the
 * target 8-bit _PRESSURE_RES_CONFIG, _PRESSURE_CTRL_REG1 and _PRESSURE_CTRL_REG1 register
 * of LPS331AP sensor on Pressure click board.
 */
uint8_t pressure_defaultCofig( PSENSOR_InitTypeDef *lps331 );

/**
 * @brief Get pressure function
 *
 * @return
 * float pressure in mbar
 *
 * Function get pressure by read pressure data form the
 * target 8-bit _PRESSURE_PRESS_OUT_MSB, _PRESSURE_PRESS_OUT_LSB and _PRESSURE_PRESS_POUT_XLB_REH register
 * of LPS331AP sensor on Pressure click board
 * and convert that data to pressure in mbar.
 */
float pressure_getPressure();

/**
 * @brief Get temperature in degrees Celsius function
 *
 * @return
 * float temperature in degrees Celsius
 *
 * Function get temperature by read temperature data form the
 * target 8-bit _PRESSURE_TEMP_OUT_MSB and _PRESSURE_TEMP_OUT_LSB register
 * of LPS331AP sensor on Pressure click board
 * and convert that data to temperature in degrees Celsius.
 */
float pressure_getTemperature();

#endif /* INC_LPS331_H_ */

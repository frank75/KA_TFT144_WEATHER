#ifndef __STLM75_H
#define __STLM75_H

#ifdef __cplusplus
 extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "../Common/tsensor.h"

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

void STLM75_Init(TSENSOR_InitTypeDef *stlm75, I2C_HandleTypeDef *i2c,
		uint8_t Address);
uint8_t STLM75_IsReady(uint16_t DeviceAddr, uint32_t Trials);

/* Sensor Request Functions */
uint8_t STLM75_ReadStatus(uint16_t DeviceAddr);

uint16_t STLM75_ReadUncompTemp(TSENSOR_InitTypeDef *stlm75);
float STLM75_GetTemp(TSENSOR_InitTypeDef *stlm75);

/* Temperature Sensor driver structure */
extern TSENSOR_DrvTypeDef Stlm75Drv;

/* Temperature Sensor IO functions */
void TSENSOR_IO_Init(void);
void TSENSOR_IO_Write(uint16_t DevAddress, uint8_t *pBuffer, uint8_t WriteAddr,
		uint16_t Length);
void TSENSOR_IO_Read(uint16_t DevAddress, uint8_t *pBuffer, uint8_t ReadAddr,
		uint16_t Length);
uint16_t TSENSOR_IO_IsDeviceReady(uint16_t DevAddress, uint32_t Trials);

//void Write8(TSENSOR_InitTypeDef *stlm75, uint8_t Register, uint8_t Value);
//void Write16(TSENSOR_InitTypeDef *stlm75, uint8_t Register, uint16_t Value);
//
//uint8_t Read8(TSENSOR_InitTypeDef *stlm75, uint8_t Register);
//uint16_t Read16(TSENSOR_InitTypeDef *stlm75, uint8_t Register);

#ifdef __cplusplus
 }
#endif

#endif


/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "STLM75/stlm75.h"
#include "LPS331/lps331.h"
#include "HTS221/HTS221_i2c_lib.h"
#include "TSL2572/TSL2572.h"
#include "TFT_ST7735/TFT_ST7735.h"
/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TFT_CS_Pin GPIO_PIN_10
#define TFT_CS_GPIO_Port GPIOB
#define Kl_USER_Pin GPIO_PIN_12
#define Kl_USER_GPIO_Port GPIOB
#define LED_RGB_B_Pin GPIO_PIN_13
#define LED_RGB_B_GPIO_Port GPIOB
#define LED_RGB_R_Pin GPIO_PIN_14
#define LED_RGB_R_GPIO_Port GPIOB
#define LED_RGB_G_Pin GPIO_PIN_15
#define LED_RGB_G_GPIO_Port GPIOB
#define TFT_DC_Pin GPIO_PIN_15
#define TFT_DC_GPIO_Port GPIOA
#define TFT_RST_Pin GPIO_PIN_4
#define TFT_RST_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#define DISPLAY_WIDTH 	(LCD_WIDTH)
#define DISPLAY_HEIGHT 	(LCD_HEIGHT)
#define DISPLAY_DEPTH 	16

#define LM75_ADDRESS (0x48)
#define LPS331_ADDRESS (0x5D)
#define HTS221_ADDRESS (0x5F)
#define TSL2572_ADDRESS (0x39)

extern  TSENSOR_InitTypeDef Stlm75;
extern  PSENSOR_InitTypeDef Lps331;
extern  HSENSOR_InitTypeDef Hts221;
extern  ALSSENSOR_InitTypeDef tsl2572;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

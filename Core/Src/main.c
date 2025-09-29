/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "i2c.h"
#include "spi.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdio.h>

#include "hagl.h"
//#include "font6x9.h"
#include "rgb565.h"

#include "FOR_HAGL/metaballs.h"
#include "FOR_HAGL/rotozoom.h"
#include "FOR_HAGL/plasma.h"

#include "Adafruit_GFX/PK_Adafruit_GFX.h"
#include "Adafruit_GFX/gfxfont.h"

#include "UTILS/utils.h"
#include "PK_Soft_Timers/soft_timers.h"

#include "Common/tsensor.h"
#include "STLM75/stlm75.h"
#include "LPS331/lps331.h"
#include "HTS221/HTS221_i2c_lib.h"
#include "TSL2572/TSL2572.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

uint32_t Tick_LD2;

TSENSOR_InitTypeDef Stlm75;
PSENSOR_InitTypeDef Lps331;
HSENSOR_InitTypeDef Hts221;
ALSSENSOR_InitTypeDef tsl2572;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_NVIC_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_USART2_UART_Init();
  MX_SPI1_Init();

  /* Initialize interrupts */
  MX_NVIC_Init();
  /* USER CODE BEGIN 2 */

// Katody diod na KA-NUCLEO anody diod podłączone sa do zasilania, więc zapalamy je podając
// na port stan niski, a gasimy stanem wysokim.
// Zeby je zgasic podajemy stani wysoki na wyjscia GPIO

  HAL_GPIO_WritePin(LED_RGB_R_GPIO_Port, LED_RGB_R_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(LED_RGB_G_GPIO_Port, LED_RGB_G_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(LED_RGB_B_GPIO_Port, LED_RGB_B_Pin, GPIO_PIN_SET);
// lub
//  HAL_GPIO_WritePin(LED_RGB_R_GPIO_Port, LED_RGB_R_Pin|LED_RGB_G_Pin|LED_RGB_B_Pin, GPIO_PIN_SET);
// lub przez rejest BSR
//  LED_RGB_R_GPIO_Port->BSRR = (LED_RGB_R_Pin|LED_RGB_G_Pin|LED_RGB_B_Pin) << 16; // w stan niski
//	LED_RGB_R_GPIO_Port->BSRR = (LED_RGB_R_Pin | LED_RGB_G_Pin | LED_RGB_B_Pin); // w stan wysoki

  printf("Program starting...\n");

  ST7735_init(&hspi1);

  GFX_Init(LCD_WIDTH, LCD_HEIGHT);

  HAL_Delay(500);

  uint8_t y = 25;
  uint8_t x = 10;
  const uint8_t lw = 18;

  GFX_drawRect(2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, CYAN);

  InfoToGFX("Czujniki:", x, y, WHITE );
  GFX_display();
  HAL_Delay(1000);

  y += lw;
  InfoToGFX("TFT_ST7735", x, y, WHITE);
  GFX_display();

  STLM75_Init(&Stlm75, &hi2c1, LM75_ADDRESS);
  HAL_Delay(1000);

  y += lw;
  InfoToGFX("STLM75 OK", x, y, WHITE );
  GFX_display();
  HAL_Delay(1000);

  y += lw;
  pressure_i2cDriverInit(&Lps331, &hi2c1, LPS331_ADDRESS);
  if (pressure_defaultCofig(&Lps331) == 1)
  {
	  printf("LPS331 OK\n");
	  InfoToGFX("LPS331 OK", x, y, WHITE );
  }
  else
  {
	  printf("LPS331 ERR\n");
	  InfoToGFX("LPS331 ERR", x, y, RED );
  }
  GFX_display();
  HAL_Delay(1000);

  y += lw;
  HTS221_i2cDriverInit(&Hts221, &hi2c1, HTS221_ADDRESS);
  if (HTS221_I2C_Init(&Hts221))
  {
	  printf("HTS221 ERR\n");
	  InfoToGFX("HTS221 ERR", x, y, RED);
  }
  else
  {
	  printf("HTS221 OK\n");
	  InfoToGFX("HTS221 OK", x, y, WHITE);
  }
  GFX_display();
  HAL_Delay(1000);

  y += lw;
  uint8_t als_status = ALS_init( &tsl2572 );
  if (als_status == 0)
  {
	  printf("TSL2572 OK\n");
	  InfoToGFX("TSL2572 OK", x, y, WHITE);
  }
  else
  {
	  printf("TSL2572 ERR\n");
	  InfoToGFX("TSL2572 ERR", x, y, RED);
  }
  GFX_display();

//  HAL_Delay(500);
//  Info_Text_GFX();

//  HAL_Delay(1000);
//  Demo_Text();

  HAL_Delay(2000);

  soft_timers_init();

//  soft_timers_timer_set(0, 1000, 1, timer_oled);
  soft_timers_timer_set(0, 2000, 1, timer_sensors);
  soft_timers_timer_set(1, 1000, 1, timer_tft);

  HAL_Delay(500);



  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	while (1)
	{
		soft_timers_event(-1);

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	}
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 100;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief NVIC Configuration.
  * @retval None
  */
static void MX_NVIC_Init(void)
{
  /* DMA1_Stream1_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Stream1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Stream1_IRQn);
  /* I2C1_EV_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(I2C1_EV_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(I2C1_EV_IRQn);
}

/* USER CODE BEGIN 4 */


void HAL_SYSTICK_Callback(void)
{
	soft_timers_update_ticks();
}


void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if (hspi == &hspi1)
	{
		ST7735_transfer_done();
	}
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

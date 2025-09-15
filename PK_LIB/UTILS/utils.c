/*
 * utils.c
 *
 *  Created on: Sep 12, 2025
 *      Author: frank75
 */
#include "main.h"
#include "usart.h"

#include <stdio.h>
#include <wchar.h>
#include <string.h>
//#include "stdlib.h"

#include "hagl.h"
#include "font6x9.h"
#include "rgb565.h"

#include "PK_Soft_Timers/soft_timers.h"

static float Temperatura = 0.0;
static float Pressure = 0.0;

float tempCelsius, humi;

uint8_t humi_timer_cnt = 0;


#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif /* __GNUC__ */

/* Direct printf to output somewhere */
PUTCHAR_PROTOTYPE
{
  /* Place your implementation of fputc here */
  /* e.g. write a character to the USART2 and Loop until the end of transmission */
  HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);

  return ch;
}


void Info_Text()
{

	ST7735_clear_display();
//	ST7735_copy();

	hagl_draw_rectangle(2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, WHITE);

	uint8_t y = 15;
	uint8_t x = 45;

	hagl_put_text(L"STARTING", x, y, WHITE, font6x9);
	ST7735_copy();
	HAL_Delay(1000);

	y += 15;
	hagl_put_text(L"TFT_ST7735", x, y, WHITE, font6x9);
	ST7735_copy();
	HAL_Delay(1000);

	y += 15;
	hagl_put_text(L"STLM75", x, y, WHITE, font6x9);
	ST7735_copy();
	HAL_Delay(1000);

	y += 15;
	hagl_put_text(L"LPS331", x, y, WHITE, font6x9);
	ST7735_copy();
	HAL_Delay(1000);

	y += 15;
	hagl_put_text(L"HTS221", x, y, WHITE, font6x9);
	ST7735_copy();
	HAL_Delay(1000);

//	ST7735_copy();
}

void Demo_Text()
{
	ST7735_clear_display();

	hagl_draw_rectangle(2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, WHITE);

	// Write text on the screen
	uint8_t y = 15;
	uint8_t x = 45;

	hagl_put_text(L"RED", 		x, y, RED, font6x9);
	y += 15;
	hagl_put_text(L"GREEN", 	x, y, GREEN, font6x9);
	y += 15;
	hagl_put_text(L"BLUE", 		x, y, BLUE, font6x9);
	y += 15;
	hagl_put_text(L"YELLOW", 	x, y, YELLOW, font6x9);
	y += 15;
	hagl_put_text(L"MAGNETA", 	x, y, MAGENTA, font6x9);
	y += 15;
	hagl_put_text(L"CYAN", 		x, y, CYAN, font6x9);
	y += 15;
	hagl_put_text(L"WHITE", 	x, y, WHITE, font6x9);

	ST7735_copy();
}

#define MB_BUFFER_SIZE 100

void Display_Temp(float Temp)
{
	wchar_t wcs[MB_BUFFER_SIZE];
	char mbs[MB_BUFFER_SIZE];
	char *ptr = mbs;
	int length;

	sprintf(mbs, "Temp: %.1f C", Temp);

	//Konwersja z char do wchar_t
	length = mbsrtowcs(wcs, (const char**)&ptr, MB_BUFFER_SIZE, NULL);
	wcs[length] = L'\0';

	//Na terminal
	printf("Temp: %.1f C\n", Temp);

	//Na display
	ST7735_clear_display();

	hagl_draw_rectangle(2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, WHITE);

	hagl_put_text( wcs, 25, 15, YELLOW, font6x9);

//	ST7735_copy();
}


void Display_Pressure(float Press)
{
	wchar_t wcs[MB_BUFFER_SIZE];
	char mbs[MB_BUFFER_SIZE];
	char *ptr = mbs;
	int length;

	sprintf(mbs, "Press: %.0f hPa", Press);

	//Konwersja z char do wchar_t
	length = mbsrtowcs(wcs, (const char**)&ptr, MB_BUFFER_SIZE, NULL);
	wcs[length] = L'\0';

	//Na terminal
	printf("Press: %.0f hPa\n", Press);

	//Na display
//	ST7735_clear_display();
//
//	hagl_draw_rectangle(2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, WHITE);
//
	hagl_put_text( wcs, 25, 30, YELLOW, font6x9);
//
//	ST7735_copy();
}


void Display_Humi(float humi)
{
	wchar_t wcs[MB_BUFFER_SIZE];
	char mbs[MB_BUFFER_SIZE];
	char *ptr = mbs;
	int length;

	sprintf(mbs, "Humi: %d %c ", (int)humi, '%');

	//Konwersja z char do wchar_t
	length = mbsrtowcs(wcs, (const char**)&ptr, MB_BUFFER_SIZE, NULL);
	wcs[length] = L'\0';

	//Na terminal
	printf("Humi: %d %c \n", (int)humi, '%');

	//Na display
//	ST7735_clear_display();

//	hagl_draw_rectangle(2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, WHITE);

	hagl_put_text( wcs, 25, 45, YELLOW, font6x9);

	ST7735_copy();

}


void timer_sensors(stimer_t *stmr)
{

	if (Stlm75.stlm75_i2c->State == HAL_I2C_STATE_READY)
	{
		Temperatura = STLM75_GetTemp(&Stlm75);
	}

//	Temperatura = pressure_getTemperature(&Lps331);

	if (Lps331.lps331_i2c->State == HAL_I2C_STATE_READY)
	{
		Pressure = pressure_getPressure(&Lps331);
	}

	if (Hts221.hts221_i2c->State == HAL_I2C_STATE_READY)
	{
		HTS221_I2C_SetOneShot(&Hts221);
		humi_timer_cnt++;
	}

	if ((Hts221.hts221_i2c->State == HAL_I2C_STATE_READY)
			&& (HTS221_I2C_GetStatus(&Hts221)))
	{
		HTS221_I2C_Read_Temp_Humi(&Hts221, &tempCelsius, &humi);
	}

	Display_Temp(Temperatura);
	Display_Pressure(Pressure);
	Display_Humi(humi);

}


void timer_tft(stimer_t *stmr)
{
	char buffor[20];

//	HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);

//	SSD1306_Clear(BLACK);
	ST7735_clear_display();

	hagl_draw_rectangle(2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, WHITE);

	sprintf(buffor, "%.1f C", Temperatura);

	// Write text on the screen
	uint8_t y = 15;
	uint8_t x = 45;

	hagl_put_text((wchar_t *)buffor, x, y, RED, font6x9);

	printf("%s\n", buffor);

	ST7735_copy();

//	GFX_setCursor(20, 5);
//	GFX_puts(buffor);
//
//	sprintf(buffor, "%.0f hPa", Pressure);
//
//	GFX_setCursor(20, 25);
//	GFX_puts(buffor);
//
////	sprintf(buffor, "T: %+-2d.%d%cC ", (int)tempCelsius, tmp_uchar, (char)1);
//	sprintf(buffor, "%d %c ", (int) humi, '%');
//
//	GFX_setCursor(20, 45);
//	GFX_puts(buffor);
//
//	SSD1306_Display();

}


float Get_Temperatura()
{
	return Temperatura;
}

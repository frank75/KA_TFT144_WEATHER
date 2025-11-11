/**
 ******************************************************************************
 * @file		: TFT_ST7735.c
 * @brief		: TFT 1.44' with ST7735 driver library
 *
 * Created on	: Nov 1, 2022
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 ******************************************************************************
 */

#ifndef INC_TFT_ST7735_H_
#define INC_TFT_ST7735_H_

#include "main.h"
#include <stdbool.h>

#define LCD_WIDTH	128
#define LCD_HEIGHT	128

#define LCD_OFFSET_X  3
#define LCD_OFFSET_Y  2

//Definicje kolorów z odwróconą kolejnością bajtów

#define BLACK			0x0000
//#define RED			0x00f8
#define RED       		0x1f00
#define GREEN			0xe007
//#define BLUE			0x1f00
#define BLUE			0x00f8
//#define YELLOW		0xe0ff
#define YELLOW			0xff07
#define MAGENTA			0x1ff8
//#define CYAN			0xff07
#define CYAN			0xe0ff
#define WHITE			0xffff

/*
 #define BLACK     0x0000U
 //#define RED       0xf800U
 #define RED       0x001fU
 #define GREEN     0x07e0U
 //#define BLUE      0x001fU
 #define BLUE      0xf800U
 #define YELLOW    0xffe0U
 #define MAGENTA   0xf81fU
 #define CYAN      0x07ffU
 #define WHITE     0xffffU
 */

void ST7735_DrawPixel( int16_t x, int16_t y, uint16_t color );

void ST7735_init( SPI_HandleTypeDef *hspi );
void ST7735_fill_box( int x, int y, int width, int height, uint16_t color );
void ST7735_put_pixel( int x, int y, uint16_t color );
void ST7735_draw_image( int x, int y, int width, int height, const uint8_t *data );
void ST7735_draw_image_opt( int x, int y, int width, int height, const uint8_t *data );
void ST7735_draw_image_opt1( int x, int y, int width, int height, const uint8_t *data );
void ST7735_draw_image_opt3( int x, int y, int width, int height, const uint8_t *data );
void ST7735_clear_display( void );
void ST7735_copy( void );

void ST7735_transfer_done( void );
bool ST7735_is_busy( void );

#endif /* INC_TFT_ST7735_H_ */


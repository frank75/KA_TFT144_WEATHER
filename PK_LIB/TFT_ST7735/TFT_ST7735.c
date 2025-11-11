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
#include "main.h"
#include "spi.h"
#include "TFT_ST7735.h"

#define CMD(x)			((x) | 0x100)

#define ST7735_CS_LOW 		HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_RESET)
#define ST7735_CS_HIGH 		HAL_GPIO_WritePin(TFT_CS_GPIO_Port, TFT_CS_Pin, GPIO_PIN_SET)

#define ST7735_DC_LOW 		HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_RESET)
#define ST7735_DC_HIGH 		HAL_GPIO_WritePin(TFT_DC_GPIO_Port, TFT_DC_Pin, GPIO_PIN_SET)

#define ST7735_RST_LOW 		HAL_GPIO_WritePin(TFT_RST_GPIO_Port, TFT_RST_Pin, GPIO_PIN_RESET)
#define ST7735_RST_HIGH 	HAL_GPIO_WritePin(TFT_RST_GPIO_Port, TFT_RST_Pin, GPIO_PIN_SET)

#define ST7735S_SLPOUT			0x11
#define ST7735S_DISPOFF			0x28
#define ST7735S_DISPON			0x29
#define ST7735S_CASET			0x2a
#define ST7735S_RASET			0x2b
#define ST7735S_RAMWR			0x2c
#define ST7735S_MADCTL			0x36
#define ST7735S_COLMOD			0x3a
#define ST7735S_FRMCTR1			0xb1
#define ST7735S_FRMCTR2			0xb2
#define ST7735S_FRMCTR3			0xb3
#define ST7735S_INVCTR			0xb4
#define ST7735S_PWCTR1			0xc0
#define ST7735S_PWCTR2			0xc1
#define ST7735S_PWCTR3			0xc2
#define ST7735S_PWCTR4			0xc3
#define ST7735S_PWCTR5			0xc4
#define ST7735S_VMCTR1			0xc5
#define ST7735S_GAMCTRP1		0xe0
#define ST7735S_GAMCTRN1		0xe1

static uint16_t frame_buffer[LCD_WIDTH * LCD_HEIGHT];

static const uint16_t init_table[] =
{ CMD( ST7735S_FRMCTR1 ), 0x01, 0x2c, 0x2d, CMD( ST7735S_FRMCTR2 ), 0x01, 0x2c, 0x2d, CMD( ST7735S_FRMCTR3 ), 0x01, 0x2c, 0x2d, 0x01, 0x2c, 0x2d, CMD( ST7735S_INVCTR ), 0x07, CMD( ST7735S_PWCTR1 ), 0xa2, 0x02, 0x84, CMD( ST7735S_PWCTR2 ), 0xc5, CMD( ST7735S_PWCTR3 ), 0x0a, 0x00, CMD( ST7735S_PWCTR4 ), 0x8a, 0x2a, CMD( ST7735S_PWCTR5 ), 0x8a, 0xee, CMD( ST7735S_VMCTR1 ), 0x0e, CMD( ST7735S_GAMCTRP1 ), 0x0f, 0x1a, 0x0f, 0x18, 0x2f, 0x28, 0x20, 0x22, 0x1f, 0x1b, 0x23, 0x37, 0x00, 0x07, 0x02, 0x10, CMD( ST7735S_GAMCTRN1 ), 0x0f, 0x1b, 0x0f, 0x17, 0x33, 0x2c, 0x29, 0x2e, 0x30, 0x30, 0x39, 0x3f, 0x00, 0x07, 0x03, 0x10, CMD( 0xf0 ), 0x01, CMD( 0xf6 ), 0x00, CMD( ST7735S_COLMOD ), 0x05, CMD( ST7735S_MADCTL ), 0xa0, };

SPI_HandleTypeDef *Tft_hspi;

/*
 * Send command
 */
static void ST7735_cmd( uint8_t cmd )
{
	ST7735_DC_LOW;
	ST7735_CS_LOW;

	HAL_SPI_Transmit( Tft_hspi, &cmd, 1, HAL_MAX_DELAY );

	ST7735_CS_HIGH;
}

/*
 * Send data
 */
static void ST7735_data( uint8_t data )
{

	ST7735_DC_HIGH;
	ST7735_CS_LOW;

	HAL_SPI_Transmit( Tft_hspi, &data, 1, HAL_MAX_DELAY );

	ST7735_CS_HIGH;
}

/*
 * Send data16
 */
static void ST7735_data16( uint16_t value )
{
	ST7735_data( value >> 8 );
	ST7735_data( value );
}

/*
 * Send command or data
 */
static void ST7735_send( uint16_t value )
{
	if( value & 0x100 )
	{
		ST7735_cmd( value );
	}
	else
	{
		ST7735_data( value );
	}
}

/*
 * TFT Display initialization
 */
void ST7735_init( SPI_HandleTypeDef *hspi )
{
	Tft_hspi = hspi;

	ST7735_RST_LOW;
	HAL_Delay( 100 );

	ST7735_RST_HIGH;
	HAL_Delay( 100 );

	for ( int i = 0; i < sizeof(init_table) / sizeof(uint16_t); i++ )
	{
		ST7735_send( init_table[i] );
	}

	HAL_Delay( 200 );

	ST7735_cmd( ST7735S_SLPOUT );
	HAL_Delay( 120 );
	ST7735_cmd( ST7735S_DISPON );

	//After DISPON the contents of the old screen remained,
	//so clean it
	ST7735_clear_display();
	ST7735_copy();
}

/*
 * Set Window
 */
static void ST7735_set_window( int x, int y, int width, int height )
{
	ST7735_cmd( ST7735S_CASET );

	ST7735_data16( LCD_OFFSET_X + x );
	ST7735_data16( LCD_OFFSET_X + x + width - 1 );

	ST7735_cmd( ST7735S_RASET );

	ST7735_data16( LCD_OFFSET_Y + y );
	ST7735_data16( LCD_OFFSET_Y + y + height - 1 );
}

/*
 * Fill box
 */
void ST7735_fill_box( int x, int y, int width, int height, uint16_t color )
{
	ST7735_set_window( x, y, width, height );

	ST7735_cmd( ST7735S_RAMWR );

	for ( int i = 0; i < width * height; i++ )
	{
		ST7735_data16( color );
	}
}

/*
 void ST7735_put_pixel(int x, int y, uint16_t color)
 {
 ST7735_fill_box(x, y, 1, 1, color);
 }
 */

void ST7735_clear_display( void )
{
	for ( int i = 0; i < LCD_HEIGHT * LCD_WIDTH; i++ )
	{
		frame_buffer[i] = BLACK;
	}
}

/*
 * Put pixel with buffer screen
 */
void ST7735_put_pixel( int x, int y, uint16_t color )
{
	frame_buffer[x + y * LCD_WIDTH] = color;
}

void ST7735_DrawPixel( int16_t x, int16_t y, uint16_t color )
{
//	ST7735_put_pixel( (int)x, (int)y, color );
	frame_buffer[x + y * LCD_WIDTH] = color;
}

/*
 * Copy display buffer to display
 */
void ST7735_copy( void )
{
	ST7735_set_window( 0, 0, LCD_WIDTH, LCD_HEIGHT );

	ST7735_cmd( ST7735S_RAMWR );

	ST7735_DC_HIGH;
	ST7735_CS_LOW;

	/* without DMA
	 HAL_SPI_Transmit(Tft_hspi, (uint8_t*)frame_buffer, sizeof(frame_buffer), HAL_MAX_DELAY);
	 ST7735_CS_HIGH;
	 */

	// with DMA
	HAL_SPI_Transmit_DMA( Tft_hspi, (uint8_t*)frame_buffer, sizeof(frame_buffer) );
}

/*
 * Draw image
 */
void ST7735_draw_image( int x, int y, int width, int height, const uint8_t *data )
{
	ST7735_set_window( x, y, width, height );

	ST7735_cmd( ST7735S_RAMWR );

	for ( int i = 0; i < width * height * 2; i++ )
	{
		ST7735_data( data[i] );
	}
}

/*
 * Draw image on display
 */
void ST7735_draw_image_opt( int x, int y, int width, int height, const uint8_t *data )
{
	ST7735_set_window( x, y, width, height );

	ST7735_cmd( ST7735S_RAMWR );

	ST7735_DC_HIGH;
	ST7735_CS_LOW;

	/* Bez DMA
	 HAL_SPI_Transmit(Tft_hspi, (uint8_t*) data, width * height * 2,	HAL_MAX_DELAY);

	 ST7735_CS_HIGH;
	 */

	// Z DMA
	HAL_SPI_Transmit_DMA( Tft_hspi, (uint8_t*)data, width * height * 2 );

}

/*
 * Drew image
 */
void ST7735_draw_image_opt1( int x, int y, int width, int height, const uint8_t *data )
{

	ST7735_set_window( x, y, width, height );

	ST7735_cmd( ST7735S_RAMWR );

	ST7735_DC_HIGH;
	ST7735_CS_LOW;

	HAL_SPI_Transmit( Tft_hspi, (uint8_t*)data, width * height * 2, HAL_MAX_DELAY );

	ST7735_CS_HIGH;

}

/*
 * Draw image with buffering
 */
void ST7735_draw_image_opt3( int x, int y, int width, int height, const uint8_t *data )
{
	for ( int i = 0; i < width * height * 2; i += 2 )
	{
		//frame_buffer[x+(i/2)+y*width] = data[i+1] << 8 | data[i];

		int x1 = x + ((i / 2) % width);
		int y1 = y + ((i / 2) / width);

		frame_buffer[x1 + y1 * LCD_WIDTH] = data[i + 1] << 8 | data[i];

	}

	ST7735_copy();
}

/*
 * Transfer done
 */
void ST7735_transfer_done( void )
{
	ST7735_CS_HIGH;
}

/*
 * Check busy SPI
 */
bool ST7735_is_busy( void )
{
	if( HAL_SPI_GetState( Tft_hspi ) == HAL_SPI_STATE_BUSY )
	{
		return true;
	}
	else
	{
		return false;
	}
}

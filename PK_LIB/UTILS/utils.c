/**
 ******************************************************************************
 * @file		: utils.c
 * @brief		: Utilities functions
 *
 * Created on	: Sep 12, 2025
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 ******************************************************************************
 */
#include "main.h"
#include "usart.h"
#include "i2c.h"

#include <stdio.h>
#include <wchar.h>
#include <string.h>

#include "hagl.h"
#include "font6x9.h"
#include "rgb565.h"

#include "Adafruit_GFX/PK_Adafruit_GFX.h"
#include "Adafruit_GFX/gfxfont.h"

#include "Adafruit_GFX/fonts/FreeMono9pt7b.h"
#include "Adafruit_GFX/fonts/FreeMonoBold9pt7b.h"

#include "Adafruit_GFX/fonts/FreeSans9pt7b.h"
#include "Adafruit_GFX/fonts/FreeSansBold9pt7b.h"

#include "Adafruit_GFX/fonts/FreeSans8pt7b.h"
#include "Adafruit_GFX/fonts/FreeSansBold8pt7b.h"

#include "Adafruit_GFX/fonts/FreeSerif9pt7b.h"
#include "Adafruit_GFX/fonts/FreeSerifBold9pt7b.h"

#include "PK_Soft_Timers/soft_timers.h"

static float Temperatura = 0.0;
static float Pressure = 0.0;
static float TempCelsius = 0.0;
static float Humi = 0.0;
static float Lux = 0.0;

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
	HAL_UART_Transmit( &huart2, (uint8_t*)&ch, 1, HAL_MAX_DELAY );

	return ch;
}

void GFX_put_text( char *str, int x0, int y0, uint16_t color, const GFXfont *font )
{
	GFX_setFont( font );
	GFX_setTextColor( color );
	GFX_setTextColorBg( color, BLACK );
	GFX_setCursor( x0, y0 );
	GFX_puts( str );
}

void InfoToGFX( char *message, uint8_t x, uint8_t y, uint16_t color )
{
	GFX_put_text( message, x, y, color, &FreeSans8pt7b );
}

void Info_Text_GFX()
{
	GFX_clearDisplay( );

	GFX_drawRect( 2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, WHITE );

	uint8_t y = 25;
	uint8_t x = 15;
	const uint8_t lw = 18;

	GFX_put_text( "Czujniki:", x, y, WHITE, &FreeSans8pt7b );
	GFX_display( );
	HAL_Delay( 1000 );

	y += lw;
	GFX_put_text( "TFT_ST7735", x, y, WHITE, &FreeSans8pt7b );
	GFX_display( );
	HAL_Delay( 1000 );

	y += lw;
	GFX_put_text( "STLM75", x, y, WHITE, &FreeSans8pt7b );
	GFX_display( );
	HAL_Delay( 1000 );

	y += lw;
	GFX_put_text( "LPS331", x, y, WHITE, &FreeSans8pt7b );
	GFX_display( );
	HAL_Delay( 1000 );

	y += lw;
	GFX_put_text( "HTS221", x, y, WHITE, &FreeSans8pt7b );
	GFX_display( );
	HAL_Delay( 1000 );

	y += lw;
	GFX_put_text( "TSL2572", x, y, WHITE, &FreeSans8pt7b );
	GFX_display( );
	HAL_Delay( 1000 );
}

void Info_Text_Hagl()
{
	GFX_clearDisplay( );

	hagl_draw_rectangle( 2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, WHITE );

	uint8_t y = 15;
	uint8_t x = 45;

	hagl_put_text( L"STARTING", x, y, WHITE, font6x9 );
	GFX_display( );
	HAL_Delay( 1000 );

	y += 15;
	hagl_put_text( L"TFT_ST7735", x, y, WHITE, font6x9 );
	GFX_display( );
	HAL_Delay( 1000 );

	y += 15;
	hagl_put_text( L"STLM75", x, y, WHITE, font6x9 );
	GFX_display( );
	HAL_Delay( 1000 );

	y += 15;
	hagl_put_text( L"LPS331", x, y, WHITE, font6x9 );
	GFX_display( );
	HAL_Delay( 1000 );

	y += 15;
	hagl_put_text( L"HTS221", x, y, WHITE, font6x9 );
	GFX_display( );
	HAL_Delay( 1000 );

	y += 15;
	hagl_put_text( L"TSL2572", x, y, WHITE, font6x9 );
	GFX_display( );
	HAL_Delay( 1000 );

//	GFX_display( );
}

void Demo_Text()
{
	GFX_clearDisplay( );

	hagl_draw_rectangle( 2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, WHITE );

	// Write text on the screen
	uint8_t y = 15;
	uint8_t x = 45;

	hagl_put_text( L"RED", x, y, RED, font6x9 );
	y += 15;
	hagl_put_text( L"GREEN", x, y, GREEN, font6x9 );
	y += 15;
	hagl_put_text( L"BLUE", x, y, BLUE, font6x9 );
	y += 15;
	hagl_put_text( L"YELLOW", x, y, YELLOW, font6x9 );
	y += 15;
	hagl_put_text( L"MAGNETA", x, y, MAGENTA, font6x9 );
	y += 15;
	hagl_put_text( L"CYAN", x, y, CYAN, font6x9 );
	y += 15;
	hagl_put_text( L"WHITE", x, y, WHITE, font6x9 );

	GFX_display( );
}

#define MB_BUFFER_SIZE 100

void Display_Temp( uint8_t x, uint8_t y, float Temp )
{
//	wchar_t wcs[MB_BUFFER_SIZE];
	char mbs[MB_BUFFER_SIZE];
//	char *ptr = mbs;
//	int length;

	sprintf( mbs, "Temp: %.1f C", Temp );

	//Konwersja z char do wchar_t
//	length = mbsrtowcs(wcs, (const char**)&ptr, MB_BUFFER_SIZE, NULL);
//	wcs[length] = L'\0';

//Na terminal
	printf( "Temp: %.1f C\n", Temp );

	//Na display
	GFX_put_text( mbs, x, y, WHITE, &FreeSans8pt7b );
//	hagl_put_text( wcs, 25, 15, YELLOW, font6x9);
}

void Display_Pressure( uint8_t x, uint8_t y, float Press )
{
//	wchar_t wcs[MB_BUFFER_SIZE];
	char mbs[MB_BUFFER_SIZE];
//	char *ptr = mbs;
//	int length;

	sprintf( mbs, "Press: %.0f hPa", Press );

	//Konwersja z char do wchar_t
//	length = mbsrtowcs(wcs, (const char**)&ptr, MB_BUFFER_SIZE, NULL);
//	wcs[length] = L'\0';

//Na terminal
	printf( "Press: %.0f hPa\n", Press );

	//Na display
	GFX_put_text( mbs, x, y, WHITE, &FreeSans8pt7b );
//	hagl_put_text( wcs, 25, 30, YELLOW, font6x9);
}

void Display_Humi( uint8_t x, uint8_t y, float humi )
{
//	wchar_t wcs[MB_BUFFER_SIZE];
	char mbs[MB_BUFFER_SIZE];
//	char *ptr = mbs;
//	int length;

	sprintf( mbs, "Humi: %d %c ", (int)humi, '%' );

	//Konwersja z char do wchar_t
//	length = mbsrtowcs(wcs, (const char**)&ptr, MB_BUFFER_SIZE, NULL);
//	wcs[length] = L'\0';

//Na terminal
	printf( "Humi: %d %c \n", (int)humi, '%' );

	//Na display
	GFX_put_text( mbs, x, y, WHITE, &FreeSans8pt7b );
//	hagl_put_text( wcs, 25, 45, YELLOW, font6x9);
}

void Display_Lux( uint8_t x, uint8_t y, float _lux )
{
//	wchar_t wcs[MB_BUFFER_SIZE];
	char mbs[MB_BUFFER_SIZE];
//	char *ptr = mbs;
//	int length;

	sprintf( mbs, "Lux: %.0f lux", _lux );

	//Konwersja z char do wchar_t
//	length = mbsrtowcs(wcs, (const char**)&ptr, MB_BUFFER_SIZE, NULL);
//	wcs[length] = L'\0';

//Na terminal
	printf( "Lux: %.0f lux\n", _lux );

	//Na display
	GFX_put_text( mbs, x, y, WHITE, &FreeSans8pt7b );
//	hagl_put_text( wcs, 25, 60, YELLOW, font6x9);
}

void Timer_Sensors( stimer_t *stmr )
{
	// Czujnik temperatury
	if( Stlm75.stlm75_i2c->State == HAL_I2C_STATE_READY )
	{
		Temperatura = STLM75_GetTemp( &Stlm75 );
	}

	//Temperatura = pressure_getTemperature(&Lps331);

	// Czujnik cisnienia
	if( Lps331.lps331_i2c->State == HAL_I2C_STATE_READY )
	{
		Pressure = pressure_getPressure( &Lps331 );
	}

	// Czujnik wilgoci
	if( Hts221.hts221_i2c->State == HAL_I2C_STATE_READY )
	{
		HTS221_I2C_SetOneShot( &Hts221 );
		humi_timer_cnt++;
	}

	if( (Hts221.hts221_i2c->State == HAL_I2C_STATE_READY) && (HTS221_I2C_GetStatus( &Hts221 )) )
	{
		HTS221_I2C_Read_Temp_Humi( &Hts221, &TempCelsius, &Humi );
	}

	// Czujnik swiatla
	ALS_enable( &tsl2572 );
	HAL_Delay( 500 ); //Niestety musi być

	uint8_t status = ALS_getStatus( &tsl2572 );

	if( (tsl2572.als_i2c->State == HAL_I2C_STATE_READY) && status == 1 )
	{
		uint32_t value = ALS_getFullLuminosity( &tsl2572 );
		uint16_t ch0 = ALS_getLuminosity( &tsl2572, value, 0 );
		uint16_t ch1 = ALS_getLuminosity( &tsl2572, value, 1 );

		Lux = ALS_calculateLux( &tsl2572, ch0, ch1 );
	}

	ALS_disable( &tsl2572 );
}

void Timer_TFT( stimer_t *stmr )
{
	// Clear
	GFX_clearDisplay( );

	// Frame
	GFX_drawRect( 1, 1, DISPLAY_WIDTH - 1, DISPLAY_HEIGHT - 1, CYAN );

	uint8_t x0 = 6, y0 = 30, lw = 25;

	Display_Temp( x0, y0, Temperatura );
	y0 += lw;

	Display_Pressure( x0, y0, Pressure );
	y0 += lw;

	Display_Humi( x0, y0, Humi );

	y0 += lw;
	Display_Lux( x0, y0, Lux );

	//bufor for display - this is must be --frank75
	GFX_display( );
}

void Sensors_Init()
{
	uint8_t y = 25;
	uint8_t x = 10;
	const uint8_t lw = 18;

	GFX_drawRect( 2, 2, DISPLAY_WIDTH - 2, DISPLAY_HEIGHT - 2, CYAN );

	InfoToGFX( "Czujniki:", x, y, WHITE );
	GFX_display( );
	HAL_Delay( 1000 );

	y += lw;
	InfoToGFX( "TFT_ST7735", x, y, WHITE );
	GFX_display( );

	STLM75_Init( &Stlm75, &hi2c1, LM75_ADDRESS );
	HAL_Delay( 1000 );

	y += lw;
	InfoToGFX( "STLM75 OK", x, y, WHITE );
	GFX_display( );
	HAL_Delay( 1000 );

	y += lw;
	pressure_i2cDriverInit( &Lps331, &hi2c1, LPS331_ADDRESS );
	if( pressure_defaultCofig( &Lps331 ) == 1 )
	{
		printf( "LPS331 OK\n" );
		InfoToGFX( "LPS331 OK", x, y, WHITE );
	}
	else
	{
		printf( "LPS331 ERR\n" );
		InfoToGFX( "LPS331 ERR", x, y, RED );
	}
	GFX_display( );
	HAL_Delay( 1000 );

	y += lw;
	HTS221_i2cDriverInit( &Hts221, &hi2c1, HTS221_ADDRESS );
	if( HTS221_I2C_Init( &Hts221 ) )
	{
		printf( "HTS221 ERR\n" );
		InfoToGFX( "HTS221 ERR", x, y, RED );
	}
	else
	{
		printf( "HTS221 OK\n" );
		InfoToGFX( "HTS221 OK", x, y, WHITE );
	}
	GFX_display( );
	HAL_Delay( 1000 );

	y += lw;
	uint8_t als_status = ALS_init( &tsl2572 );
	if( als_status == 0 )
	{
		printf( "TSL2572 OK\n" );
		InfoToGFX( "TSL2572 OK", x, y, WHITE );
	}
	else
	{
		printf( "TSL2572 ERR\n" );
		InfoToGFX( "TSL2572 ERR", x, y, RED );
	}
	GFX_display( );
}

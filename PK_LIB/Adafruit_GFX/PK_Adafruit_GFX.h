/**
 ******************************************************************************
 * @file		: PK_Adafruit_GFX.h
 * @brief		: Based on and thanks for Adafruit GFX Library version 1.10.12
 *
 * Created on	: Jun 24, 2022
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 ******************************************************************************
 */
#ifndef INC_PK_ADAFRUIT_GFX_H_
#define INC_PK_ADAFRUIT_GFX_H_

#include "TFT_ST7735/TFT_ST7735.h"
#include "gfxfont.h"

#define abs(x) ((x)>0?(x):-(x))

void GFX_Init( int16_t w, int16_t h );

/** Added by frank75 */
//#define GFX_drawPixel(x, y, color) SSD1306_DrawPixel( x, y, color)
#define GFX_drawPixel(x, y, color) ST7735_DrawPixel( x, y, color)
#define GFX_display() ST7735_copy()
#define GFX_clearDisplay() ST7735_clear_display();

/** Added by frank75 */
//void GFX_puts( int x, int y, char *str, uint8_t txt_size, uint8_t color, uint8_t bg );
void GFX_puts( char *str );

// TRANSACTION API / CORE DRAW API
void GFX_startWrite( void );
void GFX_writePixel( int16_t x, int16_t y, uint16_t color );
void GFX_writeFillRect( int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color );
void GFX_writeFastVLine( int16_t x, int16_t y, int16_t h, uint16_t color );
void GFX_writeFastHLine( int16_t x, int16_t y, int16_t w, uint16_t color );
void GFX_writeLine( int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color );
void GFX_endWrite( void );

// CONTROL API
void setRotation( uint8_t r );
void invertDisplay( bool i );

// BASIC DRAW API
void GFX_drawFastVLine( int16_t x, int16_t y, int16_t h, uint16_t color );
void GFX_drawFastHLine( int16_t x, int16_t y, int16_t w, uint16_t color );
void GFX_fillRect( int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color );
void GFX_fillScreen( uint16_t color );
// Optional and probably not necessary to change
void GFX_drawLine( int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint16_t color );
void GFX_drawRect( int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color );

// These exist only with Adafruit_GFX (no subclass overrides)
void GFX_drawCircle( int16_t x0, int16_t y0, int16_t r, uint16_t color );
void GFX_drawCircleHelper( int16_t x0, int16_t y0, int16_t r, uint8_t cornername, uint16_t color );
void GFX_fillCircle( int16_t x0, int16_t y0, int16_t r, uint16_t color );
void GFX_fillCircleHelper( int16_t x0, int16_t y0, int16_t r, uint8_t cornername, int16_t delta, uint16_t color );
void GFX_drawTriangle( int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color );
void GFX_fillTriangle( int16_t x0, int16_t y0, int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint16_t color );
void GFX_drawRoundRect( int16_t x0, int16_t y0, int16_t w, int16_t h, int16_t radius, uint16_t color );
void GFX_fillRoundRect( int16_t x0, int16_t y0, int16_t w, int16_t h, int16_t radius, uint16_t color );
void GFX_drawBitmapColor( int16_t x, int16_t y, const uint8_t bitmap[], int16_t w, int16_t h, uint16_t color );
void GFX_drawBitmapBg( int16_t x, int16_t y, const uint8_t bitmap[], int16_t w, int16_t h, uint16_t color, uint16_t bg );
void GFX_drawBitmapColorPtr( int16_t x, int16_t y, uint8_t *bitmap, int16_t w, int16_t h, uint16_t color );
void GFX_drawBitmapBgPtr( int16_t x, int16_t y, uint8_t *bitmap, int16_t w, int16_t h, uint16_t color, uint16_t bg );
void GFX_drawXBitmap( int16_t x, int16_t y, const uint8_t bitmap[], int16_t w, int16_t h, uint16_t color );
void GFX_drawGrayscaleBitmap( int16_t x, int16_t y, const uint8_t bitmap[], int16_t w, int16_t h );
void GFX_drawGrayscaleBitmapPtr( int16_t x, int16_t y, uint8_t *bitmap, int16_t w, int16_t h );
void GFX_drawGrayscaleBitmapMask( int16_t x, int16_t y, const uint8_t bitmap[], const uint8_t mask[], int16_t w, int16_t h );
void GFX_drawGrayscaleBitmapMaskPtr( int16_t x, int16_t y, uint8_t *bitmap, uint8_t *mask, int16_t w, int16_t h );
void GFX_drawRGBBitmap( int16_t x, int16_t y, const uint16_t bitmap[], int16_t w, int16_t h );
void GFX_drawRGBBitmapPtr( int16_t x, int16_t y, uint16_t *bitmap, int16_t w, int16_t h );
void GFX_drawRGBBitmapMask( int16_t x, int16_t y, const uint16_t bitmap[], const uint8_t mask[], int16_t w, int16_t h );
void GFX_drawRGBBitmapMaskPtr( int16_t x, int16_t y, uint16_t *bitmap, uint8_t *mask, int16_t w, int16_t h );
void GFX_drawChar( int16_t x, int16_t y, unsigned char c, uint16_t color, uint16_t bg, uint8_t size );
void GFX_drawCharXY( int16_t x, int16_t y, unsigned char c, uint16_t color, uint16_t bg, uint8_t size_x, uint8_t size_y );
void GFX_getTextBounds( const char *string, int16_t x, int16_t y, int16_t *x1, int16_t *y1, uint16_t *w, uint16_t *h );
//void GFX_getTextBounds(const __FlashStringHelper *s, int16_t x, int16_t y,
//                    int16_t *x1, int16_t *y1, uint16_t *w, uint16_t *h);
//void GFX_getTextBounds(const String &str, int16_t x, int16_t y, int16_t *x1,
//                    int16_t *y1, uint16_t *w, uint16_t *h);
void GFX_setTextSize( uint8_t s );
void GFX_setTextSizeXY( uint8_t sx, uint8_t sy );
void GFX_setFont( const GFXfont *f );

void GFX_setCursor( int16_t x, int16_t y );
void GFX_setTextColor( uint16_t c );
void GFX_setTextColorBg( uint16_t c, uint16_t bg );
void GFX_setTextWrap( bool w );
void GFX_cp437( bool x );
uint8_t GFX_getRotation( void );
int16_t GFX_getCursorX( void );
int16_t GFX_getCursorY( void );

#endif /* INC_PK_ADAFRUIT_GFX_H_ */

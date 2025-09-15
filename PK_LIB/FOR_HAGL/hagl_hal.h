#ifndef INC_HAGL_HAL_H_
#define INC_HAGL_HAL_H_

#include "bitmap.h"
#include "TFT_ST7735/TFT_ST7735.h"

#define DISPLAY_WIDTH 	(LCD_WIDTH)
#define DISPLAY_HEIGHT 	(LCD_HEIGHT)
#define DISPLAY_DEPTH 	16

typedef uint16_t color_t;

#define hagl_hal_put_pixel ST7735_put_pixel

#endif /* INC_HAGL_HAL_H_ */

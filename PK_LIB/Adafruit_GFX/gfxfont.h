/**
 ******************************************************************************
 * @file		: gfxfont.h
 * @brief		: GFX font header
 *
 * Created on	: Jun 24, 2022
 * Author		: frank75
 * Email		: frank75@interia.pl
 *
 ******************************************************************************
 */
#ifndef GFXFONT_H_
#define GFXFONT_H_

// Data stored PER GLYPH
typedef struct
{
	uint16_t bitmapOffset;     // Pointer into GFXfont->bitmap
	uint8_t width, height;    // Bitmap dimensions in pixels
	uint8_t xAdvance;         // Distance to advance cursor (x axis)
	int8_t xOffset, yOffset; // Dist from cursor pos to UL corner
} GFXglyph;

// Data stored for FONT AS A WHOLE:
typedef struct
{
	uint8_t *bitmap;      // Glyph bitmaps, concatenated
	GFXglyph *glyph;       // Glyph array
	uint8_t first, last; // ASCII extents
	uint8_t yAdvance;    // Newline distance (y axis)
} GFXfont;

#endif /* GFXFONT_H_ */

#include "./ssd1306.h"


void ssd1306_set_font(ssd1306_t *oled, const ssd1306_font_t *font) {
	oled->font = font;
}

void ssd1306_set_cursor(ssd1306_t *oled, uint8_t x, uint8_t y) {
	oled->cursor.x = x;
	oled->cursor.y = y;
}

void ssd1306_draw_char(ssd1306_t *oled, char c) {
	if (!oled->font) return;
	if (c < oled->font->first_char || c > oled->font->last_char) return;

	uint8_t glyph_index = c - oled->font->first_char;
	uint16_t glyph_offset = glyph_index * oled->font->width;

	for (uint8_t col = 0; col < oled->font->width; col++) {
		uint8_t line = oled->font->data[glyph_offset + col];
		for (uint8_t row = 0; row < oled->font->height; row++) {
			if (!((line >> row) & 1)) {
				continue;
			}

			uint16_t x = oled->cursor.x + col;
			uint16_t y = oled->cursor.y + row;
			if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT) {
				continue;
			}

			oled->buffer[x + (y/8)*SSD1306_WIDTH] |= (1 << (y%8));
		}
	}
	oled->cursor.x += oled->font->width + 1;
}


inline void ssd1306_draw_string(ssd1306_t *oled, char const *str) {
    while (*str) ssd1306_draw_char(oled, *str++);
}

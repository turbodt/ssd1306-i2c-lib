#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

#define SSD1306_WIDTH 128
#define SSD1306_HEIGHT 64

typedef struct {
	uint8_t width;
	uint8_t height;
	const uint8_t *data;
	uint8_t first_char;
	uint8_t last_char;
} ssd1306_font_t;

typedef struct {
	int i2c_fd;
	uint8_t buffer[SSD1306_WIDTH * SSD1306_HEIGHT / 8];
	uint8_t i2c_addr;
	struct {
		uint8_t x;
		uint8_t y;
	} cursor;
	ssd1306_font_t const *font;
} ssd1306_t;


int ssd1306_init(ssd1306_t *oled, char const *i2c_dev, uint8_t addr);
void ssd1306_close(ssd1306_t *oled);

void ssd1306_clear(ssd1306_t *oled);
void ssd1306_draw_pixel(ssd1306_t *oled, int x, int y, int color);
void ssd1306_update(ssd1306_t *oled);
void ssd1306_set_contrast(ssd1306_t *oled, uint8_t contrast);

void ssd1306_set_font(ssd1306_t *oled, const ssd1306_font_t *font);
void ssd1306_set_cursor(ssd1306_t *oled, uint8_t x, uint8_t y);
void ssd1306_draw_char(ssd1306_t *oled, char c);
void ssd1306_draw_string(ssd1306_t *oled, char const *str);


#endif

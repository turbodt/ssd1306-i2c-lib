#include "./ssd1306.h"
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/i2c-dev.h>
#include <string.h>


static void ssd1306_send_command(ssd1306_t *oled, uint8_t cmd) {
    uint8_t buffer[2] = {0x00, cmd};
    write(oled->i2c_fd, buffer, 2);
}


int ssd1306_init(ssd1306_t *oled, const char *i2c_dev, uint8_t addr) {
	oled->font = NULL;
	oled->cursor.x = 0;
	oled->cursor.y = 0;

	oled->i2c_fd = open(i2c_dev, O_RDWR);
	if (oled->i2c_fd < 0) return -1;

	if (ioctl(oled->i2c_fd, I2C_SLAVE, addr) < 0) return -1;
	oled->i2c_addr = addr;

	// Init sequence (based on Adafruit / Gavin Lyons)
	ssd1306_send_command(oled, 0xAE); // display off
	ssd1306_send_command(oled, 0xD5); // set display clock divide
	ssd1306_send_command(oled, 0x80);
	ssd1306_send_command(oled, 0xA8); // set multiplex
	ssd1306_send_command(oled, SSD1306_HEIGHT - 1);
	ssd1306_send_command(oled, 0xD3); // display offset
	ssd1306_send_command(oled, 0x00);
	ssd1306_send_command(oled, 0x40); // start line
	ssd1306_send_command(oled, 0x8D); // charge pump
	ssd1306_send_command(oled, 0x14);
	ssd1306_send_command(oled, 0x20); // memory mode
	ssd1306_send_command(oled, 0x00);
	ssd1306_send_command(oled, 0xA1); // seg remap
	ssd1306_send_command(oled, 0xC8); // com scan dec
	ssd1306_send_command(oled, 0xDA); // com pins
	ssd1306_send_command(oled, 0x12);
	ssd1306_send_command(oled, 0x81); // contrast
	ssd1306_send_command(oled, 0x7F);
	ssd1306_send_command(oled, 0xD9); // precharge
	ssd1306_send_command(oled, 0xF1);
	ssd1306_send_command(oled, 0xDB); // vcom detect
	ssd1306_send_command(oled, 0x40);
	ssd1306_send_command(oled, 0xA4); // resume RAM
	ssd1306_send_command(oled, 0xA6); // normal display
	ssd1306_send_command(oled, 0xAF); // display on

	ssd1306_clear(oled);
	ssd1306_update(oled);
	return 0;
}


void ssd1306_close(ssd1306_t *oled) {
    if (oled->i2c_fd >= 0) close(oled->i2c_fd);
}


void ssd1306_clear(ssd1306_t *oled) {
    memset(oled->buffer, 0, sizeof(oled->buffer));
}


void ssd1306_draw_pixel(ssd1306_t *oled, int x, int y, int color) {
    if (x < 0 || x >= SSD1306_WIDTH || y < 0 || y >= SSD1306_HEIGHT) return;
    int byte_index = x + (y / 8) * SSD1306_WIDTH;
    if (color)
        oled->buffer[byte_index] |= (1 << (y & 7));
    else
        oled->buffer[byte_index] &= ~(1 << (y & 7));
}


void ssd1306_update(ssd1306_t *oled) {
    ssd1306_send_command(oled, 0x21); // set column addr
    ssd1306_send_command(oled, 0);
    ssd1306_send_command(oled, SSD1306_WIDTH - 1);
    ssd1306_send_command(oled, 0x22); // set page addr
    ssd1306_send_command(oled, 0);
    ssd1306_send_command(oled, (SSD1306_HEIGHT / 8) - 1);

    uint8_t data[SSD1306_WIDTH + 1];
    data[0] = 0x40; // data prefix
    for (int i = 0; i < SSD1306_HEIGHT / 8; i++) {
        for (int j = 0; j < SSD1306_WIDTH; j++) {
            data[j + 1] = oled->buffer[i * SSD1306_WIDTH + j];
        }
        write(oled->i2c_fd, data, SSD1306_WIDTH + 1);
    }
}


inline void ssd1306_set_contrast(ssd1306_t *oled, uint8_t contrast) {
    ssd1306_send_command(oled, 0x81);
    ssd1306_send_command(oled, contrast);
};

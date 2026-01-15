/*
 * sense_graphics.c
 *
 *  Created on: 05-Oct-2025
 *      Author: suren
 */

#include "sense_graphics.h"

int dimfactor=1;

volatile uint8_t pixels[] = {
	0x1F, 0x1F, 0x1F, 0x1F, 0x14, 0x03, 0x00, 0x00,
	0x00, 0x00, 0x03, 0x12, 0x1F, 0x1F, 0x1F, 0x1F,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07,

	0x1F, 0x1F, 0x1F, 0x12, 0x03, 0x00, 0x00, 0x00,
	0x00, 0x04, 0x14, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x1D,

	0x1F, 0x1F, 0x11, 0x02, 0x00, 0x00, 0x00, 0x00,
	0x05, 0x15, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x0B,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0x1F, 0x1F,

	0x1F, 0x0F, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x17, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x0A, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x0A, 0x1F, 0x1F, 0x1F,

	0x0E, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03,
	0x1F, 0x1F, 0x1F, 0x1F, 0x1D, 0x08, 0x00, 0x00,
	0x00, 0x00, 0x01, 0x0B, 0x1F, 0x1F, 0x1F, 0x1F,

	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x14,
	0x1F, 0x1F, 0x1F, 0x1B, 0x07, 0x00, 0x00, 0x00,
	0x00, 0x01, 0x0C, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,

	0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x15, 0x1F,
	0x1F, 0x1F, 0x19, 0x06, 0x00, 0x00, 0x00, 0x00,
	0x02, 0x0E, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x12,

	0x00, 0x00, 0x00, 0x00, 0x05, 0x17, 0x1F, 0x1F,
	0x1F, 0x17, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x0F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x0F, 0x02,
};

void set_dim(uint8_t dim)
{
	if (dim ==0)
	{
		dimfactor =1;
	}
	else if (dim>31)
		dimfactor=31;
	else
		dimfactor = dim;
}



//uint16_t buffer[64];

uint8_t led_block[192] = { 0 };

// Function to convert 8-bit RGB (0-255) to 6-bit per channel used by ATTINY88
uint8_t rgb888_to_6bit(uint8_t color) {
	return color / 4;
}

// Function to convert 8-bit RGB (0-255) to 6-bit per channel used by ATTINY88
uint8_t rgb888_to_5bit(uint8_t color) {
	return color >> 3;
}

// Function to set a single pixel on the Sense HAT LED matrix
void sensehat_set_pixel(uint8_t x, uint8_t y, uint8_t r, uint8_t g, uint8_t b) {
	// Check for valid coordinates
	if (x > 7 || y > 7) {
		return;
	}
	// Determine the starting register address for the pixel's color component
	// The ATTINY88 has three banks of 64 registers for R, G, and B.
	// R starts at register 1, G at 9, and B at 17.
	// Each row is offset by 24 (8 pixels * 3 banks).
	uint8_t r_reg = (y * 24) + x ;
	uint8_t g_reg = r_reg + 8;
	uint8_t b_reg = g_reg + 8;

	// Convert colors to the 6-bit format expected by the ATTINY88
	uint8_t r_val = rgb888_to_5bit(r/dimfactor);
	uint8_t g_val = rgb888_to_6bit(g/dimfactor);
	uint8_t b_val = rgb888_to_5bit(b/dimfactor);

	led_block[r_reg]=r_val;
	led_block[g_reg]=g_val;
	led_block[b_reg]=b_val;

}


// Function to set a single pixel on the Sense HAT LED matrix
void set_pixel(uint8_t x, uint8_t y, Color color) {
	// Check for valid coordinates
	if (x > 7 || y > 7) {
		return;
	}
	// Determine the starting register address for the pixel's color component
	// The ATTINY88 has three banks of 64 registers for R, G, and B.
	// R starts at register 1, G at 9, and B at 17.
	// Each row is offset by 24 (8 pixels * 3 banks).
	uint8_t r_reg = (y * 24) + x ;
	uint8_t g_reg = r_reg + 8;
	uint8_t b_reg = g_reg + 8;

	// Convert colors to the 6-bit format expected by the ATTINY88
	uint8_t r_val = rgb888_to_5bit(color.r/dimfactor);
	uint8_t g_val = rgb888_to_6bit(color.g/dimfactor);
	uint8_t b_val = rgb888_to_5bit(color.b/dimfactor);

	led_block[r_reg]=r_val;
	led_block[g_reg]=g_val;
	led_block[b_reg]=b_val;

}


void clear_screen(void)
{
	memset(led_block, 0, 192);
	show_matrix();
}

// Helper to send the entire matrix over I2C
void show_matrix(void) {
	int status = smbus_write_block_data(1, SENSE_HAT_I2C_ADDR, 0x00, led_block,
			192);
	if (status != 0)
		printf("SMBus write failed\n");
	else
		printf("Matrix shown!\n");
}


void draw_line(int x0, int y0, int x1, int y1, Color color) {
	int dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
	int dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
	int err = dx + dy, e2;
	while (1) {
		set_pixel(x0, y0, color);
		if (x0 == x1 && y0 == y1)
			break;
		e2 = 2 * err;
		if (e2 >= dy) {
			err += dy;
			x0 += sx;
		}
		if (e2 <= dx) {
			err += dx;
			y0 += sy;
		}
	}
}

void draw_square(int x0, int y0, int size, Color color) {
	for (int y = y0; y < y0 + size; ++y)
		for (int x = x0; x < x0 + size; ++x)
			set_pixel(x, y, color);
}

void draw_square_outline(int x0, int y0, int size, Color color) {
	for (int x = x0; x < x0 + size; ++x) {
		set_pixel(x, y0, color);
		set_pixel(x, y0 + size - 1, color);
	}
	for (int y = y0 + 1; y < y0 + size - 1; ++y) {
		set_pixel(x0, y, color);
		set_pixel(x0 + size - 1, y, color);
	}
}

void draw_circle(int cx, int cy, int radius, Color color) {
    int x = radius, y = 0;
    int err = 0;
    while (x >= y) {
        set_pixel(cx + x, cy + y, color);
        set_pixel(cx + y, cy + x, color);
        set_pixel(cx - y, cy + x, color);
        set_pixel(cx - x, cy + y, color);
        set_pixel(cx - x, cy - y, color);
        set_pixel(cx - y, cy - x, color);
        set_pixel(cx + y, cy - x, color);
        set_pixel(cx + x, cy - y, color);
        y += 1;
        err += 1 + 2 * y;
        if (2 * (err - x) + 1 > 0) {
            x -= 1;
            err += 1 - 2 * x;
        }
    }
}




void fill_1(void)
{
			for (int x = 0; x < 8; ++x) {
				for (int y = 0; y < 8; ++y) {
					set_pixel(x, y,
							(x + y) % 3 == 0 ? red :
							(x + y) % 3 == 1 ? green : blue);

					//delay(10);

				}

			}
			show_matrix();
}

void fill2(void)
{
		int i=0;
		int j=0;
		sensehat_set_pixel(i, j, 255, 0, 0);
			show_matrix();
			i++;
			if (i > 7) {
				i=0;
				j++;
				if (j > 7) {

				}
			}
			delay(100);

		printf("buffer size %d\n",(uint8_t)sizeof(pixels));
		memcpy(led_block,pixels,(uint8_t)sizeof(pixels));
		show_matrix();
}

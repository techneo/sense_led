/*
 * sense_graphics.h
 *
 *  Created on: 05-Oct-2025
 *      Author: suren
 */

#ifndef SRC_SENSE_GRAPHICS_H_
#define SRC_SENSE_GRAPHICS_H_

/*
 * ref : https://github.com/astro-pi/python-sense-hat/blob/master/sense_hat/sense_hat.py#L302
 * ref : https://github.com/raspberrypi/rpi-sense/blob/master/main.c#L127
 * ref : https://www.kernel.org/doc/Documentation/ABI/testing/sysfs-bus-iio
 * ref :  https://gitlab.com/qnx/projects/rainbow-hat-qnx/-/blob/main/c/common/rainbowhat/rainbowhat.h?ref_type=heads
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "rpi_i2c.h"
#include <string.h>
#include "color_defs.h"


#define SENSE_HAT_I2C_ADDR 0x46
#define LED_MATRIX_SIZE 8
#define SENSEHAT_MAX_PIXELS 64


uint8_t rgb888_to_6bit(uint8_t color);
uint8_t rgb888_to_5bit(uint8_t color);
void sensehat_set_pixel(uint8_t x, uint8_t y, uint8_t r, uint8_t g, uint8_t b);
void set_pixel(uint8_t x, uint8_t y, Color color);
void show_matrix(void);
void draw_line(int x0, int y0, int x1, int y1, Color color);
void draw_square(int x0, int y0, int size, Color color);
void draw_square_outline(int x0, int y0, int size, Color color);
void draw_circle(int cx, int cy, int radius, Color color);
void fill_1(void);
void fill_2(void);
void clear_screen(void);
void set_dim(uint8_t dim);

#endif /* SRC_SENSE_GRAPHICS_H_ */

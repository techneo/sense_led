/*
 * sense_text.c
 *
 *  Created on: 05-Oct-2025
 *      Author: suren
 */
#include "sense_text.h"
#include "large_font_def.h"


#define EMOJI_WIDTH  8
#define EMOJI_HEIGHT 8
#define NUM_EMOJIS   10
#define SCREEN_BUFFER_SIZE (NUM_EMOJIS * EMOJI_WIDTH)

static uint8_t screen_buffer[SCREEN_BUFFER_SIZE][EMOJI_HEIGHT]; // Each row: 1 emoji row, col: emoji "strip"


void set_emoji_at(int position, const uint8_t *emoji) {
    if (position < 0 || position >= NUM_EMOJIS) return;
    for (int y = 0; y < EMOJI_HEIGHT; ++y)
        for (int x = 0; x < EMOJI_WIDTH; ++x)
            screen_buffer[position * EMOJI_WIDTH + x][y] = emoji[y * EMOJI_WIDTH + x];
}


void scroll_screen_buffer(int speed_ms) {
    int total_width = SCREEN_BUFFER_SIZE;
    int scroll_range = total_width - EMOJI_WIDTH + 1;
    while (1) { // Infinite loop for continuous scrolling
        for (int offset = 0; offset < scroll_range; ++offset) {
            // Update display for this window
            for (int y = 0; y < EMOJI_HEIGHT; ++y) {
                for (int x = 0; x < EMOJI_WIDTH; ++x) {
                    uint8_t val = 0;
                    int buf_x = x + offset;
                    if (buf_x < total_width) val = screen_buffer[buf_x][y];
                    Color clr = palette[val % (sizeof(palette) / sizeof(palette[0]))];
                    set_pixel(x, y, clr);
                }
            }
            show_matrix();
            usleep(speed_ms * 1000);
        }
    }
}


void scroll_screen_buffer_wrap(int speed_ms) {
    int total_width = SCREEN_BUFFER_SIZE;
    while (1) {
        for (int offset = 0; offset < total_width; ++offset) {
            for (int y = 0; y < EMOJI_HEIGHT; ++y) {
                for (int x = 0; x < EMOJI_WIDTH; ++x) {
                    // Wrap around with modulo for continuous loop
                    int buf_x = (x + offset) % total_width;
                    uint8_t val = screen_buffer[buf_x][y];
                    Color clr = palette[val % (sizeof(palette) / sizeof(palette[0]))];
                    set_pixel(x, y, clr);
                }
            }
            show_matrix();
            usleep(speed_ms * 1000);
        }
    }
}

void scroll_screen_buffer_range(int start_emoji, int end_emoji, int speed_ms) {
    if (start_emoji < 0) start_emoji = 0;
    if (end_emoji   > NUM_EMOJIS) end_emoji = NUM_EMOJIS;
    if (end_emoji   <= start_emoji) return; // Nothing to scroll

    int block_width = (end_emoji - start_emoji) * EMOJI_WIDTH;
    int scroll_range = block_width - EMOJI_WIDTH + 1;

    while (1) {
        for (int offset = 0; offset < scroll_range; ++offset) {
            for (int y = 0; y < EMOJI_HEIGHT; ++y) {
                for (int x = 0; x < EMOJI_WIDTH; ++x) {
                    int buf_x = start_emoji * EMOJI_WIDTH + x + offset;
                    uint8_t val = 0;
                    if (buf_x < end_emoji * EMOJI_WIDTH) val = screen_buffer[buf_x][y];
                    Color clr = palette[val % (sizeof(palette)/sizeof(palette[0]))];
                    set_pixel(x, y, clr);
                }
            }
            show_matrix();
            usleep(speed_ms * 1000);
        }
    }
}


void draw_emoji(const uint8_t *emoji_bitmap) {
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            int idx = y * 8 + x;
            Color clr = palette[emoji_bitmap[idx] % (sizeof(palette)/sizeof(palette[0]))];
            set_pixel(x, y, clr);
        }
    }
    show_matrix();
}


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "rpi_i2c.h"
#include <string.h>
#include "sense_graphics.h"
#include "color_defs.h"
#include "large_font_def.h"

// 4x4 Font for 'A'-'Z' (0..25), '0'-'9' (26..35)
const uint8_t font4x4[36][16] = {
    // A
    { 0,1,1,0,
      1,0,0,1,
      1,1,1,1,
      1,0,0,1 },
    // B
    { 1,1,1,0,
      1,0,0,1,
      1,1,1,0,
      1,0,0,1 },
    // C
    { 0,1,1,1,
      1,0,0,0,
      1,0,0,0,
      0,1,1,1 },
    // D
    { 1,1,1,0,
      1,0,0,1,
      1,0,0,1,
      1,1,1,0 },
    // E
    { 1,1,1,1,
      1,0,0,0,
      1,1,1,0,
      1,0,0,0 },
    // F
    { 1,1,1,1,
      1,0,0,0,
      1,1,1,0,
      1,0,0,0 },
    // G
    { 0,1,1,1,
      1,0,0,0,
      1,0,1,1,
      0,1,1,1 },
    // H
    { 1,0,0,1,
      1,1,1,1,
      1,0,0,1,
      1,0,0,1 },
    // I
    { 1,1,1,1,
      0,1,1,0,
      0,1,1,0,
      1,1,1,1 },
    // J
    { 0,0,1,1,
      0,0,0,1,
      1,0,0,1,
      0,1,1,0 },
    // K
    { 1,0,0,1,
      1,0,1,0,
      1,1,0,0,
      1,0,1,0 },
    // L
    { 1,0,0,0,
      1,0,0,0,
      1,0,0,0,
      1,1,1,1 },
    // M
    { 1,0,0,1,
      1,1,1,1,
      1,0,0,1,
      1,0,0,1 },
    // N
    { 1,0,0,1,
      1,1,0,1,
      1,0,1,1,
      1,0,0,1 },
    // O
    { 0,1,1,0,
      1,0,0,1,
      1,0,0,1,
      0,1,1,0 },
    // P
    { 1,1,1,0,
      1,0,0,1,
      1,1,1,0,
      1,0,0,0 },
    // Q
    { 0,1,1,0,
      1,0,0,1,
      1,0,1,1,
      0,1,1,1 },
    // R
    { 1,1,1,0,
      1,0,0,1,
      1,1,1,0,
      1,0,1,0 },
    // S
    { 0,1,1,1,
      1,1,0,0,
      0,0,1,1,
      1,1,1,0 },
    // T
    { 1,1,1,1,
      0,1,1,0,
      0,1,1,0,
      0,1,1,0 },
    // U
    { 1,0,0,1,
      1,0,0,1,
      1,0,0,1,
      0,1,1,0 },
    // V
    { 1,0,0,1,
      1,0,0,1,
      0,1,1,0,
      0,1,1,0 },
    // W
    { 1,0,0,1,
      1,0,0,1,
      1,1,1,1,
      1,0,0,1 },
    // X
    { 1,0,0,1,
      0,1,1,0,
      0,1,1,0,
      1,0,0,1 },
    // Y
    { 1,0,0,1,
      0,1,1,0,
      0,1,1,0,
      0,1,1,0 },
    // Z
    { 1,1,1,1,
      0,0,1,0,
      0,1,0,0,
      1,1,1,1 },
    // 0
    { 0,1,1,0,
      1,0,0,1,
      1,0,0,1,
      0,1,1,0 },
    // 1
    { 0,1,0,0,
      1,1,0,0,
      0,1,0,0,
      1,1,1,0 },
    // 2
    { 1,1,1,0,
      0,0,0,1,
      0,1,1,0,
      1,0,0,0 },
    // 3
    { 1,1,1,0,
      0,0,0,1,
      0,1,1,0,
      0,0,0,1 },
    // 4
    { 1,0,0,1,
      1,0,0,1,
      1,1,1,1,
      0,0,0,1 },
    // 5
    { 1,1,1,1,
      1,0,0,0,
      1,1,1,0,
      0,0,0,1 },
    // 6
    { 0,1,1,0,
      1,0,0,0,
      1,1,1,0,
      0,1,1,0 },
    // 7
    { 1,1,1,1,
      0,0,1,0,
      0,1,0,0,
      1,0,0,0 },
    // 8
    { 0,1,1,0,
      1,0,0,1,
      0,1,1,0,
      1,0,0,1 },
    // 9
    { 0,1,1,0,
      1,0,0,1,
      0,1,1,1,
      0,0,0,1 },
};

int glyph_index(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a';
    if (c >= '0' && c <= '9') return 26 + (c-'0');
    return -1; // Not found
}

void draw_4x4_text2(char c1, char c2, int x, int y, Color color) {
    int idx1 = glyph_index(c1);
    int idx2 = glyph_index(c2);
    if (idx1 < 0 || idx2 < 0) return;

    // Draw first letter
    for (int dy = 0; dy < 4; ++dy) {
        for (int dx = 0; dx < 4; ++dx) {
            if (font4x4[idx1][dy*4 + dx])
                set_pixel(x+dx, y+dy, color);
        }
    }
    // Draw second letter (shifted by 4)
    for (int dy = 0; dy < 4; ++dy) {
        for (int dx = 0; dx < 4; ++dx) {
            if (font4x4[idx2][dy*4 + dx])
                set_pixel(x+4+dx, y+dy, color);
        }
    }
    show_matrix();
}


int glyph_indexNum(char c) {
    if (c >= '0' && c <= '9') return 0 + (c - '0');
    return -1;
}

int main(void) {


	clear_screen();
	set_dim(31);
    draw_line(7,0,0,7, blue);
    show_matrix();

    set_dim(1);
	draw_square_outline(0, 0,4,red);
	set_dim(64);
	draw_circle(5, 5,2,green);
	show_matrix();
	set_dim(1);
	delay(3000);

//	uint8_t ind=0;
//	while(1)
//	{
//	draw_emoji(glyphs[glyph_indexNum(((uint8_t)'0')+ind)]);
//	show_matrix();
//	delay(1000);
//	ind++;
//	if(ind >9)
//		ind=0;
//	}


	set_emoji_at(0, emoji_0);
	set_emoji_at(1, emoji_digit_2);
	set_emoji_at(2, emoji_digit_0);
	set_emoji_at(3, emoji_digit_2);
	set_emoji_at(4, emoji_digit_6);
	set_emoji_at(5, emoji_0);

	// Scroll slowly
	scroll_screen_buffer_range(0,6,100);
	//clear_screen();
	//draw_4x4_text2('1', '2', 0, 0, green);
	//draw_4x4_text2('3', '4', 0, 4, white);






return 0;
}

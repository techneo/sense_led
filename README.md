# Sense LED Matrix Control Library

A C library for controlling the Raspberry Pi Sense HAT 8x8 LED matrix on QNX operating system. This library provides graphics primitives, text rendering, and emoji display capabilities through I2C communication with the Sense HAT's ATTINY88 LED controller.

## Features

- **Graphics Primitives**: Draw pixels, lines, circles, squares, and filled rectangles
- **Text Rendering**: 4x4 font for displaying alphanumeric characters
- **Emoji/Digit Display**: 8x8 bitmaps for digits 0-9 and various emojis
- **Scrolling Display**: Horizontal scrolling with configurable speed for text/emoji sequences
- **Color Support**: RGB color definitions with brightness control
- **I2C Communication**: QNX-specific SMBus implementation for Sense HAT communication

## Architecture

### Core Modules

#### `lib_i2c.c` / `rpi_i2c.h`
I2C communication layer for QNX. Provides SMBus-style interface for reading/writing to the Sense HAT LED controller via `/dev/i2c*` device using QNX's devctl() API.

**Key Functions:**
- `smbus_write_block_data()` - Write block of data to I2C register
- `smbus_read_byte_data()` - Read byte from I2C register
- `smbus_cleanup()` - Close I2C connection

#### `sense_graphics.c` / `sense_graphics.h`
Graphics rendering engine for the 8x8 LED matrix. Handles pixel manipulation and shape drawing with color conversion from 8-bit RGB to the ATTINY88's 5/6-bit format.

**Key Functions:**
- `set_pixel(x, y, color)` - Set single pixel
- `draw_line(x0, y0, x1, y1, color)` - Bresenham line algorithm
- `draw_circle(cx, cy, radius, color)` - Midpoint circle algorithm
- `draw_square_outline(x0, y0, size, color)` - Draw square outline
- `show_matrix()` - Send entire LED buffer via I2C
- `set_dim(factor)` - Adjust brightness (1-31)
- `clear_screen()` - Clear all pixels

#### `sense_text.c` / `sense_text.h`
Text and emoji display system with buffering and scrolling capabilities.

**Key Functions:**
- `set_emoji_at(position, emoji)` - Place emoji in buffer (0-9)
- `scroll_screen_buffer(speed_ms)` - Scroll entire buffer
- `scroll_screen_buffer_range(start, end, speed)` - Scroll specific range
- `draw_emoji(bitmap)` - Display single 8x8 emoji

#### `color_defs.c` / `color_defs.h`
Color definitions and RGB structure.

**Colors Available:**
- red, green, blue, white

#### `large_font_def.c` / `large_font_def.h`
8x8 bitmap definitions for emojis and digits.

**Includes:**
- Digits 0-9 (large 8x8 format)
- Emojis: face, fire, sun, pi symbol
- Punctuation: comma, dot
- Color palette for 8-color mapping

## Hardware

- **Target Device**: Raspberry Pi Sense HAT
- **LED Controller**: ATTINY88
- **Matrix Size**: 8x8 RGB LEDs
- **I2C Address**: 0x46
- **I2C Bus**: `/dev/i2c1` (bus 1)

## Color Format

The library converts standard 8-bit RGB (0-255) to the ATTINY88 format:
- Red/Blue: 5-bit (0-31) via division by 8
- Green: 6-bit (0-63) via division by 4

## Usage Example

```c
#include "sense_graphics.h"
#include "sense_text.h"
#include "large_font_def.h"
#include "color_defs.h"

int main(void) {
    // Clear screen
    clear_screen();

    // Draw shapes
    draw_line(0, 0, 7, 7, blue);
    draw_circle(4, 4, 2, red);
    draw_square_outline(0, 0, 4, green);

    // Display
    show_matrix();

    // Set up scrolling emoji display
    set_emoji_at(0, emoji_digit_2);
    set_emoji_at(1, emoji_digit_0);
    set_emoji_at(2, emoji_digit_2);
    set_emoji_at(3, emoji_digit_6);

    // Scroll at 100ms speed
    scroll_screen_buffer_range(0, 4, 100);

    return 0;
}
```

## Build Requirements

- QNX Neutrino RTOS
- GCC or QNX C compiler
- I2C hardware support in QNX kernel

## Building

Compile all source files and link with QNX I2C libraries:
```bash
gcc -o sense_led sense_led.c sense_graphics.c sense_text.c lib_i2c.c color_defs.c large_font_def.c
```

## File Structure

```
src/
├── lib_i2c.c          # QNX I2C communication implementation
├── rpi_i2c.h          # I2C API definitions
├── sense_graphics.c   # Graphics primitives implementation
├── sense_graphics.h   # Graphics API definitions
├── sense_text.c       # Text/emoji display implementation
├── sense_text.h       # Text/emoji API definitions
├── color_defs.c       # Color constant definitions
├── color_defs.h       # Color type and declarations
├── large_font_def.c   # 8x8 emoji/digit bitmaps
├── large_font_def.h   # Font/emoji declarations
├── small_font.c       # (placeholder)
└── sense_led.c        # Example/demo application
```

## References

- [Raspberry Pi Sense HAT Python Driver](https://github.com/astro-pi/python-sense-hat)
- [Raspberry Pi Sense HAT C Driver](https://github.com/raspberrypi/rpi-sense)
- [QNX I2C Documentation](https://www.kernel.org/doc/Documentation/ABI/testing/sysfs-bus-iio)

## License

Copyright (c) 2024, BlackBerry Limited. All rights reserved.

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.

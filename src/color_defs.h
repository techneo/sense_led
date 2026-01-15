/*
 * color_defs.h
 *
 *  Created on: 05-Oct-2025
 *      Author: suren
 */

#ifndef SRC_COLOR_DEFS_H_
#define SRC_COLOR_DEFS_H_

// color_defs.h
#pragma once

#include <stdint.h>

typedef struct {
    uint8_t r, g, b;
} Color;

extern const Color red;
extern const Color green;
extern const Color blue;
extern const Color white;    // Extend as needed!


#endif /* SRC_COLOR_DEFS_H_ */

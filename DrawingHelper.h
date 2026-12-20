#ifndef DrawingHelper_H
#define DrawingHelper_H

#include "DrmDefinitions.h"
#include "DrmManager.h"
#include "WindowRenderer.h"

#include <stdint.h>

struct drm_square {
    int height;
    int width;
    int color_type;
    uint8_t* data;
};

int CreateSquare(struct drm_square* square, int height, int width);

int ActivateFastBuffer(struct dumb_framebuffer* buffer);

int allocate_ARGB8888(uint8_t* color,uint8_t alpha, uint8_t red, uint8_t green, uint8_t blue);

int DrawSquareToWindow(struct DumbWindow* window, struct drm_square* square, int pos_x, int pos_y);

#endif

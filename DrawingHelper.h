#ifndef DrawingHelper_H
#define DrawingHelper_H

#include "DrmDefinitions.h"
#include "DrmManager.h"
#include "WindowRenderer.h"

#include <stdint.h>

int ActivateFastBuffer(struct dumb_framebuffer* buffer);

int allocate_ARGB8888(uint8_t* color,uint8_t alpha, uint8_t red, uint8_t green, uint8_t blue);

int DrawSquare(struct dumb_framebuffer* fb,struct DumbWindow* window,int x_pos, int y_pos ,int width, int height, int COLORTYPE, void* colors);


#endif

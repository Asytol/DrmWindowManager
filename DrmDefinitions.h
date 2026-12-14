#ifndef DrmDefinitions_H
#define DrmDefinitions_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#include "DrmManager.h"

#define DRM_ARGB_8888 0
#define DRM_XRGB_8888 1
#define DRM_BLWI_88 2


struct WindowFrameBuffer {
	int ColorType;
	uint8_t PixelSize;

	uint8_t* data;
	size_t BufferSize;
};

struct DumbWindow {
	int PositionX;
	int PositionY;

	int width;
	int height;

	bool HasFrame;
	struct WindowFrameBuffer* FrameBuffer;

	int priority;
};

#endif

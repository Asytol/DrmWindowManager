#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#include "DrmManager.h"
#include "DrmDefinitions.h"

struct DumbWindow* CreateWindow(struct DumbWindow* Window,int Width, int Height){
	Window -> PositionX = 0;
	Window -> PositionY = 0;
	Window -> width = Width;
	Window -> height = Height;

	Window -> HasFrame = false;
	Window -> priority = 0;
	return Window;
}

struct WindowFrameBuffer* AssignBufferToWindow(struct WindowFrameBuffer* buffer,struct DumbWindow* Window, int ColorType){

	switch(ColorType){
		case DRM_ARGB_8888:
			buffer -> BufferSize = (Window->width * Window->height) * 4;
			buffer -> PixelSize = 4;
			break;
		case DRM_XRGB_8888:
			buffer -> BufferSize = (Window->width * Window->height) * 4;
			buffer -> PixelSize = 4;
			break;
		case DRM_BLWI_88:
			buffer -> BufferSize = (Window->width * Window->height) * 2;
			buffer -> PixelSize = 2;
			break;
		default:
			printf("Color format not recognized\n");
			exit(1);
	}


	buffer->data = malloc(sizeof(uint8_t ) * buffer->BufferSize);
	memset(buffer->data, 255, buffer->BufferSize);
	Window -> FrameBuffer = buffer;
	return buffer;
}

int FreeWindow(struct DumbWindow* window){
	
	free(window->FrameBuffer->data);
	free(window->FrameBuffer);
	free(window);

	return 0;
}

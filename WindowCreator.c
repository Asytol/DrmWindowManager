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

struct WindowFrameBuffer* AssignBufferToWindow(struct WindowFrameBuffer* Buffer,struct DumbWindow* Window, int ColorType){

	switch(ColorType){
		case DRM_ARGB_8888:
			Buffer -> BufferSize = (Window->width * Window->height) * 4;
			Buffer -> PixelSize = 4;
			break;
		case DRM_XRGB_8888:
			Buffer -> BufferSize = (Window->width * Window->height) * 4;
			Buffer -> PixelSize = 4;
			break;
		case DRM_BLWI_88:
			Buffer -> BufferSize = (Window->width * Window->height) * 2;
			Buffer -> PixelSize = 2;
			break;
		default:
			printf("Color format not recognized\n");
			exit(1);
	}


	Buffer->data = malloc(sizeof(uint8_t ) * Buffer->BufferSize);
	memset(Buffer->data, 255, Buffer->BufferSize);
	Window -> FrameBuffer = Buffer;
	return Buffer;
}

int FreeWindow(struct DumbWindow* window){
	
	free(window->FrameBuffer->data);
	free(window->FrameBuffer);
	free(window);

	return 0;
}

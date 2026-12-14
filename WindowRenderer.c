
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "DrmDefinitions.h"
#include "DrmManager.h"

struct dumb_framebuffer* FrontBuffer;
struct dumb_framebuffer* BackBuffer = NULL;

size_t PixelSize = 4;

int RenderToScreen(){
	struct dumb_framebuffer* PreviousFrontBuffer = FrontBuffer;
	
	FrontBuffer = BackBuffer;
	BackBuffer = PreviousFrontBuffer;
}

int DrawWindow(struct DumbWindow* window){
	if (BackBuffer == NULL){return 1;}
	uint8_t* BufferData = BackBuffer->data;
	memset(BufferData, 0x00, BackBuffer->size);
 
	struct WindowFrameBuffer* WindowBuffer = window->FrameBuffer;

	BufferData += (window->PositionY * BackBuffer->width + 10 * window->PositionY) * PixelSize; 
	BufferData += window->PositionX * PixelSize; 
	
	int width = window->width * PixelSize;

	if (window->PositionX >= BackBuffer->width){
		return 10;
	}
	
	if ((window->width + window->PositionX) > BackBuffer->width){
		width = (BackBuffer->width - window->PositionX)*PixelSize;
	}
	if (width < 0){return 9;}

	for (int i = 0;i < window->height; i++){
		if ((window->PositionY + i) > BackBuffer->height){return 11;}
		
		memcpy(BufferData, (WindowBuffer->data + (i * window->width * WindowBuffer->PixelSize)), width);
		BufferData += BackBuffer->width*PixelSize + 10 * PixelSize;
	}

	RenderToScreen();

	return 0;
}

int AssignFramebuffer(struct dumb_framebuffer* buffer){
	FrontBuffer = buffer;

	BackBuffer = malloc(sizeof(struct dumb_framebuffer ));
	BackBuffer->data = malloc(FrontBuffer->size);
	memcpy(BackBuffer, FrontBuffer, sizeof(struct dumb_framebuffer ));
	memcpy(BackBuffer->data, FrontBuffer->data, FrontBuffer->size);
	PixelSize = buffer->size/(buffer->width * buffer->height);

	printf("Set pixel size to: %ld | size:%d|width:%d|height:%d\n",PixelSize,buffer->size,buffer->width,buffer->height);

	return 0;
}



#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "DrmDefinitions.h"
#include "DrmManager.h"
#include "WindowRenderer.h"

struct dumb_framebuffer* FrontBuffer;
struct dumb_framebuffer* BackBuffer = NULL;
int ErrorAdjustment = 0;
int PixelSize = 4;

int RenderToScreen(){
	struct dumb_framebuffer* PreviousFrontBuffer = FrontBuffer;
	
	FrontBuffer = BackBuffer;
	BackBuffer = PreviousFrontBuffer;
}

char* proc_name = NULL;

int SetProcName(char* name){
	proc_name = name;
}

int DrawFrame(struct DumbWindow* window){
	struct DumbFrame* frame = window->frame;
	uint8_t* BufferData = BackBuffer->data;

	int height = frame->height;
	if (window->PositionY - frame->height < 0 ){
		height = window->PositionY;
	}
	if (height < 0){return -1;}

	BufferData += (((window->PositionY - height) * BackBuffer->width)) * PixelSize;
	BufferData += window->PositionX * PixelSize;

	for (int i = 0; i < height; i++){
		
		memcpy(BufferData, frame->data, window->width*PixelSize);
		BufferData += BackBuffer->width*PixelSize;
	}

	return 0;
}

int DrawWindow(struct DumbWindow* window){
	if (BackBuffer == NULL){return 1;}
	uint8_t* BufferData = BackBuffer->data;
	memset(BufferData, 0x00, BackBuffer->size);
 
	struct WindowFrameBuffer* WindowBuffer = window->FrameBuffer;

	BufferData += (window->PositionY * BackBuffer->width) * PixelSize + ErrorAdjustment * window->PositionY; 
	BufferData += window->PositionX * PixelSize; 
	// -----
	int width = window->width * PixelSize;
	if ((window->width + window->PositionX) > BackBuffer->width){
		width = (BackBuffer->width - window->PositionX)*PixelSize;
	}
	if (width < 0){return 9;}
	// ---
	int height = window->height;
	if ((window->height + window->PositionY) > BackBuffer->height){
		height = (BackBuffer->height - window->PositionY);
	}
	if (height < 0){return 9;}
	// -----
	for (int i = 0;i < window->height; i++){
		if ((window->PositionY + i) > BackBuffer->height){return 11;}
		
		memcpy(BufferData, (WindowBuffer->data + (i * window->width * WindowBuffer->PixelSize)), width);
		BufferData += BackBuffer->width*PixelSize + ErrorAdjustment;
	}

	if (window->HasFrame == true){
		DrawFrame(window);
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
	ErrorAdjustment = 0;
	
	if ((buffer->size - buffer->width*buffer->height) != 0){
		ErrorAdjustment = ((buffer->size - (buffer->width*buffer->height)*PixelSize))/buffer->height;
	}

	printf("Set pixel size to: %d | size:%d|width:%d|height:%d\n",PixelSize,buffer->size,buffer->width,buffer->height);

	return PixelSize;
}


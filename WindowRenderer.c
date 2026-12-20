
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "DrmDefinitions.h"
#include "DrmManager.h"
#include "WindowRenderer.h"

int RenderToScreen(struct dumb_doublebuffer* double_buffer){
	SwapFramebuffers(double_buffer, double_buffer->drm_fd);

}

char* proc_name = NULL;

int SetProcName(char* name){
	proc_name = name;
}

int DrawFrame(struct dumb_doublebuffer* double_buffer,struct DumbWindow* window){
	struct dumb_framebuffer* back_buffer = double_buffer->back;
	struct DumbFrame* frame = window->frame;
	uint8_t* BufferData = back_buffer->data;

	int height = frame->height;
	if (window->PositionY - frame->height < 0 ){
		height = window->PositionY;
	}
	if (height < 0){return -1;}

	BufferData += (((window->PositionY - height) * back_buffer->width)) * back_buffer->pixel_size;
	BufferData += window->PositionX * back_buffer->pixel_size;

	for (int i = 0; i < height; i++){
		
		memcpy(BufferData, frame->data, window->width*back_buffer->pixel_size);
		BufferData += back_buffer->width*back_buffer->pixel_size;
	}

	return 0;
}

int DrawWindow(struct dumb_doublebuffer* double_buffer,struct DumbWindow* window){
	struct dumb_framebuffer* back_buffer = double_buffer->back;

	if (back_buffer == NULL){return 1;}
	uint8_t* BufferData = back_buffer->data;
	memset(BufferData, 0x00, back_buffer->size);
 
	struct WindowFrameBuffer* WindowBuffer = window->FrameBuffer;

	BufferData += (window->PositionY * back_buffer->width) * back_buffer->pixel_size + back_buffer->ErrorAdjustment * window->PositionY; 
	BufferData += window->PositionX * back_buffer->pixel_size; 
	// -----
	int width = window->width * back_buffer->pixel_size;
	if ((window->width + window->PositionX) > back_buffer->width){
		width = (back_buffer->width - window->PositionX)*back_buffer->pixel_size;
	}
	if (width < 0){return 9;}
	// ---
	int height = window->height;
	if ((window->height + window->PositionY) > back_buffer->height){
		height = (back_buffer->height - window->PositionY);
	}
	if (height < 0){return 9;}
	// -----
	for (int i = 0;i < window->height; i++){
		if ((window->PositionY + i) > back_buffer->height){return 11;}
		
		memcpy(BufferData, (WindowBuffer->data + (i * window->width * WindowBuffer->PixelSize)), width);
		BufferData += back_buffer->width*back_buffer->pixel_size + back_buffer->ErrorAdjustment;
	}

	if (window->HasFrame == true){
		DrawFrame(double_buffer,window);
	}

	RenderToScreen(double_buffer);

	return 0;
}


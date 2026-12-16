#include "DrmDefinitions.h"
#include "DrmManager.h"
#include "WindowRenderer.h"

#include <stdint.h>
#include <stdbool.h>

uint8_t* FastBuffer;
bool FastBufferActivated = false;
int FastBufferSize;

struct DrawChunk{
	int height;
	int width;
	int pos_y;
	int pos_x;

	uint8_t* data;
};

int ActivateFastBuffer(struct dumb_framebuffer* buffer){
	if (FastBufferActivated == true){return -1;}
	FastBufferSize = buffer->width * buffer->pixel_size;
	FastBuffer = malloc(FastBufferSize);
	FastBufferActivated = true;
	return 0;
}

int FillFastBuffer(uint8_t* buffer,int buffer_length, int destination_length){
	if(FastBufferActivated == false){return -1;}
	int BufferPosition = 0;

	while(true){
		memcpy(FastBuffer + BufferPosition, buffer, buffer_length);

		BufferPosition += buffer_length;
		if (BufferPosition >= destination_length){
			break;
		}
	}

	return 0;
}

int allocate_ARGB8888(uint8_t* color,uint8_t alpha, uint8_t red, uint8_t green, uint8_t blue){
	color = malloc(sizeof(uint8_t) * 4);

	color[0] = alpha; color[1] = red; color[2] = green; color[3] = blue;
	return 0;
}

int DrawSquare(struct dumb_framebuffer* fb,struct DumbWindow* window,int x_pos, int y_pos ,int width, int height, int COLORTYPE, void* colors){
	struct WindowFrameBuffer* window_buffer = window->FrameBuffer;
	uint8_t* data_ptr = window_buffer->data;

	data_ptr += x_pos * fb->pixel_size;
	data_ptr += y_pos * window->width * fb->pixel_size;

	if (COLORTYPE == 0){
		uint8_t* ARGB = (uint8_t* )colors;
		
		if (FillFastBuffer(ARGB, 4, width * fb->pixel_size) < 0){
			printf("Enable fast buffer with 'ActivateFastBuffer()\n");
			return -1;
		}
		for(int i = 0; i < height; i++){
			memcpy(data_ptr, FastBuffer, width * fb->pixel_size);
			data_ptr += window->width * fb->pixel_size;
		}
		return 0;
	}
	if (COLORTYPE == 1){
		uint8_t* XRGB = (uint8_t* )colors;
		
		if (FillFastBuffer(XRGB, 4, width * fb->pixel_size) < 0){
			printf("Enable fast buffer with 'ActivateFastBuffer()\n");
			return -1;
		}
		for(int i = 0; i < height; i++){
			memcpy(data_ptr, FastBuffer, width * fb->pixel_size);
			data_ptr += window->width * fb->pixel_size;
		}
		return 0;
	}

	return -1;
}

int DrawChunk(struct dumb_framebuffer* fb, struct DumbWindow* window, struct DrawChunk* chunk){
	uint8_t* data_ptr = window->FrameBuffer->data;	

	data_ptr += chunk->pos_x * fb->pixel_size;
	data_ptr += chunk->pos_y* window->width* fb->pixel_size; 

	for (int i = 0; i < chunk->height; i++){
		memcpy(data_ptr,chunk->data,chunk->width * fb->pixel_size);
		data_ptr += window->width* fb->pixel_size;
	}
}
#include "DrawingHelper.h"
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

int CreateSquare(struct drm_square* square,int height, int width){

	square->height = height;
	square->width = width;

	square->data = malloc(sizeof(uint8_t) * height * width * 4);

	return 0;
}

int DrawSquareToWindow(struct DumbWindow* window, struct drm_square* square, int pos_x, int pos_y){
	struct WindowFrameBuffer* window_buffer = window->FrameBuffer;
	uint8_t* data_ptr = window_buffer->data;

	data_ptr += pos_x * window_buffer->PixelSize;
	data_ptr += pos_y * window->width * window_buffer->PixelSize;
	
	uint8_t* sq_data_ptr = square->data;
	for(int i = 0; i < square->height; i++){
		memcpy(data_ptr, sq_data_ptr, square->width * window_buffer->PixelSize);

		data_ptr += window->width * window_buffer->PixelSize;
		sq_data_ptr += square->width * window_buffer->PixelSize;
	}


	return 0;
}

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

int DrawChunk(struct dumb_framebuffer* fb, struct DumbWindow* window, struct DrawChunk* chunk){
	uint8_t* data_ptr = window->FrameBuffer->data;	

	data_ptr += chunk->pos_x * fb->pixel_size;
	data_ptr += chunk->pos_y* window->width* fb->pixel_size; 

	for (int i = 0; i < chunk->height; i++){
		memcpy(data_ptr,chunk->data,chunk->width * fb->pixel_size);
		data_ptr += window->width* fb->pixel_size;
	}
}
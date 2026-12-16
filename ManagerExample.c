#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

#include "DrmManager.h"
#include "DrmDefinitions.h"
#include "WindowCreator.h"
#include "WindowRenderer.h"
#include "InputHelper.h"
#include "DrawingHelper.h"

#define WindowColor 255

//Game portion
struct Object {
	
};



//Drm portion
int HandleInput(struct KeyboardEvent* event, struct DumbWindow* window){
	
	if (event->buffer[0] == 'd'){
		window->PositionX++;
		ClearKeyboardBuffer(event);
	}
	else if (event->buffer[0] == 'a'){
		window->PositionX--;
		printf("yes\n");
		ClearKeyboardBuffer(event);
	}
	else if (event->buffer[0] == 'w'){
		window->PositionY--;
		ClearKeyboardBuffer(event);
	}
	else if (event->buffer[0] == 's'){
		window->PositionY++;
		ClearKeyboardBuffer(event);
	}

}

struct KeyboardEvent* key_event;

int main(int argc, char** argv){
	
	struct dumb_framebuffer fb;

	if (OpenFrameBuffer(argc, argv, &fb) != 1){
		printf("Failed to open frame buffer");
		return 1;
	}

	AssignFramebuffer(&fb);

	struct DumbWindow MainWindow;
	CreateWindow(&MainWindow,300, 300);
	
	MainWindow.PositionX = 1;
	MainWindow.PositionY = 302;
	MainWindow.HasFrame = false;

	struct WindowFrameBuffer FrameBuffer;
	AssignBufferToWindow(&FrameBuffer,&MainWindow, DRM_ARGB_8888);
	
	memset(FrameBuffer.data, WindowColor,300*300*4);

	uint8_t* colors;
	ActivateFastBuffer(&fb);

	allocate_ARGB8888(colors, 255, 240, 20, 40);
	DrawSquare(&fb,&MainWindow,  20, 20, 40, 40, DRM_ARGB_8888, colors);

	tty_raw(0);

	key_event = StartListener(0);
	
	while(1){
		DrawWindow(&MainWindow);

		HandleInput(key_event, &MainWindow);
	}

	tty_reset(0);

	return 0;
}

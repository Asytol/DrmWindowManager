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
	
	struct dumb_framebuffer front_fb;
	struct dumb_framebuffer back_fb;
	struct dumb_doublebuffer double_fb;

	double_fb.front = &front_fb; double_fb.back = &back_fb; 

	if (OpenFrameBuffer(argc, argv, &double_fb) != 1){
		printf("Failed to open frame buffer");
		return 1;
	}
	printf("succesfully opened frame buffer\n");

	struct DumbWindow MainWindow;
	CreateWindow(&MainWindow,300, 300);
	
	MainWindow.PositionX = 1;
	MainWindow.PositionY = 302;
	MainWindow.HasFrame = false;

	struct WindowFrameBuffer FrameBuffer;
	AssignBufferToWindow(&FrameBuffer,&MainWindow, DRM_ARGB_8888);

	memset(FrameBuffer.data, WindowColor,300*300*4);

	struct drm_square square;
	CreateSquare(&square, 40, 40);
	memset(square.data, 0x00, 40*40*4);

	DrawSquareToWindow(&MainWindow, &square, 20, 20);

	tty_raw(0);

	key_event = StartListener(0);
	
	printf("Starting main loop\n");
	while(1){
		DrawWindow(&double_fb,&MainWindow);

		HandleInput(key_event, &MainWindow);
	}

	tty_reset(0);

	return 0;
}

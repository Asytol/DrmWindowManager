#include <stdint.h>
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

int HandleInput(struct KeyboardEvent event, struct DumbWindow* window){
	if (event.buffer[0] == 'd'){
		window->PositionX++;
	}
	else if (event.buffer[0] == 'a'){
		window->PositionX--;
	}
	else if (event.buffer[0] == 'w'){
		window->PositionY -= 1;
	}
	else if (event.buffer[0] == 's'){
		window->PositionY += 1;
	}

}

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
	struct KeyboardEvent event;
	
	while(1){
		DrawWindow(&MainWindow);

		GetKeyboardEvent(0,&event);
		HandleInput(event, &MainWindow);
	}

	tty_reset(0);

	return 0;
}

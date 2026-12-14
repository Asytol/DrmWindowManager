#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

#include "DrmManager.h"
#include "DrmDefinitions.h"
#include "WindowCreator.h"
#include "WindowRenderer.h"
#include "InputHelper.h"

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

	struct WindowFrameBuffer FrameBuffer;
	AssignBufferToWindow(&FrameBuffer,&MainWindow, DRM_ARGB_8888);
	
	memset(FrameBuffer.data, WindowColor,300*300*4);

	tty_raw(0);
	struct KeyboardEvent event;

	while(1){
		GetKeyboardEvent(0,&event);
		HandleInput(event, &MainWindow);
		printf("event: %s\n", event.buffer);

		DrawWindow(&MainWindow);
	}

	tty_reset(0);

	return 0;
}

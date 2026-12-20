This documentation will be divided into chapters and files

Compile:
gcc -o "executable_name" "program_name".c DrmManager.c WindowCreator.c WindowRenderer.c InputHelper.c DrawingHelper.c -I/usr/include/drm -ldrm
gcc -o ManagerExample ManagerExample.c DrmManager.c WindowCreator.c WindowRenderer.c InputHelper.c DrawingHelper.c -I/usr/include/drm -ldrm


**Order of operations**
!This explains different things that need to be done when using this library!

-- *DrmManager.h :: OpenFrameBuffer* --
The first thing you should do is open the *drm* and commit the frame buffer using 'OpenFrameBuffer()'; In order to make it easier to use double buffering and vsync you input a pointer to a 'struct double_buffer' which will contain a front buffer, back buffer, crtc&cencoder and connector.

The function *mmaps* and commits a framebuffer to the *drm*. Any data written to fb->data will be directly rendered to the screen. You can choose to only use one of the buffers, but that will cause bigger screen tearing. It is recommended to write data to the *back* buffer then use 'SwapFramebuffers()' to swap to the *front* buffer. This will commit the *back* buffer to be swapped with *front* buffer and rendered.

-- *WindowCreator.h :: CreateWindow* --
Unless you intend to draw directly to the buffer without any windows then you should call CreateWindow to create a window structure. This just initialises a DumbWindow struct, which is easy to initialise on your own.

-- *WindowCreator.h :: AssignBufferToWindow* -- 
Assigns a buffer to the window which you can directly memccpy data to. Like the function 'CreateWindow()' it is very primitive and can be replicated yourself, it's just a helper function to organise things.

-- *InputHelper.h :: tty_raw* --
Sets the required flags on the specified terminal in order to get regular input. This disables the need to use "enter" key to commit the buffer, turns echo off, turns signal chars off and sets some other flags. This is recommended if you want to handle inputs in a similair way to a regular x11 or wayland application would.

This does not make the inputs async, you need to use 'StartListener()' for that.

-- *InputHelper.h :: StartListener* --
This forks the application and mmaps a KeyboardEvent that is shared between the application. The forked application listens for inputs continuesly and writes those inputs to the mmaped KeyboardEvent.

-- *General* --
Now the drm should be set up. In order for the appliction to keep rendering to the screen you need to trap it inside an infinite while loop, (until interrupted). 

-- *WindowRenderer.h :: DrawWindow* --
If you intend to draw directly to the buffer then you should call 'SwapFrameBuffers()' in order to double buffer. If you render using windows then you should call this function once in the while loop.


**DrmManager**
*Usage:*
Main usage is to open the drm and commit a framebuffer for you to use. 
It's secondary use is to swap buffers when double buffering and commiting data when a flip event is reached.

*Contents:*
// exposed but shouldn't be used. It's used internally.
int create_fb(int drm_fd, uint32_t width, uint32_t height, struct dumb_framebuffer* fb);

//Is used to open *drm* and commit the first framebuffer
int OpenFrameBuffer(int argc, char** argv, struct dumb_framebuffer* fb);

//Used to swap framebuffers when double buffering
int SwapFramebuffers(struct dumb_doublebuffer* double_buffer, int drm_fd);

// A framebuffer that the drm can render on the display
struct dumb_framebuffer {
	uint32_t id; // fb id
	uint32_t width; // the resolution width
	uint32_t height; // the resolution height
	uint32_t stride; // 
	uint32_t handle; // 
	uint32_t size; // size of the fb - often width * height * pixel_size. but due to overlapping regions and drivers, the size can have an offset.

	uint8_t* data; // the data printed to the monitor
	uint8_t pixel_size; //the size of each pixel, 4 if ARGB
	int ErrorAdjustment; // if size is mismatched with the resolution it adds this to fb
};

//The match of compatible *crtc* and *encoder* types.
struct crtc_encoder_combo {
	uint32_t crtc; 
	uint32_t encoder;
};

//A struct with 2 buffers to help with double buffering, *front* is rendered, *back* is written to, use 'SwapFrameBuffers()' to swap them.
struct dumb_doublebuffer {
	struct dumb_framebuffer* front;
	struct dumb_framebuffer* back;
	struct crtc_encoder_combo* crtc_encoder;
	drmModeConnector* connector;
};


**WindowCreator**
*Usage:*
Main usage is to create a window structure.
It's contents are mostly useless as most of them can be replicated in a few lines of code.

*Contents:*
//A helper function to initialise a DumbWindow struct.
struct DumbWindow* CreateWindow(struct DumbWindow* Window,int Width, int Height);

//Helps you assign a buffer to the window, if you put data into the buffer it's displayed on screen in the window.
struct WindowFrameBuffer* AssignBufferToWindow(struct WindowFrameBuffer* buffer,struct DumbWindow* Window, int ColorType);

**WindowRenderer**
*Usage:*
Main usage is to draw windows to the screen. You input Window structs and it draws directly to the monitor using the framebuffer you provide.

*Contents:*
//Used to render a window to the screen, uses double rendering
int DrawWindow(struct dumb_doublebuffer* double_buffer,struct DumbWindow* window);

//If you don't render directly to the screen then this isn't used much. If you render directly to the screen then in order to use double buffering you must call this or swap buffers yourself by calling 'SwapFrameBuffers()' from DrmManager.h,
int RenderToScreen(struct dumb_doublebuffer* double_buffer);
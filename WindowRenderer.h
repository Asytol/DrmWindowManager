#ifndef WindowRenderer_H
#define WindowRenderer_H

static int PixelSize = 4;

int DrawWindow(struct DumbWindow* window);

int AssignFramebuffer(struct dumb_framebuffer* buffer);

#endif

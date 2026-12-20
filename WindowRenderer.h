#ifndef WindowRenderer_H
#define WindowRenderer_H

int RenderToScreen(struct dumb_doublebuffer* double_buffer);

int DrawWindow(struct dumb_doublebuffer* double_buffer,struct DumbWindow* window);

#endif

#ifndef WindowCreator_H
#define WindowCreator_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

#include "DrmManager.h"
#include "DrmDefinitions.h"

struct DumbWindow* CreateWindow(struct DumbWindow* Window,int Width, int Height);

struct WindowFrameBuffer* AssignBufferToWindow(struct WindowFrameBuffer* buffer,struct DumbWindow* Window, int ColorType);

int FreeWindow(struct DumbWindow* window);

#endif

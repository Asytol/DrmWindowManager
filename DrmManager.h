#ifndef DrmManager_H
#define DrmManager_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <drm/drm.h>
#include <fcntl.h>

#include <drm/drm_fourcc.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <sys/mman.h>
#include <string.h>
#include <math.h>

struct dumb_framebuffer {
	uint32_t id;
	uint32_t width;
	uint32_t height;
	uint32_t stride;
	uint32_t handle;
	uint32_t size;

	uint8_t* data;
	uint8_t pixel_size;
	int ErrorAdjustment;
};

struct crtc_encoder_combo {
	uint32_t crtc;
	uint32_t encoder;
};

struct dumb_doublebuffer {
	struct dumb_framebuffer* front;
	struct dumb_framebuffer* back;
	struct crtc_encoder_combo crtc_encoder;
	drmModeConnector* connector;
	int drm_fd;
};


struct crtc_encoder_combo _GetConnectorCrtc(int drm_fd, drmModeRes* res, drmModeConnector* connector, uint32_t* taken_crtcs);

void PrintDrmModeMode(drmModeModeInfoPtr infoPtr);

void PrintConnector(drmModeConnector connector);

void PrintDrmResource(drmModeRes resource, int drm_fd);

void PrintConnectorOptions(drmModeRes* res, int drm_fd);

int SwapFramebuffers(struct dumb_doublebuffer* double_buffer, int drm_fd);

int create_fb(int drm_fd, uint32_t width, uint32_t height, struct dumb_doublebuffer *double_buffer);

int OpenFrameBuffer(int argc, char** argv, struct dumb_doublebuffer* double_buffer);

#endif

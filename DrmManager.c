#include "DrmManager.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <drm/drm.h>
#include <fcntl.h>
#include <dirent.h>

#include <drm/drm_fourcc.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <sys/mman.h>
#include <string.h>
#include <math.h>

/*
struct dumb_framebuffer {
	uint32_t id;
	uint32_t width;
	uint32_t height;
	uint32_t stride;
	uint32_t handle;
	uint64_t size;

	uint8_t* data; //al the pixels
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
};
*/

struct crtc_encoder_combo GetConnectorCrtc (int drm_fd, drmModeRes* res, drmModeConnector* connector, uint32_t* taken_crtcs){
	printf("Searching for possible crtc..\n");

	for (int i = 0; i < connector -> count_encoders; i++){

		drmModeEncoder* encoder = drmModeGetEncoder(drm_fd, connector -> encoders[i]);

		for (int u = 0; u < res -> count_crtcs; u++){
			uint32_t bit = 1 << u;

			if ((encoder -> possible_crtcs & bit) == 0){
				continue;
			}

			if (*taken_crtcs & bit){
				continue;
			}

			drmModeFreeEncoder(encoder);
			*taken_crtcs |= bit;

			struct crtc_encoder_combo combo = { .crtc = res -> crtcs[i], .encoder = connector -> encoders[i]};
			printf("Found encoder %d with crtc %d! \n", i, u);
			return combo;

		}
		drmModeFreeEncoder(encoder);

	}

	printf("No possible crtcs found, exiting..\n");
	exit(0);
}

void PrintDrmModeMode(drmModeModeInfoPtr infoPtr){
	drmModeModeInfo info = *infoPtr;

	printf("\n---________---\n");

	printf("clock:  %d\n", info.clock);
	printf("hdisplay:  %d | hsync_start:  %d | hsync_end:  %d | htotal:  %d | hskew:  %d\n", info.hdisplay, info.hsync_start, info.hsync_end, info.htotal, info.hskew); 
	printf("vdisplay:  %d | vsync_start:  %d | vsync_end:  %d | vtotal:  %d | vscan:  %d\n", info.vdisplay, info.vsync_start, info.vsync_end, info.vtotal, info.vscan);

	printf("vrefresh: %d\n", info.vrefresh);

	printf("flags: %d\n", info.flags);
	printf("type: %d\n", info.type);

	printf("---________---\n\n");
}

void PrintConnector(drmModeConnector connector){
	printf("\n-------------------------------------------\n");

	printf("connector_id: %d\n", connector.connector_id);
	printf("encoder_id: %d\n", connector.encoder_id);
	printf("connector_type: %d\n", connector.connector_type);
	printf("connector_type_id: %d\n", connector.connector_type_id);
	printf("Connection.\n");
	printf("mmWidth: %d   | mmHeight: %d\n", connector.mmWidth, connector.mmHeight);
	printf("subpixel: \n");

	printf("count_modes: %d\n", connector.subpixel);
	for (int i = 0; i < connector.count_modes; i++){
		PrintDrmModeMode(connector.modes + i);
	}


	printf("count_props: %d\n", connector.count_props);
	for (int i = 0; i < connector.count_props; i++){
		printf("prop %d, id:  %d  value:  %ld\n", i, *(connector.props + i), *(connector.prop_values + i));
	}

	printf("count_encoders: %d\n", connector.count_encoders);
	for (int i = 0; i < connector.count_encoders; i++){
		printf("encoder %d:  %d\n", i, *(connector.encoders + i));
	}
	printf("-------------------------------------------\n\n");
}

void PrintDrmResource(drmModeRes resource, int drm_fd){

	printf("count_fbs:  %d\n",resource.count_fbs);
	for (int i = 0; i < resource.count_fbs; i++){
		printf("fbs %d:  %d\n",i,*(resource.fbs + i));
	}

	printf("count_crtcs:  %d\n",resource.count_crtcs);
	for (int i = 0; i < resource.count_crtcs; i++){
		printf("what?\n");
		printf("crtc %d:  %d\n",i , resource.crtcs[i]);
	}

	printf("count_connectors:  %d\n",resource.count_connectors);
	for (int i = 0; i < resource.count_connectors; i++){
		printf("connector %d:  %d\n",i,*(resource.connectors + i));

		drmModeConnector *conn = drmModeGetConnector(drm_fd, resource.connectors[i]);
		PrintConnector(*conn);

		drmModeFreeConnector(conn);
	}

	printf("count_encoders:  %d\n",resource.count_encoders);
	for (int i = 0; i < resource.count_encoders; i++){
		printf("encoder %d:  %d\n",i,*(resource.encoders + i));
	}

	printf("min width: %d    | max width: %d\n", resource.min_width, resource.max_width);
	printf("min height: %d    | max height: %d\n", resource.min_height, resource.max_height);
}

void PrintConnectorOptions(drmModeRes* res, int drm_fd){

	printf("there are %d outlets.\n", res -> count_connectors);

	uint32_t connected_count = 0;
	uint32_t connected_connectors[res -> count_connectors];
	uint32_t unconnected_count = 0;
	uint32_t unconnected_connectors[res -> count_connectors];

	for (int i = 0; i < res -> count_connectors; i++){
		drmModeConnector* connector = drmModeGetConnector(drm_fd, res -> connectors[i]);

		if (connector -> mmWidth == 0 && connector -> mmHeight == 0){
			unconnected_connectors[unconnected_count] = i;
			unconnected_count++;

			drmModeFreeConnector(connector);
			continue;
		}

		connected_connectors[connected_count] = i;
		connected_count++;

		drmModeFreeConnector(connector);
	}

	printf("-- Connected outlets (width / height is bigger than 0):\n");
	printf("-----\n");
	for (uint32_t i = 0; i < connected_count; i++){
		int conn_num = connected_connectors[i];
		drmModeConnector* connector = drmModeGetConnector(drm_fd, res -> connectors[conn_num]);

		printf("connector  %d:     \nmmWidth: %d \nmmHeight: %d\n", conn_num, connector -> mmWidth, connector -> mmHeight);       
		printf("-----\n");
	}

	printf("-- Unconnected outlets (no height/width):\n");
	printf("-----\n");
	for (uint32_t i = 0; i < unconnected_count; i++){
		int conn_num = unconnected_connectors[i];

		printf("Connector  %d:   (no height detected)\n", conn_num);
		printf("-----\n");
	}
}

int SwapFramebuffers(struct dumb_doublebuffer* double_buffer, int drm_fd){
	int Ret;
	
	struct dumb_framebuffer* CommitedBuffer = double_buffer->back;

	Ret = drmModeSetCrtc(drm_fd, double_buffer->crtc_encoder.crtc, CommitedBuffer->id, 0, 0, &double_buffer->connector->connector_id, 1, &double_buffer->connector->modes[0]);
	
	double_buffer->back = double_buffer->front;
	double_buffer->front = CommitedBuffer;

	return Ret;
}

int create_fb(int drm_fd, uint32_t width, uint32_t height, struct dumb_doublebuffer *double_buffer){
	int ret;
	struct dumb_framebuffer* fb = double_buffer->front;

	struct drm_mode_create_dumb create = {
		.width = width,
		.height = height,
		.bpp = 32,
	};

	printf("querying driver specific handles..\n");

	ret = drmIoctl(drm_fd, DRM_IOCTL_MODE_CREATE_DUMB, &create);
	if (ret < 0) {
		printf("didn't manage to query driver specifici handles\n");
		perror("DRM_IOCTL_MODE_CREATE_DUMB");
		exit(0);
	}

	printf("setting fb values.\n");
	fb -> height = height;
	fb -> width = width;
	fb -> stride = create.pitch;
	fb -> handle = create.handle;
	fb -> size = create.size;
	fb -> pixel_size = fb->size/(fb->width * fb->height);
	fb -> ErrorAdjustment = ((fb->size - (fb->width*fb->height)*fb->pixel_size))/fb->height;
	
	uint32_t handles[4] = { fb -> handle };
	uint32_t strides[4] = { fb -> stride };
	uint32_t offsets[4] = { 0 };
	
	printf("stride: %d\n",fb -> stride);
	printf("frame buffer created\n");

	memcpy(double_buffer->back, double_buffer->front, sizeof(*double_buffer->front));

	ret = drmModeAddFB2(drm_fd, width, height, DRM_FORMAT_XRGB8888, handles, strides, offsets, &fb -> id, 0);
	if (ret < 0){
		printf("failed to add framebuffer\n");
		perror("drmModeAddFB2");
		exit(0);
	}

	struct drm_mode_map_dumb map = { .handle = fb -> handle };
	ret = drmIoctl(drm_fd, DRM_IOCTL_MODE_MAP_DUMB, &map);
	if (ret < 0) {
		printf("failed to create map\n");
		exit(0);
	}

	printf("added framebuffer to drm\n");

	fb -> data = mmap(0, fb -> size, PROT_READ | PROT_WRITE, MAP_SHARED, drm_fd, map.offset);
	if (!fb -> data) {
		printf("failed to mmap front fb\n");
		exit(0);
	}

	double_buffer->back -> data = mmap(0, fb->size, PROT_READ | PROT_WRITE, MAP_SHARED, drm_fd, map.offset);
	if (!double_buffer->back -> data) {
		printf("failed to mmap back fb\n");
		exit(0);
	}

	printf("mmaped framebuffer\n");

	//memset(fb -> data, 0x0, fb -> size);

	return 1;
}


int OpenFrameBuffer(int argc, char** argv, struct dumb_doublebuffer* double_buffer){
	//
	// ---------------------------------------------------------
	//opens the dri folder to get cards
	DIR *d;
	struct dirent *dir;
	d = opendir("/dev/dri");
	char CardPath[1024] = { 0 };
	memcpy(CardPath, "/dev/dri/", 9);

	if (!d){
		printf("couldn't open the dri folder\n");
		closedir(d);
		exit(1);
	}

	//finds first available card in dri folder
	printf("/dev/dri folder:\n");
	while((dir = readdir(d)) != NULL){
		printf("%s\n", dir->d_name);
		if (strlen(dir->d_name) < 5){continue;}

		if (strncmp("card",dir->d_name,4) == 0){
			printf("Found card\n");
			memcpy(CardPath + 9, dir->d_name, strlen(dir->d_name));
			break;
		}
	}
	closedir(d);
	
	printf("card path: %s\n", CardPath);
	//
	// ---------------------------------------------------------
	//

	int ptr = open(CardPath, O_RDWR | O_NONBLOCK);

	struct dumb_framebuffer* fb = double_buffer->front;
	drmModeRes* resource = drmModeGetResources(ptr);

	PrintConnectorOptions(resource, ptr);

	// ---------------------------------------------------------
	//Queries the user for the display:
	int num;
	uint32_t taken_crtcs = 0;
	printf("select display to print to: ");
	scanf("%d",&num);

	drmModeConnector* connector = drmModeGetConnector(ptr, resource -> connectors[num]);

	struct crtc_encoder_combo combo = GetConnectorCrtc(ptr, resource, connector, &taken_crtcs);
	printf("selecting best resolution mode.\n");
	drmModeModeInfo modeInfo = connector -> modes[0];
	// ---------------------------------------------------------

	printf("Creating dumb framebuffer with res: (%d, %d)...\n", modeInfo.hdisplay, modeInfo.vdisplay);

	create_fb(ptr, modeInfo.hdisplay, modeInfo.vdisplay, double_buffer);

	drmModeSetCrtc(ptr, combo.crtc, fb -> id, 0, 0, &connector -> connector_id, 1, &connector -> modes[0]);

	printf("set crtc to connector\n");

	double_buffer->connector = connector;
	double_buffer->crtc_encoder = combo;
	double_buffer->drm_fd = ptr;

	return 1;
}
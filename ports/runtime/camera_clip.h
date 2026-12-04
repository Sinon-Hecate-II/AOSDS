#ifndef PORT_CAMERA_CLIP_H
#define PORT_CAMERA_CLIP_H
#include "camera_state.h"
#define PORT_CAMERA_CLIP_VERTICES 12
typedef struct PortCameraClipVertex {PortCameraVertex p;double u,v;} PortCameraClipVertex;
unsigned port_camera_clip_quad(const PortCameraVertex in[4],PortCameraClipVertex out[PORT_CAMERA_CLIP_VERTICES]);
#endif

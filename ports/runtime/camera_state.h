#ifndef PORT_CAMERA_STATE_H
#define PORT_CAMERA_STATE_H
#include "game/camera_pan.h"
typedef struct PortCameraVertex {double x,y,w,clip_x,clip_y,clip_z;} PortCameraVertex;
void port_camera_reset(void);
void port_camera_ai_control(unsigned enabled);
void port_camera_ai_follow_pixel(int x,int y);
int port_camera_preset(unsigned preset);
unsigned port_camera_view_width(void);
unsigned port_camera_view_height(void);
void port_camera_follow(int centre);
int port_camera_busy(void);
int port_camera_pointer_blocked(void);
int port_camera_scroll_tile(int x,int y,int centre);
void port_camera_prepare(int scroll_y_pixels);
void port_camera_prepare_recap(int x,int y,int z);
void port_camera_tile_at(int sx,int sy,int *x,int *y);
void port_camera_pan(int reverse,int frames);
void port_camera_battle_enter(unsigned tile_x,unsigned tile_y);
void port_camera_battle_exit(void);
int port_camera_battle_step(void);
void port_camera_battle_cancel(void);
void port_camera_project(double x,double y,double z,PortCameraVertex *out);
void port_camera_ground(double sx,double sy,double *x,double *y);
int port_camera_screen_tile(int x,int y,unsigned width,unsigned height,int *tile_x,int *tile_y);
void port_camera_quad(double x,double y,double width,double height,int terrain,PortCameraVertex out[4]);
const Camera *port_camera_data(void);
#endif

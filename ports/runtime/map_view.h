#ifndef PORT_MAP_VIEW_H
#define PORT_MAP_VIEW_H
#include <stdint.h>
int port_map_view_init(void);
int port_map_view_init_pair(void);
int port_map_view_draw_other(uint32_t *pixels,unsigned frame);
int port_map_view_draw(unsigned tile_x,unsigned tile_y,uint32_t *pixels);
int port_map_camera_init(void);
/* Cursor tracking uses the persistent map scroll, with original edge margins. */
void port_map_camera_follow(int centre);
unsigned port_map_camera_scroll_x(void);
unsigned port_map_camera_scroll_y(void);
int port_map_camera_draw(unsigned scroll,uint32_t *pixels);
int port_map_camera_draw_current(uint32_t *pixels);
int port_map_camera_draw_hd(unsigned scroll,uint32_t *pixels);
void port_map_camera_point(float x,float y,int *sx,int *sy);
void port_map_camera_outline(uint32_t *,unsigned,unsigned,uint32_t);
unsigned port_map_cloud_pixels(void);
void port_map_camera_effect_cell(uint32_t *,int,int,unsigned,unsigned,
                                 unsigned,const uint8_t *,const uint8_t *);
unsigned port_map_border_kind(void);
void port_map_editor_close(void);
void port_map_editor_suspend(void);
void port_map_editor_reset_view(void);
/* Draft cells and units are rendered in a private scene with camera preset 1. */
int port_map_editor_draw(const uint16_t *codes, const uint8_t *terrain,
                         const uint8_t *placements, unsigned width, unsigned height,
                         const uint8_t armies[5], unsigned cursor_x, unsigned cursor_y,
                         unsigned tick, int erase, uint32_t *pixels);
int port_map_recap_draw(const uint16_t *codes,const uint8_t *terrain,unsigned width,unsigned height,const uint8_t armies[5],unsigned map_id,int x,int y,int z,unsigned tick,uint32_t *pixels);
void port_map_camera_airborne_cell(uint32_t *pixels,int x,int y,unsigned width,unsigned height,
                                   int altitude,unsigned flip,const uint8_t *image,const uint8_t *palette);
#endif

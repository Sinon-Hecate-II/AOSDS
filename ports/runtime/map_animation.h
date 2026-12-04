#ifndef PORT_MAP_ANIMATION_H
#define PORT_MAP_ANIMATION_H
#include <stdint.h>
#include <stddef.h>
int port_map_animation_init(void);
void port_map_animation_bind(void);
int port_map_animation_palette(uint8_t *palette,size_t capacity);
int port_map_animation_ground_tiles(uint8_t *tiles,size_t capacity,uint16_t *map,unsigned view_x,unsigned view_y);
unsigned port_map_ground_model(unsigned cell);
/* Map3d_DrawTile reverses the vertex order for X and swaps pairs for Y. */
enum { PORT_MAP_MODEL_FLIP_X = 0x4000, PORT_MAP_MODEL_FLIP_Y = 0x8000 };
int port_map_animation_hq_tiles(uint8_t *tiles,size_t capacity);
void port_map_animation_tick(uint32_t frame);
const uint8_t *port_map_animation_units(void);
const uint8_t *port_map_animation_marks(void);
const uint8_t *port_map_animation_walk_units(void);
const uint8_t *port_map_animation_terrain(void);
const uint8_t *port_map_animation_tall(void);
unsigned port_map_animation_hq_frame(void);
int port_map_moving_draw_retail(uint32_t *,unsigned,unsigned,unsigned,int,int,unsigned);
int port_map_moving_draw(uint32_t *,unsigned,unsigned,unsigned,int,int,unsigned);
#endif

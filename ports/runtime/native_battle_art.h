#ifndef AWDS_NATIVE_BATTLE_ART_H
#define AWDS_NATIVE_BATTLE_ART_H
#include "types.h"
#include <stddef.h>
#include <stdint.h>
#include "game/tile_point.h"
#include "game/tile_offset.h"
#include "game/force_rank_screen.h"
#include "game/camera_preset.h"
#include "sdk/fx.h"
typedef volatile s32 DirectVolatileS32;
/* Serialized little-endian values, on the supported little-endian native hosts. */
int port_battle_art_read(const char *name,const char magic[4],void *dest,size_t size);
int port_native_battle_art_load(void);
u8 *port_battle_art_alloc(const char *name,const char magic[4],size_t limit,size_t *size);
typedef struct FactoryPicture {char image[32],palette[32];u16 cells[64];} FactoryPicture;
typedef struct FactoryIcon {unsigned width,height,bank;const u8 *tiles;} FactoryIcon;
extern FactoryPicture factory_pictures[27][5];
extern FactoryIcon factory_icons[336];
extern char move_files[27][6][32];
extern u16 port_unit_map_sounds[27],port_unit_map_cargo_sounds[27];
extern s16 port_unit_map_steps[27];
extern u8 info_production_frame[0x364],info_small_font[0x800];
extern u8 factory_icon_palettes[6][32],factory_targets[27][64],factory_move_icons[28];
extern char land_tiles[4][10],land_flat[4][10],land_pal[4][10],land_bg_pal[4][10];
extern u8 land_owner_palettes[4][96];
extern u32 port_unit_sounds[27][6];
extern u8 port_unit_cue_lengths[12];
#define FIELD_ART(type,name,dimensions,section,address,size) extern type name dimensions;
#include "field_art_layout.inc"
#undef FIELD_ART
#endif

/* Battlefield playback for committed power effects. The activation callbacks
 * still own HP, fuel, weather, and unit placement. This queue only animates. */
#include "camera_state.h"
#include "map_view.h"
#include "game/visual_mode.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/blast_effects.h"
#include "retail_ai/sprite_transport.h"
#endif



static struct {
 struct { u8 x, y, kind; } effects[MAP_UNIT_COUNT + 3];
 unsigned count, next, age, co, block;
 int collecting, scrolling;
 struct { unsigned x,y,age; int active;
#ifdef AWDS_RETAIL_AI_INTEGRATION
  SpriteAnim sprite;
#endif
 } highlights[24];
 unsigned highlight_delay,highlight_count;
 unsigned tiles_size;
 u8 bolt_tiles[4096], bolt_palette[32];
 unsigned bolt_size;
#ifdef AWDS_RETAIL_AI_INTEGRATION
 SpriteAnim sprite;
#endif
 u8 tiles[8192], palette[32];
 PresentBg bolt;
} power_field;

static int power_field_pending(void)
{
 return power_field.next<power_field.count || power_field.highlight_count;
}

static void power_field_reset(void)
{
 power_field.count=power_field.next=0;
 power_field.collecting=0;
 power_field.highlight_count=0;
 memset(power_field.highlights,0,sizeof(power_field.highlights));
}

static int power_field_supported(void)
{
 return present_enabled && MAP_STATE->visualMode != VISUAL_NONE;
}

static void power_field_begin(unsigned co,unsigned block)
{
 power_field_reset();
 power_field.count=power_field.next=power_field.age=0;
 power_field.highlight_delay=0;
 power_field.scrolling=0;
 power_field.tiles_size=0;
 power_field.co=co;
 power_field.block=block;
 power_field.collecting=power_field_supported();
}

static void power_field_end(void)
{
 power_field.collecting=0;
}

static void power_field_add(unsigned x,unsigned y,enum PowerFieldEffect kind)
{
 if (!power_field.collecting || power_field.count>=ARRAY_COUNT(power_field.effects))
  return;
 if (!MAP_STATE->mapTiles->unk_2338[MAP_TILE_INDEX(x,y)]) return;
 if (kind==FIELD_HIGHLIGHT) {
  for (unsigned i=0;i<power_field.count;++i)
   if (power_field.effects[i].kind==kind && power_field.effects[i].x==x &&
       power_field.effects[i].y==y) return;
 }
 unsigned index=power_field.count++;
 power_field.effects[index].x=x;
 power_field.effects[index].y=y;
 power_field.effects[index].kind=kind;
}

static int power_field_load(void)
{
 const CoPowerBlock *block=&gCoTable[power_field.co].blocks[power_field.block];
 if (block->highlightEffect>=ARRAY_COUNT(power_effect_files) ||
     block->highlightColor>=ARRAY_COUNT(power_effect_palettes)) return -1;
 port_file_register(power_field.tiles,sizeof(power_field.tiles));
 power_field.tiles_size=File_UnpackTo(power_field.tiles,power_effect_files[block->highlightEffect]);
 if (power_field.tiles_size<4096) return -1;
 u8 *palette=transition_read(power_effect_palettes[block->highlightColor],32);
 if (!palette) return -1;
 memcpy(power_field.palette,palette,32);
 free(palette);
 return 0;
}

static int power_field_load_bolt(void)
{
 PresentBg *bolt=&power_field.bolt;
 port_file_register(bolt->tiles,sizeof(bolt->tiles));
 port_file_register(bolt->map,sizeof(bolt->map));
 bolt->ts=File_UnpackTo(bolt->tiles,"/syogun/1fe");
 if (!bolt->ts || File_UnpackTo(bolt->map,"/syogun/1fd")!=2048) return -1;
 u8 *palette=transition_read("/syogun/1ff",32);
 if (!palette) return -1;
 memcpy(bolt->palette,palette,32);
 free(palette);
 bolt->ps=32;
 bolt->w=bolt->h=32;
 bolt->bpp=4;
#ifdef AWDS_RETAIL_AI_INTEGRATION
 port_file_register(power_field.bolt_tiles,sizeof(power_field.bolt_tiles));
 power_field.bolt_size=File_UnpackTo(power_field.bolt_tiles,"/syogun/1fb");
 if (!power_field.bolt_size) return -1;
 palette=transition_read("/syogun/1fc",32);
 if (!palette) return -1;
 memcpy(power_field.bolt_palette,palette,32);
 free(palette);
#endif
 return 0;
}

static unsigned power_field_sprite_frame(unsigned age)
{
 static const u8 step[]={3,6,9,12,14,16,18};
 unsigned frame=0;
 while (frame<ARRAY_COUNT(step) && age>=step[frame]) ++frame;
 return frame;
}

/* PowerBonus_ApplyNextUnit schedules a new effect every five frames.
 * Existing effects continue while the camera finds the next visible unit. */
static int power_field_draw_highlights(u32 *pixels)
{
#ifdef AWDS_NATIVE
 extern u8 port_direct_data_02166eb4[8];
#define highlight_cells port_direct_data_02166eb4
#else
 static const u8 highlight_cells[]={
#include "data/main/data_02166eb4.inc.c"
 };
#endif
 const CoPowerBlock *block=&gCoTable[power_field.co].blocks[power_field.block];
 if (!power_field.tiles_size && power_field_load()) return -1;
 if (power_field.next<power_field.count &&
     power_field.effects[power_field.next].kind==FIELD_HIGHLIGHT && !power_field.highlight_delay) {
  unsigned i=power_field.next;
  unsigned x=power_field.effects[i].x,y=power_field.effects[i].y;
  if (!power_field.scrolling) power_field.scrolling=port_camera_scroll_tile(x,y,0);
  if (power_field.scrolling && !port_camera_busy()) {
   unsigned slot=0;
   while (slot<ARRAY_COUNT(power_field.highlights) && power_field.highlights[slot].active) ++slot;
   if (slot==ARRAY_COUNT(power_field.highlights)) return -1;
   power_field.highlights[slot].active=1;
   power_field.highlights[slot].age=0;
   power_field.highlights[slot].x=x;
   power_field.highlights[slot].y=y;
#ifdef AWDS_RETAIL_AI_INTEGRATION
   if (power_field.block==POWER_SUPER) {
#ifdef AWDS_NATIVE
    extern u8 port_direct_gTileSpriteFile[516];
#define animation port_direct_gTileSpriteFile
#else
    static const _Alignas(4) u8 animation[]={
#include "data/main/gTileSpriteFile.inc.c"
    };
#endif
    SpriteAnim *sprite=&power_field.highlights[slot].sprite;
    PortRetailAiSprite_Init(sprite,animation,0,SPRITE_ANIM_HALFWORD_FILE);
    PortRetailAiSprite_SetAnimation(sprite,0);
   }
#endif
   ++power_field.highlight_count;
   ++power_field.next;
   power_field.scrolling=0;
   power_field.highlight_delay=5;
   unsigned sound=block->sounds[power_field.next&1];
   if (sound) port_unit_audio_effect(sound);
  }
 }
 port_map_camera_follow(0);
 if (port_map_camera_draw_current(pixels)) return -1;
 for (unsigned i=0;i<ARRAY_COUNT(power_field.highlights);++i) {
  if (!power_field.highlights[i].active) continue;
  int x,y,playing=1;
  unsigned age=power_field.highlights[i].age++;
  port_map_camera_point(power_field.highlights[i].x*16+8,
                        power_field.highlights[i].y*16+8,&x,&y);
#ifdef AWDS_RETAIL_AI_INTEGRATION
  if (power_field.block==POWER_SUPER) {
   SpriteAnim *sprite=&power_field.highlights[i].sprite;
   if (sprite->cells)
    piece(pixels,power_field.tiles,power_field.tiles_size,power_field.palette,sprite->cells,0,x,y);
   playing=PortRetailAiSprite_Advance(sprite);
  } else
#endif
  {
   if (age<20)
    piece(pixels,power_field.tiles,power_field.tiles_size,power_field.palette,
          highlight_cells,power_field_sprite_frame(age)*16,x,y);
   playing=age<19;
  }
  if (!playing) {
   power_field.highlights[i].active=0;
   --power_field.highlight_count;
  }
 }
 if (power_field.highlight_delay) --power_field.highlight_delay;
 return 1;
}

static int power_field_draw(u32 *pixels)
{
 if (power_field.highlight_count ||
     (power_field.next<power_field.count && power_field.effects[power_field.next].kind==FIELD_HIGHLIGHT))
  return power_field_draw_highlights(pixels);
 unsigned index=power_field.next;
 unsigned x=power_field.effects[index].x,y=power_field.effects[index].y;
 unsigned kind=power_field.effects[index].kind,age=power_field.age;
 if (!power_field.scrolling)
  power_field.scrolling=port_camera_scroll_tile(x,y,0);
 port_map_camera_follow(0);
 if (port_map_camera_draw_current(pixels)) return -1;
 if (port_camera_busy() || !power_field.scrolling) return 1;

 unsigned duration=20;
 int screen_x,screen_y;
 port_map_camera_point(x*16+8,y*16+8,&screen_x,&screen_y);
 if (kind==FIELD_BOLT) {
  if (!age) {
   if (power_field_load_bolt()) return -1;
   port_unit_audio_effect(182);
#ifdef AWDS_RETAIL_AI_INTEGRATION
#ifdef AWDS_NATIVE
   extern u8 port_direct_data_02134d68[260];
#define strike port_direct_data_02134d68
#else
   static const _Alignas(4) u8 strike[]={
#include "data/main/data_02134d68.inc.c"
   };
#endif
   PortRetailAiSprite_Init(&power_field.sprite,strike,0,SPRITE_ANIM_HALFWORD_FILE);
   PortRetailAiSprite_SetAnimation(&power_field.sprite,0);
   if (!PortRetailAi_CaptureViewInit()) return -1;
   PortTile_Flash(4,0,20,NULL);
   PortTile_Shake(2,90,NULL);
#endif
  }
  duration=90;
  if (transition_background(&power_field.bolt,(40-screen_x+8)&255,
                            (208-screen_y+8)&255,transition_layer)) return -1;
  unsigned alpha=age<5?age*16/5:age>=75?(90-age)*16/15:16;
  /* The retail BG clears the rows above the bolt before scrolling it. */
  for (int row=0;row<screen_y && row<192;++row)
   for (unsigned column=0;column<256;++column) {
    unsigned at=row*256+column;
    if (transition_layer[at])
     pixels[at]=transition_mix(transition_layer[at],pixels[at],alpha,16);
   }
#ifdef AWDS_RETAIL_AI_INTEGRATION
  if (age>=5 && power_field.sprite.data) {
   if (power_field.sprite.cells)
    piece(pixels,power_field.bolt_tiles,power_field.bolt_size,power_field.bolt_palette,
          power_field.sprite.cells,0,screen_x,screen_y);
   if (!PortRetailAiSprite_Advance(&power_field.sprite)) power_field.sprite.data=NULL;
  }
#endif
 } else {
#ifdef AWDS_RETAIL_AI_INTEGRATION
  if (!age && !PortBlast_PowerMissileStart(x,y)) return -1;
  duration=2;
#else
  if (!age) port_unit_audio_effect(172);
#endif
 }
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if (PortRetailAi_CaptureViewDraw(pixels)<0) return -1;
 if (PortRetailAi_CaptureViewPending()) duration=age+2;
#endif
 if (++power_field.age>=duration) {
  ++power_field.next;
  power_field.age=power_field.scrolling=0;
 }
 return 1;
}

#ifdef AWDS_NATIVE
#undef highlight_cells
#undef animation
#undef strike
#endif

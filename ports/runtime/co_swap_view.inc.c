/* Native playback of the retail Change quote and CO swap cut-in. */
#include "frontend.h"
#include "map_view.h"
#include "turn_state.h"
#include "native_audio.h"
#include "game/co_swap.h"

static struct {
 int active, quote, quote_armed, end_turn, tag_handoff;
 unsigned age, quote_age, held, title_count, incoming, outgoing;
 unsigned portrait_size[2];
 u8 portraits[2][16384];
 PresentBg background;
} swap_view;

static void swap_view_reset(void)
{
 if (swap_view.quote) port_front_event_close();
 swap_view.active=swap_view.quote=0;
}

int port_power_swap_active(void)
{
 return swap_view.active;
}

int port_power_swap_start(unsigned end_turn,unsigned tag_handoff)
{
 const Player *player=&MAP_STATE->players[MAP_STATE->currentPlayer];
 if (!present_enabled) return 0;

 swap_view.incoming=player->front.id&CO_ID_MASK;
 swap_view.outgoing=player->back.id&CO_ID_MASK;
 swap_view.end_turn=end_turn;
 swap_view.tag_handoff=tag_handoff;
 swap_view.age=swap_view.quote_age=swap_view.quote_armed=0;
 swap_view.held=UINT32_MAX;
 int Rng_Next(void);
 unsigned quote=player->front.id&CO_CLONE ? 0xf000028a :
     gCoTable[swap_view.incoming].switchQuotes[Rng_Next()&1].id;
 port_front_event_context(1,player->armyColour);
 port_front_event_text(player->front.id,quote);
 swap_view.active=swap_view.quote=1;
 return 1;
}

static int swap_view_load(void)
{
 const unsigned commanders[]={swap_view.incoming,swap_view.outgoing};
 for (unsigned i=0;i<ARRAY_COUNT(commanders);++i) {
  char path[80];
  snprintf(path,sizeof(path),"/syogun/%s",power_portrait_files[commanders[i]]);
  port_file_register(swap_view.portraits[i],sizeof(swap_view.portraits[i]));
  swap_view.portrait_size[i]=File_UnpackTo(swap_view.portraits[i],path);
  if (!swap_view.portrait_size[i]) return -1;
 }
 if (transition_bg_load(&swap_view.background,power_change_resource,
      sizeof(power_change_resource),0,0x2540,0x2b74,96,32,32,4)) return -1;
 /* BreakText_LoadChangeFont uses a fixed-width 16x32 A–Z and star font. */
 u8 font[27*256];
 size_t written,used;
 if (port_lz77(power_change_font,sizeof(power_change_font),font,sizeof(font),
               &written,&used) || written!=sizeof(font)) return -1;
 const u8 *title=Text_Get(0x7d00001d);
 present_tag=0;
 present_font_palette=power_change_font+0x428;
 swap_view.title_count=0;
 while (*title && swap_view.title_count<ARRAY_COUNT(present_glyphs)) {
  unsigned letter=swap_view.title_count++;
  unsigned glyph=*title=='*'?26:(unsigned)*title-'A';
  ++title;
  present_x[letter]=letter*16;
  present_valid[letter]=glyph<27;
  if (present_valid[letter]) memcpy(present_glyphs[letter],font+glyph*256,256);
 }
 present_width=swap_view.title_count*16;
 port_audio_music_fade(-1,101,8);
 port_unit_audio_effect(81);
 return 0;
}

static void swap_view_finish(void)
{
 const int end_turn=swap_view.end_turn,tag=swap_view.tag_handoff;
 swap_view_reset();
 port_audio_music_fade(-1,127,12);
 if (tag) {
  void Player_RefreshUnits(void);
  Player_RefreshUnits();
  if (!port_power_activate(POWER_SUPER)) port_task_fault("CO handoff power could not activate");
 } else if (end_turn) {
  port_turn_end();
 }
}

static int swap_view_draw(u32 *pixels)
{
 if (swap_view.quote) {
  if (port_map_camera_draw_current(pixels)) return -1;
  return port_front_event_draw(pixels)<0?-1:1;
 }
 if (!swap_view.age && swap_view_load()) return -1;

 const unsigned slide_in=swap_view.title_count*4+24,hold=8,slide_out=26;
 const unsigned frame=++swap_view.age;
 const unsigned leaving=frame>slide_in+hold ? frame-slide_in-hold : 0;
 int offset=frame<=slide_in ? Math_Ease(4,256,0,frame,slide_in) :
            leaving ? -Math_Ease(1,0,128,leaving,slide_out) : 0;
 const Player *player=&MAP_STATE->players[MAP_STATE->currentPlayer];
 static const u8 *fill=power_change_resource+0x2c08;
 for (unsigned i=0;i<256*192;++i) pixels[i]=colour(fill,player->armyColour);
 piece(pixels,swap_view.portraits[0],swap_view.portrait_size[0],
       port_co_palettes[swap_view.incoming],power_portrait_oam,0,
       CO_SWAP_FRONT_X+offset,CO_SWAP_CO_Y-32);
 piece(pixels,swap_view.portraits[1],swap_view.portrait_size[1],
       port_co_palettes[swap_view.outgoing],power_portrait_oam,0,
       CO_SWAP_BACK_X-offset,CO_SWAP_CO_Y-32);
 for (unsigned i=0;i<swap_view.title_count;++i) {
  int age=(int)frame-(int)i*4;
  if (present_valid[i] && age>=0) {
   int height=age<24 ? Math_Ease(4,16,256,age,24) : 256;
   present_letter_scaled(pixels,i,256,height,present_x[i]+(256-present_width)/2,CO_SWAP_TITLE_Y);
  }
 }
 if (leaving) {
  if (transition_background(&swap_view.background,0,0,transition_layer)) return -1;
  transition_overlay(pixels,leaving<16?leaving:16,16-(leaving<16?leaving:16));
  static const u8 fade[]={1,2,3,4,5,7,9,11,13,16};
  if (leaving>16) transition_brightness(pixels,fade[leaving-17]);
 }
 if (leaving>=slide_out) swap_view_finish();
 return 1;
}

static void swap_view_input(unsigned held)
{
 const unsigned pressed=held&~swap_view.held;
 swap_view.held=held;
 if (swap_view.quote) {
  if (!held) swap_view.quote_armed=1;
  unsigned advance=swap_view.quote_armed?pressed:0;
  if (MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_AI &&
      ++swap_view.quote_age%120==0) advance|=PAD_BUTTON_A;
  if (port_front_event_input(advance)) {
   port_front_event_close();
   swap_view.quote=0;
   if (swap_view.tag_handoff) swap_view_finish();
  }
 } else if (swap_view.age>12 && (pressed&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START))) {
  swap_view_finish();
 }
}

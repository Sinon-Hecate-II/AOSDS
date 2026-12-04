/* Native input/presentation for retail's Force Rank columns and slots. */
#include "campaign_skills.h"
#include "game/skills.h"
#include "native_presentation.h"

static ForceRankScreen force_rank;
static int force_rank_save_failed;
static unsigned force_rank_set,force_rank_origin;
/* Original selected-slot sprite uses icon 137 and cycles OBJ palette 18,
 * entry 12, every four frames. Keep the original ROM resource external. */
static u8 force_rank_cycle_colors[32];
static int force_rank_cycle_ready;
static void force_rank_load_cycle(void)
{
 if(force_rank_cycle_ready)return;
 u8 *data=NULL;size_t size=0;
 if(!read_file("ohashi/res_skilledit",&data,&size) && size>=0x178){
  memcpy(force_rank_cycle_colors,data+0x158,sizeof(force_rank_cycle_colors));
  force_rank_cycle_ready=1;
 }
 free(data);
}
static void force_rank_slot_cursor(u32 *pixels,int x,int y)
{
 unsigned offset=0;
 for(unsigned id=102;id<137;++id)offset+=selector_icon_sizes[id][0]*selector_icon_sizes[id][1]*32;
 u8 palette[32];memcpy(palette,selector_icon_palette,sizeof(palette));
 if(force_rank_cycle_ready)memcpy(palette+24,force_rank_cycle_colors+((frame>>2)&15)*2,2);
 sprite(pixels,x,y,16,16,map_icon_bank+offset,palette);
}

static int force_rank_open_for(unsigned co,unsigned set)
{
 unsigned rank = port_campaign_skill_rank(co);
 if (!rank) return 0;

 force_rank = (ForceRankScreen){.co = co, .rank = rank, .cursorColumn = 1};
 force_rank_save_failed = 0;
 port_campaign_skill_columns(&force_rank);
 while(!force_rank.columns[force_rank.cursorColumn].count &&
       force_rank.cursorColumn<FORCE_RANK_COLUMN_NONE)++force_rank.cursorColumn;
 force_rank_set=set;
 force_rank_origin=frame;
 force_rank_load_cycle();
 port_skill_read_for(co,set,force_rank.chosenSkills);
 return 1;
}

static int force_rank_open(unsigned co)
{
 return force_rank_open_for(co,PORT_CAMPAIGN_SKILL_SET);
}

static unsigned force_rank_current(void)
{
 return force_rank.columns[force_rank.cursorColumn].skills[force_rank.cursorRow];
}

static void force_rank_toggle(void)
{
 unsigned skill = force_rank_current();
 unsigned count = port_campaign_skill_slots(force_rank.rank);
 for (unsigned slot = 0; skill && slot < count; ++slot) {
  if (force_rank.chosenSkills[slot] == skill) {
   force_rank.chosenSkills[slot] = 0;
   force_rank.selectedSlot = slot;
   port_unit_audio_effect(0x10009);
   return;
  }
 }
 force_rank.chosenSkills[force_rank.selectedSlot] = skill;
 port_unit_audio_effect(skill ? 0x52 : 0x10009);
 if (skill && force_rank.selectedSlot + 1u < count) ++force_rank.selectedSlot;
 if (!skill && force_rank.selectedSlot) --force_rank.selectedSlot;
}

static int force_rank_input(u16 pressed, u16 repeat)
{
 unsigned column = force_rank.cursorColumn;
 unsigned row = force_rank.cursorRow;
 unsigned count = force_rank.columns[column].count;

 if (pressed & PAD_BUTTON_B) {
  port_unit_audio_effect(0x10009);
  force_rank_save_failed = !port_skill_write_for(force_rank.co,force_rank_set,force_rank.chosenSkills);
  return !force_rank_save_failed;
 }
 if (repeat & PAD_KEY_UP) row = (row + count - 1) % count;
 if (repeat & PAD_KEY_DOWN) row = (row + 1) % count;
 if (repeat & (PAD_KEY_UP | PAD_KEY_DOWN))
  force_rank.row = column == FORCE_RANK_COLUMN_NONE ? 5 : row;

 if (repeat & (PAD_KEY_LEFT | PAD_KEY_RIGHT)) {
  do {
   if (repeat & PAD_KEY_LEFT) column = column > 1 ? column - 1 : FORCE_RANK_COLUMN_NONE;
   else column = column < FORCE_RANK_COLUMN_NONE ? column + 1 : 1;
  } while (!force_rank.columns[column].count);
  count = force_rank.columns[column].count;
  row = force_rank.row < count ? force_rank.row : count - 1;
 }
 if(column!=force_rank.cursorColumn || row!=force_rank.cursorRow)port_unit_audio_effect(0x10002);
 force_rank.cursorColumn = column;
 force_rank.cursorRow = row;

 unsigned slots = port_campaign_skill_slots(force_rank.rank);
 if (slots > 1 && (pressed & (PAD_BUTTON_L | PAD_BUTTON_R))) {
  unsigned step = pressed & PAD_BUTTON_L ? slots - 1 : 1;
  force_rank.selectedSlot = (force_rank.selectedSlot + step) % slots;
  port_unit_audio_effect(0x10002);
 }
 if (pressed & PAD_BUTTON_A) force_rank_toggle();
 if (pressed & PAD_BUTTON_X) {
  memset(force_rank.chosenSkills, 0, sizeof(force_rank.chosenSkills));
  force_rank.selectedSlot = 0;
  port_unit_audio_effect(0x10009);
 }
 return 0;
}

static int force_rank_pointer(int x, int y)
{
 if (x < 0 || x >= 256 || y < 0 || y >= 192) return 0;
 if (y >= 0 && y < 32 && x >= 128 && x < 160) {
  force_rank_input(PAD_BUTTON_L,0); return 0;
 }
 if (y >= 0 && y < 32 && x >= 224) {
  force_rank_input(PAD_BUTTON_R,0); return 0;
 }
 if (y >= 6 && y < 28 && x >= 160 && x < 224) {
  unsigned slot = (x - 160) / 16;
  if (slot < port_campaign_skill_slots(force_rank.rank) && slot!=force_rank.selectedSlot){force_rank.selectedSlot = slot;port_unit_audio_effect(0x10002);}
  return 0;
 }
 if (y >= 160 && x >= 224) return force_rank_input(PAD_BUTTON_B, 0);
 if (x >= 240 && y >= 136 && y < 152) {
  force_rank.cursorColumn = FORCE_RANK_COLUMN_NONE;
  force_rank.cursorRow = 0;
  force_rank.row = 5;
 } else {
  if (x >= 240 || y < 56 || y >= 152 || (x % 24) >= 16) return 0;
  unsigned column = x / 24 + 1;
  unsigned row = (y - 56) / 16;
  if (row >= force_rank.columns[column].count) return 0;
  force_rank.cursorColumn = column;
  force_rank.cursorRow = force_rank.row = row;
 }
 force_rank_toggle();
 return 0;
}

static void force_rank_icon(u32 *pixels, unsigned skill, int x, int y)
{
 const u8 *tiles = force_rank_skill_icons + (skill ? skill - SKILL_RANK_BRUISER + 1 : 0) * 128;
 for (unsigned tile = 0; tile < 4; ++tile) {
  sprite(pixels, x + (tile & 1) * 8, y + (tile / 2) * 8, 8, 8,
         tiles + tile * 32, force_rank_skill_palette);
 }
}

static void force_rank_description(u32 *pixels, const char *text, int x, int y, unsigned width)
{
 extern u8 Ov000_gGlyphWidths[];
 char line[80];
 unsigned length = 0, used = 0;
 int end=y+16;
 while (*text && y < end) {
  if ((u8)*text == 13 || *text == ' ') {
   if ((u8)*text++ == 13 && length) {
    line[length] = 0;
    port_ui_text(pixels,x,y,line,0xff162221);
    length = used = 0;
    y += 8;
   }
   continue;
  }

  unsigned chars = 0, word_width = 0;
  while ((u8)text[chars] >= 32 && text[chars] != ' ') {
   word_width += Ov000_gGlyphWidths[(u8)text[chars++]] + 1;
  }
  if (!chars) {
   ++text;
   continue;
  }
  unsigned gap = length ? (unsigned)Ov000_gGlyphWidths[' '] + 1 : 0;
  if (length && (used + gap + word_width > width || length + 1 + chars >= sizeof(line))) {
   line[length] = 0;
   port_ui_text(pixels,x,y,line,0xff162221);
   length = used = 0;
   y += 8;
   gap = 0;
  }
  if (chars >= sizeof(line) || y >= end) break;
  if (length) line[length++] = ' ';
  memcpy(line + length, text, chars);
  length += chars;
  used += gap + word_width;
  text += chars;
 }
 if (length && y < end) {
  line[length] = 0;
  port_ui_text(pixels,x,y,line,0xff162221);
 }
}

static const char *force_rank_name(unsigned skill)
{
 return skill ? (const char *)Text_Get(Ov000_gForceRankTable[skill].name.id) : "No skill";
}

static void extra_co_portrait_at_flip(u32 *,unsigned,unsigned,unsigned,int,int,int);
static void force_rank_slot_frame(u32 *p,int x,int y)
{
 for(unsigned tile=0;tile<4;++tile)sprite(p,x+(tile&1)*8,y+(tile/2)*8,8,8,map_frame_tiles+(21+tile)*32,ui_palette);
}
static void force_rank_row(u32 *p,unsigned skill,int y,int empty)
{
 force_rank_slot_frame(p,8,y);
 if(!skill && !empty)return;
 force_rank_icon(p,skill,8,y);
 clipped_name(p,24,y,70,force_rank_name(skill),0xff101010);
 if(skill)force_rank_description(p,Text_Get(Ov000_gForceRankTable[skill].description.id),96,y,y==168?120:152);
}
static int force_rank_draw(u32 *pixels, int top)
{
 /* The original editor loads the selected wallpaper, not the map selector's
  * generic lion background. Main (touch) engine contains the skill grid. */
 unsigned age=frame-force_rank_origin,step=(age/4)&127,phase=step>>4,b=phase<3?0:phase==3?step&15:phase<7?16:16-(step&15);
 FrontBg *base=&wall_layers[top?0:1];
 if(bg_draw(base,(32+age/8)&63,pixels)||bg_draw(&wall_layers[2],64-((age/8)&63),scratch))return -1;
 for(unsigned i=0;i<256*192;++i){u32 a=pixels[i]?pixels[i]:colour(base->palette,0),c=scratch[i]?scratch[i]:colour(wall_layers[2].palette,0);unsigned r=(((a>>16)&255)*(16-b)+((c>>16)&255)*b)/16,g=(((a>>8)&255)*(16-b)+((c>>8)&255)*b)/16,v=((a&255)*(16-b)+(c&255)*b)/16;pixels[i]=0xff000000|(r<<16)|(g<<8)|v;}
 unsigned skill=force_rank_current(),slots=port_campaign_skill_slots(force_rank.rank);
 if(top && dual_layout){
  mode_heading(pixels,0x7d00000b);
  unsigned co=force_rank.co,picture=gPlayRecords.coRecords[co].pictureVariant,palette=gPlayRecords.coRecords[co].paletteVariant;
  extra_co_portrait_at_flip(pixels,co,picture<2?picture:0,palette<8?palette:0,72,128,1);
  selector_window(pixels,0,112,32,10);
  for(unsigned i=0;i<4;++i){
   if(i)for(int x=8;x<248;++x)pixels[(119+i*16)*256+x]=0xffe5eeee;
   force_rank_row(pixels,force_rank.chosenSkills[i],120+i*16,0);
  }
  return 0;
 }
 /* Localized res_skilledit tilemap and palette were already extracted by the
  * presentation pipeline. Render them rather than approximating the grid. */
 if(port_text_bg(force_rank_tiles,sizeof(force_rank_tiles),force_rank_map,sizeof(force_rank_map),force_rank_palette,32,4,32,32,0,0,scratch))return -1;
 for(unsigned i=0;i<256*192;++i)if(scratch[i])pixels[i]=scratch[i];
 selector_window(pixels,24,0,26,4);
 campaign_cells(pixels,co_info_names[force_rank.co],384,co_info_name_palette,co_info_name_oam,0,32,9,256,0);
 selector_icon(pixels,81,8,ICON_RANK_LABEL);
 if(force_rank.rank==100)selector_icon(pixels,113,8,213);
 else {if(force_rank.rank>=10)selector_icon(pixels,113,8,ICON_DIGITS+force_rank.rank/10);selector_icon(pixels,121,8,ICON_DIGITS+force_rank.rank%10);}
 for(unsigned i=0;i<slots;++i){
  int x=160+16*i;
  force_rank_slot_frame(pixels,x,8);
  if(i==force_rank.selectedSlot)force_rank_slot_cursor(pixels,x,8);
  if(force_rank.chosenSkills[i])force_rank_icon(pixels,force_rank.chosenSkills[i],x,8);
 }
 if(slots>1){sprite(pixels,128,0,32,32,tp_icons+3*512,common_palette);sprite(pixels,224,0,32,32,tp_icons+4*512,common_palette);}
 for(unsigned column=1;column<FORCE_RANK_COLUMN_COUNT;++column){
  const ForceRankColumn *skills=&force_rank.columns[column];int x=(column-1)*24;
  if(column<=FORCE_RANK_COLUMN_SPECIAL){unsigned icon=column==10?118:(skills->count?ICON_DIGITS_OUTLINED:ICON_DIGITS_GREY)+column;selector_icon(pixels,x+5,40,icon);}
  for(unsigned row=0;row<skills->count;++row){
   int y=column==FORCE_RANK_COLUMN_NONE?136:56+row*16;unsigned id=skills->skills[row];
   force_rank_icon(pixels,id,x,y);
   if(id && memchr(force_rank.chosenSkills,id,slots))selector_icon(pixels,x,y+8,194);
   if(column==force_rank.cursorColumn&&row==force_rank.cursorRow){corner(pixels,x,y-2,0,0);corner(pixels,x+12,y-2,1,0);corner(pixels,x,y+10,0,1);corner(pixels,x+12,y+10,1,1);}
  }
 }
 selector_window(pixels,0,160,28,4);
 force_rank_row(pixels,skill,168,1);
 if(force_rank_save_failed)clipped_name(pixels,8,152,210,"Could not save skills",0xffa92032);
 back_button(pixels);return 0;
}

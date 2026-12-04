/* File order from Wallpaper_LoadSelected's data_021595cc table. */
static const char *const wallpaper_names[]={
 "default","cathy","ryo","max","whip","domino","billy","kikuchiyo",
 "asuka","eagle","mop","hagevolt","zipo","cat","chakka","hawke",
 "hachi","ewan","hanna","yamamoto","john","rachel","sasha","bittmann",
 "kouzou","candle","kong","snake","agb1","agb2","rankmax"
};

_Static_assert(ARRAY_COUNT(wallpaper_names)==WALLPAPER_COUNT,"wallpaper file table");

enum { DISPLAY_ROWS = 11, DISPLAY_COLUMNS = 3 };
static const u8 (*const display_positions)[4] = art_data_ov005_0236a5a0_u8_4;
static u8 display_frame_map[2048];
static int display_frame_loaded,display_preview;
static unsigned display_scroll;
static unsigned display_cursor;
static int display_save_failed;

static int wallpaper_read(unsigned id,FrontBg *background)
{
 if(id>=ARRAY_COUNT(wallpaper_names))id=0;
 char path[64];
 snprintf(path,sizeof(path),"ohashi/res_wall_%s",wallpaper_names[id]);
 u8 *data;
 size_t size,written,used;
 if(read_file(path,&data,&size))return -1;
 background->ts=61440;
 background->ps=512;
 background->width=64;
 background->bpp=8;
 int ok=!port_lz77(data,size,background->tiles,sizeof(background->tiles),&written,&used) &&
        written==background->ts;
 size_t offset=ok?(used+3)&~(size_t)3:0;
 if(ok){
  ok=offset<size &&
     !port_lz77(data+offset,size-offset,background->map,sizeof(background->map),&written,&used) &&
     written==4096;
 }
 if(ok){
  offset+=(used+3)&~(size_t)3;
  ok=offset<=size && size-offset>=background->ps;
  if(ok)memcpy(background->palette,data+offset,background->ps);
 }
 free(data);
 return ok?0:-1;
}

static int display_available(unsigned id)
{
 static const unsigned extra_flags[]={64,65,63};
 /* The shop is unavailable in the port. Provide two starter choices. */
 if(!id || id==CO_JAKE || id==CO_RACHEL)return 1;
 if(id<CO_COUNT)return gPlayRecords.coRecords[id].available;
 return GameFlag_IsSet(extra_flags[id-CO_COUNT]);
}

static const char *display_name(unsigned id)
{
 static const u32 extra_names[]={0x80000033,0x80000034,0x80000032};
 if(!id)return Text_Get(0x80000031);
 if(id<CO_COUNT)return Text_Get(gCoTable[id].name.id);
 return Text_Get(extra_names[id-CO_COUNT]);
}

static void display_open(void)
{
 display_cursor = wallpaper_selection < WALLPAPER_COUNT &&
                  display_available(wallpaper_selection) ? wallpaper_selection : 0;
 display_save_failed = 0;
 display_preview = 0;
 display_scroll = 0;
 if(!display_frame_loaded){
  if(load("rikiishi/039",display_frame_map,sizeof(display_frame_map),1)){
   port_task_fault("Display window map unavailable");
   return;
  }
  display_frame_loaded=1;
 }
 screen = PORT_FRONT_DISPLAY;
}

static void display_select(unsigned id)
{
 if (id >= WALLPAPER_COUNT || !display_available(id)) return;
 display_cursor = id;
 display_save_failed = 0;
 if (id == wallpaper_selection) return;
 static FrontBg candidate;
 if (wallpaper_read(id,&candidate) || !port_front_wallpaper_store(id)) {
  display_save_failed = 1;
  return;
 }
 wall_layers[2] = candidate;
 wallpaper_selection = id;
 wallpaper_origin = frame;
 wallpaper_phase_offset = 256;
}

static void display_move(int horizontal,int direction)
{
 int column = display_cursor / DISPLAY_ROWS;
 int row = display_cursor % DISPLAY_ROWS;
 if (horizontal) {
  for (int step = 1; step < DISPLAY_COLUMNS; ++step) {
   int next = (column + direction * step + DISPLAY_COLUMNS) % DISPLAY_COLUMNS;
   int best = DISPLAY_ROWS;
   for (int candidate = 0; candidate < DISPLAY_ROWS; ++candidate) {
    unsigned id = next * DISPLAY_ROWS + candidate;
    if (id < WALLPAPER_COUNT && display_available(id) &&
        (best == DISPLAY_ROWS || abs(candidate-row) < abs(best-row))) best = candidate;
   }
   if (best != DISPLAY_ROWS) {
    display_cursor = next * DISPLAY_ROWS + best;
    return;
   }
  }
 } else {
  for (int step = 1; step < DISPLAY_ROWS; ++step) {
   int next = (row + direction * step + DISPLAY_ROWS) % DISPLAY_ROWS;
   unsigned id = column * DISPLAY_ROWS + next;
   if (id < WALLPAPER_COUNT && display_available(id)) {
    display_cursor = id;
    return;
   }
  }
 }
}

static void display_keys(u16 pressed,u16 repeat)
{
 if(display_preview){
  if(pressed&PAD_BUTTON_B)display_preview=0;
  else if((repeat&PAD_KEY_LEFT) && display_scroll) --display_scroll;
  else if((repeat&PAD_KEY_RIGHT) && display_scroll<64) ++display_scroll;
  return;
 }
 if (pressed & PAD_BUTTON_B) { screen = PORT_FRONT_MODES; return; }
 if (pressed & PAD_BUTTON_R) { display_preview=1; return; }
 if (repeat & PAD_KEY_UP) display_move(0,-1);
 else if (repeat & PAD_KEY_DOWN) display_move(0,1);
 else if (repeat & PAD_KEY_LEFT) display_move(1,-1);
 else if (repeat & PAD_KEY_RIGHT) display_move(1,1);
 if (pressed & PAD_BUTTON_A) display_select(display_cursor);
}

static void display_click(int x,int y)
{
 if(x<0 || x>=256 || y<0 || y>=192)return;
 if(x>=224 && y>=160){
  if(display_preview)display_preview=0;
  else screen=PORT_FRONT_MODES;
  return;
 }
 if(display_preview)return;
 if(x>=224 && y>=128){display_preview=1;return;}
 for(unsigned id=0;id<WALLPAPER_COUNT;++id){
  const u8 *position=display_positions[id];
  if(x>=position[0] && x<position[0]+56 &&
     y>=position[1] && y<position[1]+16){
   display_select(id);
   return;
  }
 }
}

static int display_draw(u32 *pixels,int upper)
{
 /* Wallpaper_LoadBothOnLayer3 loads the selected picture directly. */
 if(bg_draw(&wall_layers[2],display_scroll,pixels))return -1;
 for(unsigned i=0;i<256*192;++i)
  if(!pixels[i])pixels[i]=colour(wall_layers[2].palette,0);
 if(upper){
  mode_heading(pixels,0x7d000011);
  for(unsigned y=176;y<192;++y)
   for(unsigned x=0;x<256;++x)pixels[y*256+x]=0xff000000;
  clipped_name(pixels,0,176,256,Text_Get(0x80000030),0xffffffff);
  return 0;
 }
 if(!display_preview){
  if(port_text_bg(map_frame_tiles,sizeof(map_frame_tiles),
                  display_frame_map,sizeof(display_frame_map),
                  ui_palette,sizeof(ui_palette),4,32,32,0,0,scratch))return -1;
  for(unsigned i=0;i<256*192;++i)if(scratch[i])pixels[i]=scratch[i];
  for(unsigned id=0;id<WALLPAPER_COUNT;++id){
   if(!display_available(id))continue;
   const u8 *position=display_positions[id];
   selector_map_name(pixels,position[0],position[1],56,display_name(id),0);
  }
  const u8 *selected=display_positions[display_cursor];
  corner(pixels,selected[0]-4,selected[1]-4,0,0);
  corner(pixels,selected[0]+52,selected[1]-4,1,0);
  corner(pixels,selected[0]-4,selected[1]+12,0,1);
  corner(pixels,selected[0]+52,selected[1]+12,1,1);
  const u8 *current=display_positions[wallpaper_selection];
  selector_icon(pixels,current[0]+48,current[1],0xd6);
  /* Ov005_AddStateScreenButtons uses the INFO cell at OBJ tile 0x2e0. */
  sprite(pixels,224,128,32,32,tp_icons,common_palette);
 }
 if(display_save_failed)
  clipped_name(pixels,8,176,208,"Could not set wallpaper.",0xff763226);
 back_button(pixels);
 return 0;
}

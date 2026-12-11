/* Single-screen Versus map selection. Original Nintendo DS assets are decoded
 * by frontend_map_skin.inc.c; only their arrangement and viewport are native.
 * Retail reference: MapSelect_Draw, MapSelect_DrawMapNames,
 * MapSelect_DrawListThumbnail, MapPreview_Draw and MapPreview_DrawBlock.
 * No new textures, saved state, or map catalogue are required. */
static unsigned single_map_visible_start(void)
{
 unsigned count=versus_count();
 unsigned selected=versus_choice-versus_start();
 unsigned limit=count>SINGLE_MAP_ROWS?count-SINGLE_MAP_ROWS:0;
 if(single_map_first>limit)single_map_first=limit;
 if(selected<single_map_first)single_map_first=selected;
 if(selected>=single_map_first+SINGLE_MAP_ROWS)
  single_map_first=selected-SINGLE_MAP_ROWS+1;
 if(single_map_first>limit)single_map_first=limit;
 return single_map_first;
}

static int single_map_track_hit(int x,int y)
{
 return x>=SINGLE_MAP_TRACK_X && x<SINGLE_MAP_TRACK_X+SINGLE_MAP_TRACK_WIDTH &&
        y>=SINGLE_MAP_LIST_Y && y<SINGLE_MAP_LIST_Y+SINGLE_MAP_ROWS*SINGLE_MAP_ROW_HEIGHT;
}

/* Use the same thumb dimensions for drawing and dragging. A press inside
 * the thumb retains the pointer offset; a track press centres the thumb. */
static int single_map_drag_anchor;
static unsigned single_map_thumb_height(unsigned count)
{
 const unsigned height=SINGLE_MAP_ROWS*SINGLE_MAP_ROW_HEIGHT;
 unsigned thumb=count>SINGLE_MAP_ROWS?height*SINGLE_MAP_ROWS/count:height;
 return thumb<5?5:thumb;
}

static void single_map_scroll_to(int y)
{
 unsigned count=versus_count(),first=single_map_visible_start();
 unsigned limit=count>SINGLE_MAP_ROWS?count-SINGLE_MAP_ROWS:0;
 unsigned row=versus_choice-versus_start()-first;
 int travel=SINGLE_MAP_ROWS*SINGLE_MAP_ROW_HEIGHT-(int)single_map_thumb_height(count);
 int offset=y-SINGLE_MAP_LIST_Y-single_map_drag_anchor;
 if(!limit || travel<=0)return;
 if(offset<0)offset=0;
 if(offset>travel)offset=travel;
 single_map_first=((unsigned)offset*limit+(unsigned)travel/2)/(unsigned)travel;
 versus_choice=versus_start()+single_map_first+row;
}

static void single_map_scroll_begin(int y)
{
 unsigned count=versus_count(),first=single_map_visible_start();
 unsigned thumb=single_map_thumb_height(count);
 unsigned travel=SINGLE_MAP_ROWS*SINGLE_MAP_ROW_HEIGHT-thumb;
 unsigned top=count>SINGLE_MAP_ROWS?travel*first/(count-SINGLE_MAP_ROWS):0;
 int offset=y-SINGLE_MAP_LIST_Y-(int)top;
 if(offset>=0 && offset<(int)thumb){
  single_map_drag_anchor=offset;
  return; /* Do not move the selection on a press within the thumb. */
 }
 single_map_drag_anchor=(int)thumb/2;
 single_map_scroll_to(y);
}

/* Nearest-neighbour scaling is used only to fit existing retail artwork.
 * Both source and destination use logical DS pixels (256 x 192). */
static void single_map_blit(u32 *pixels,const u32 *source,
                            int sx,int sy,unsigned sw,unsigned sh,
                            int dx,int dy,unsigned dw,unsigned dh)
{
 for(unsigned y=0;y<dh;++y)for(unsigned x=0;x<dw;++x){
  u32 ink=source[(sy+y*sh/dh)*256+sx+x*sw/dw];
  int px=dx+(int)x,py=dy+(int)y;
  if(ink && px>=0 && px<256 && py>=0 && py<192)pixels[py*256+px]=ink;
 }
}

/* Rotate the retail down-arrow OBJ to the left or right. No replacement
 * arrow art is generated. The same 16x16 cell is used by setup_arrow. */
static void single_map_category_arrow(u32 *pixels,int x,int y,int right)
{
 const u8 *tiles=tp_icons2+52*32;
 for(unsigned row=0;row<16;++row)for(unsigned col=0;col<16;++col){
  unsigned sx=right?15-row:row,sy=right?col:15-col;
  unsigned at=((sy/8)*2+sx/8)*32+(sy%8)*4+(sx%8)/2;
  unsigned ink=(tiles[at]>>((sx&1)*4))&15;
  if(ink)pixels[(y+(int)row)*256+x+(int)col]=colour(common_palette,ink);
 }
}

/* ModeHeading uses the original mode-letter OBJ bank plus two decorative
 * end sprites. Draw only the letters for the compact single-screen header. */
static void single_map_title(u32 *pixels)
{
 const char *text=(const char *)Text_Get(0x7d000005);
 int x=6;
 for(unsigned i=0;text[i] && i<40;++i){
  unsigned ch=(unsigned char)text[i];
  unsigned glyph=ch>='A'&&ch<='Z'?ch-'A':ch>='a'&&ch<='z'?ch-'a':28;
  if(glyph<28)sprite(pixels,x,8,16,32,mode_letters+glyph*256,mode_palettes);
  x+=(glyph<28?mode_widths[glyph]:16)-2;
 }
}

static void single_map_category(u32 *pixels)
{
 selector_window(pixels,0,SINGLE_MAP_CATEGORY_Y,13,4);
 memset(scratch,0,sizeof(scratch));
 playlist_strip(scratch,128,versus_playlist);
 single_map_blit(pixels,scratch,64,8,128,16,16,52,72,9);
 single_map_category_arrow(pixels,0,48,0);
 single_map_category_arrow(pixels,88,48,1);
}

/* The track sits inside the original frame, between the row ends and the
 * right border. Sample the retail row shadow and frame red for the groove
 * and thumb; the full-width blue bottom frame remains untouched. */
static void single_map_track(u32 *pixels,unsigned first,unsigned count)
{
 const unsigned height=SINGLE_MAP_ROWS*SINGLE_MAP_ROW_HEIGHT;
 const unsigned thumb=single_map_thumb_height(count);
 const unsigned top=count>SINGLE_MAP_ROWS?(height-thumb)*first/(count-SINGLE_MAP_ROWS):0;
 const u32 white=scratch[48*256+12];
 const u32 shadow=scratch[48*256+70];
 const u32 red=pixels[(SINGLE_MAP_FRAME_Y+4)*256+12];
 for(unsigned y=0;y<height;++y)for(unsigned x=0;x<SINGLE_MAP_TRACK_WIDTH;++x){
  u32 ink=(x==0 || x==SINGLE_MAP_TRACK_WIDTH-1)?white:shadow;
  if(y>=top && y<top+thumb && x>0 && x<SINGLE_MAP_TRACK_WIDTH-1)
   ink=red;
  pixels[(SINGLE_MAP_LIST_Y+y)*256+SINGLE_MAP_TRACK_X+x]=ink;
 }
}

static int single_map_list_begin(u32 *pixels)
{
 selector_window(pixels,0,SINGLE_MAP_FRAME_Y,13,SINGLE_MAP_FRAME_ROWS);
 return port_text_bg(map_frame_tiles,sizeof(map_frame_tiles),map_list_map,
                     sizeof(map_list_map),ui_palette,32,4,32,32,0,0,scratch);
}
/* Shared row skin; the caller owns the catalogue, selection and locks. */
static void single_map_draw_row(u32 *pixels,unsigned row,const VersusMap *map,
                                int selected,int unlocked)
{
 int y=SINGLE_MAP_LIST_Y+(int)row*SINGLE_MAP_ROW_HEIGHT;
 single_map_blit(pixels,scratch,4,40,68,16,SINGLE_MAP_LIST_X,y,
                 SINGLE_MAP_ROW_WIDTH,SINGLE_MAP_ROW_HEIGHT);
 if(!map)return;
 unsigned flag_byte=0x34+map->id/8;
 int marked=flag_byte<sizeof(gGameFlagsMid.value) &&
            (gGameFlagsMid.value[flag_byte]&(1u<<(map->id%8)));
 selector_map_name(pixels,SINGLE_MAP_LIST_X+6,y+2,SINGLE_MAP_ROW_WIDTH-14,
                   unlocked?port_versus_map_name(map):"? ? ? ? ? ?",
                   !selected && !marked);
 if(selected){
  int x=SINGLE_MAP_LIST_X-2,right=SINGLE_MAP_LIST_X+SINGLE_MAP_ROW_WIDTH-8;
  corner(pixels,x,y,0,0);corner(pixels,right,y,1,0);
  corner(pixels,x,y+SINGLE_MAP_ROW_HEIGHT-8,0,1);
  corner(pixels,right,y+SINGLE_MAP_ROW_HEIGHT-8,1,1);
 }
}
static int single_map_list(u32 *pixels)
{
 unsigned count=versus_count(),start=versus_start(),first=single_map_visible_start();
 if(single_map_list_begin(pixels))return -1;
 for(unsigned row=0;row<SINGLE_MAP_ROWS;++row){
  unsigned index=first+row;
  single_map_draw_row(pixels,row,index<count?&versus_maps[start+index]:NULL,
                      start+index==versus_choice,1);
 }
 single_map_track(pixels,first,count);
 return 0;
}

/* Fit the complete map in the right-hand preview area. Small maps use the
 * original four pixels per tile; larger maps are reduced without distortion.
 * The DS upper-screen renderer retains its original centred 48x40 crop. */
static void single_map_preview_area(u32 *pixels,const VersusMap *map,
                                    int area_x,int area_y,unsigned area_w,unsigned area_h)
{
 unsigned source_w=map->width*4,source_h=map->height*4;
 unsigned width=source_w,height=source_h;
 if(!width || !height)return;
 if(width>area_w){height=height*area_w/width;width=area_w;}
 if(height>area_h){width=width*area_h/height;height=area_h;}
 if(!width)width=1;
 if(!height)height=1;
 int ox=area_x+(area_w-(int)width)/2,oy=area_y+(area_h-(int)height)/2;
 for(unsigned y=0;y<height;++y)for(unsigned x=0;x<width;++x){
  unsigned sx=x*source_w/width,sy=y*source_h/height;
  u32 ink=selector_tile_pixel(map,sx/4,sy/4,sx%4,sy%4);
  if(ink)pixels[(oy+(int)y)*256+ox+(int)x]=ink;
 }
}

static void single_map_preview(u32 *pixels,const VersusMap *map)
{
 single_map_preview_area(pixels,map,108,66,144,106);
}

static int single_map_draw(u32 *pixels)
{
 const VersusMap *map=&versus_maps[versus_choice];
 if(map_background(pixels,0))return -1;
 single_map_title(pixels);
 single_map_category(pixels);
 if(single_map_list(pixels))return -1;
 selector_window(pixels,184,0,9,8);
 /* Retail property sprites have transparent space above the artwork.
  * Offset the two rows so the visible pixels fit between the frame bars. */
 selector_properties_spaced(pixels,map,1,190,-2,25);
 single_map_preview(pixels,map);
 if(versus_ds){
  /* Preserve first/second map indicator from the two-map selector. */
  unsigned tile=ds_first_map?0x110:0x100;
  sprite(pixels,116,44,32,16,map_bar_tiles+tile*32,map_bar_palette);
  sprite(pixels,148,44,32,16,map_bar_tiles+(tile+8)*32,map_bar_palette);
 }
 back_button(pixels);
 return 0;
}

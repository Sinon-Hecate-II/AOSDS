#include "native_battle_art.h"
/* Original map-selector artwork with a bounded, read-only host adapter. */
static FrontBg map_wall;
static unsigned map_origin;
static u8 map_frame_tiles[1728],map_list_map[2048],map_bar_tiles[9216],map_bar_palette[32],map_tp3[3584],map_icon_bank[21504];
static const u16 *const mini_offsets = art_data_021587e0_u16;
static const u16 *const mini_terrain = art_data_02166e3c_u16;
static const u16 *const mini_pictures = art_data_02149080_u16;
static const u16 *const mini_palette = art_data_02149280_u16;
static const u8 *const property_pictures = art_data_0214a79c_u8;
static const u8 *const property_palettes = art_data_0214d19c_u8;
static const u8 *const property_info = art_data_02166758_u8;
static const u8 (*const selector_icon_sizes)[2] = art_gIconSize_u8_2;
static const u32 *const selector_icon_palette = art_data_02139288_u32;
static int map_skin_load(void){
 u8 *data=NULL;size_t size,written,used;
 if(load("bmap/09f",map_frame_tiles,sizeof(map_frame_tiles),1) ||
    load("ohashi/res_tpicon3_lang_E",map_tp3,sizeof(map_tp3),1) ||
    load("ohashi/res_mapselect_lang_E",map_bar_tiles,sizeof(map_bar_tiles),1) ||
    load("icon/res_icon4_cg_E",map_icon_bank,sizeof(map_icon_bank),0))return -1;
 if(read_file("ohashi/res_mapselect",&data,&size))return -1;
 if(size<0x100 || port_lz77(data+0x20,size-0x20,map_list_map,sizeof(map_list_map),&written,&used) || written!=1536){free(data);return -1;}
 memcpy(map_bar_palette,data,32);free(data);data=NULL;
 if(read_file("ohashi/res_wall_single",&data,&size))return -1;
 if(size<0x370c || port_lz77(data,size,map_wall.tiles,sizeof(map_wall.tiles),&written,&used) || written!=24576 ||
    port_lz77(data+0x2eac,size-0x2eac,map_wall.map,sizeof(map_wall.map),&written,&used) || written!=4096){free(data);return -1;}
 map_wall.ts=24576;map_wall.ps=32;map_wall.width=32;map_wall.height=64;map_wall.bpp=4;
 memcpy(map_wall.palette,data+0x36ec,32);free(data);return 0;
}
static int map_background(u32 *pixels,int upper){
 unsigned i,age=frame>=map_origin?frame-map_origin:0,scroll=((age/2)+(upper?0:192))%320;
 if(port_text_bg(map_wall.tiles,map_wall.ts,map_wall.map,sizeof(map_wall.map),map_wall.palette,32,4,32,64,0,scroll,pixels))return -1;
 for(i=0;i<256*192;++i)if(!pixels[i])pixels[i]=colour(map_wall.palette,0);
 return 0;
}
static void selector_icon(u32 *pixels,int x,int y,unsigned id){
 unsigned i,offset=0,w,h;if(id<102 || id>=276)return;
 for(i=102;i<id;++i)offset+=selector_icon_sizes[i][0]*selector_icon_sizes[i][1]*32;
 w=selector_icon_sizes[id][0]*8;h=selector_icon_sizes[id][1]*8;
 if(offset+w*h/2<=sizeof(map_icon_bank))sprite(pixels,x,y,w,h,map_icon_bank+offset,(const u8 *)selector_icon_palette);
}
static void selector_number(u32 *pixels,int x,int y,unsigned value,unsigned first){
 char text[12];unsigned i;snprintf(text,sizeof(text),"%u",value);
 for(i=0;text[i];++i)selector_icon(pixels,x+(int)i*8,y,first+(unsigned)(text[i]-'0'));
}
/* Window_DrawFrame's original 1..9 characters and middle-row tiles. */
static void selector_window(u32 *pixels,int x,int y,unsigned w,unsigned h){
 unsigned dx,dy;for(dy=0;dy<h;++dy)for(dx=0;dx<w;++dx){
  unsigned tile=dy==0?(dx==0?1:dx==w-1?3:2):dy==h-1?(dx==0?7:dx==w-1?9:8):(dx==0?4:dx==w-1?6:5);
  sprite(pixels,x+(int)dx*8,y+(int)dy*8,8,8,map_frame_tiles+tile*32,ui_palette);
 }
}
static void clipped_name(u32 *pixels,int x,int y,unsigned width,const char *text,u32 ink){
 unsigned dx,dy;memset(wrap_pixels,0,sizeof(wrap_pixels));port_ui_text(wrap_pixels,0,0,text,ink);
 for(dy=0;dy<16;++dy)for(dx=0;dx<width;++dx){int px=x+(int)dx,py=y+(int)dy;
  if(px>=0 && px<256 && py>=0 && py<192 && wrap_pixels[dy*256+dx])pixels[py*256+px]=wrap_pixels[dy*256+dx];
 }
}
/* Preserve Font_DrawGlyph's original colour indices: palette 0 black,
 * colour +1 moves the foreground to palette entry 11 (grey); entry 1
 * remains white instead of being incorrectly forced to black. */
static void selector_map_name(u32 *pixels,int x,int y,unsigned width,const char *text,int grey){
 int Font_DrawGlyph(int,u16 *,int,int);unsigned used=0;
 for(const unsigned char *p=(const unsigned char *)text;*p && used<width;++p){u16 glyph[64]={0};int w=Font_DrawGlyph(*p,glyph,0,grey);
  for(int gy=0;gy<16;++gy)for(int gx=0;gx<w && used+(unsigned)gx<width;++gx){unsigned index=((u8 *)glyph)[(gx/8)*64+gy*4+(gx%8)/2]>>((gx&1)*4)&15;int px=x+(int)used+gx,py=y+gy;
   if(index && px>=0 && px<256 && py>=0 && py<192)pixels[py*256+px]=colour(ui_palette,index);
  }used+=(unsigned)w+1;
 }
}
static void playlist_strip(u32 *pixels,int centre,unsigned list){
 static const unsigned art[]={0,2,1,3,4,5,7};unsigned part;
 for(part=0;part<4;++part)sprite(pixels,centre-64+(int)part*32,8,32,16,map_bar_tiles+art[list]*1024+part*256,map_bar_palette);
}
static int map_selector_bottom(u32 *pixels){
 unsigned i,x,y,offset=(versus_choice-versus_start())/27*27,start=versus_start()+offset,count=versus_count(),selected=versus_choice-start;
 if(map_background(pixels,0) || port_text_bg(map_frame_tiles,sizeof(map_frame_tiles),map_list_map,sizeof(map_list_map),ui_palette,32,4,32,32,0,0,scratch))return -1;
 for(i=0;i<256*192;++i)if(scratch[i])pixels[i]=scratch[i];
 if(versus_ds){unsigned tile=ds_first_map?0x110:0x100;
  sprite(pixels,96,8,32,16,map_bar_tiles+tile*32,map_bar_palette);
  sprite(pixels,128,8,32,16,map_bar_tiles+(tile+8)*32,map_bar_palette);
 }else{playlist_strip(pixels,0,versus_neighbor(versus_playlist,0));playlist_strip(pixels,128,versus_playlist);playlist_strip(pixels,256,versus_neighbor(versus_playlist,1));}
 sprite(pixels,32,0,32,32,tp_icons+3*512,common_palette);sprite(pixels,192,0,32,32,tp_icons+4*512,common_palette);
 for(i=0;i<27 && offset+i<count;++i){x=8+(i/9)*72;y=40+(i%9)*16;selector_map_name(pixels,(int)x,(int)y,68,port_versus_map_name(&versus_maps[start+i]),1);}
 x=4+(selected/9)*72;y=36+(selected%9)*16;
 corner(pixels,(int)x,(int)y,0,0);corner(pixels,(int)x+64,(int)y,1,0);corner(pixels,(int)x,(int)y+16,0,1);corner(pixels,(int)x+64,(int)y+16,1,1);
 sprite(pixels,224,96,32,32,map_tp3+512,common_palette);sprite(pixels,224,128,32,32,map_tp3+1024,common_palette);back_button(pixels);
 selector_number(pixels,192,32,offset/27+1,150);selector_icon(pixels,200,32,162);selector_number(pixels,208,32,(count+26)/27,150);
 return 0;
}
/* MapPreview_DrawBlock: original four-by-four tile pictures and palette.
 * x/y are pixels relative to the selected terrain cell. Zero is transparent. */
static u32 selector_tile_pixel(const VersusMap *map,unsigned tx,unsigned ty,
                               unsigned x,unsigned y)
{
 unsigned tile=map->tiles[ty*map->width+tx];
 unsigned terrain=tile&31,owner=tile>>5,base=mini_terrain[terrain];
 if(MAP_IS_CUSTOM(map->id) && owner){
  const DesignMapRecord *record=port_custom_map_record(map->id);
  if(record && owner<=record->playerCount)owner=record->armyColours[owner];
 }
 if(terrain==TERRAIN_MINICANNON || terrain==TERRAIN_BLACK_CANNON ||
    terrain==TERRAIN_VOLCANO)owner=0;
 if(terrain==TERRAIN_OBJECT_PART && ty>0){
  unsigned above=map->tiles[(ty-1)*map->width+tx]&31;
  if(above==TERRAIN_BLACK_CANNON || above==TERRAIN_BLACK_OBELISK)base=31;
 }
 if(base+owner>=sizeof(art_data_021587e0_u16)/sizeof(mini_offsets[0]))return 0;
 unsigned at=mini_offsets[base+owner]+y*2;
 if(at>=sizeof(art_data_02149080_u16)/sizeof(mini_pictures[0]))return 0;
 unsigned ink=(mini_pictures[at]>>(x*4))&15;
 return ink?colour((const u8 *)mini_palette,ink):0;
}

/* MapPreview_Draw counts all cells, not just the visible preview crop.
 * MapSelect_Draw orders its six icons base, airport, port, city, tower, silo. */
static void selector_properties_grid(u32 *pixels,const VersusMap *map,int unlocked,
                                     int x,int y,int column_spacing,int row_spacing,unsigned columns)
{
 static const unsigned properties[]={TERRAIN_BASE,TERRAIN_AIRPORT,TERRAIN_PORT,
  TERRAIN_CITY,TERRAIN_COM_TOWER,TERRAIN_SILO};
 unsigned counts[6]={0};
 u8 dim_palette[32];
 const u8 *pal=property_palettes+property_info[6*2+1]*32;
 if(unlocked)for(unsigned ty=0;ty<map->height;++ty)
  for(unsigned tx=0;tx<map->width;++tx)
   for(unsigned i=0;i<6;++i)counts[i]+=(map->tiles[ty*map->width+tx]&31)==properties[i];
 for(unsigned i=0;i<16;++i){
  unsigned c=pal[i*2]|pal[i*2+1]<<8;c=(c&0x7bde)>>1;
  dim_palette[i*2]=(u8)c;dim_palette[i*2+1]=(u8)(c>>8);
 }
 for(unsigned i=0;i<6;++i){
  int px=x+(int)(i%columns)*column_spacing,py=y+(int)(i/columns)*row_spacing;
  sprite(pixels,px,py,16,32,property_pictures+properties[i]*256,counts[i]?pal:dim_palette);
  if(counts[i])selector_number(pixels,px+(counts[i]<10?8:0),py+24,counts[i],266);
 }
}

static void selector_properties_spaced(u32 *pixels,const VersusMap *map,int unlocked,
                                       int x,int y,int row_spacing)
{
 selector_properties_grid(pixels,map,unlocked,x,y,21,row_spacing,3);
}

/* Keep the original dual-screen arrangement at its retail row spacing. */
static void selector_properties(u32 *pixels,const VersusMap *map,int unlocked,int x,int y)
{
 selector_properties_spaced(pixels,map,unlocked,x,y,28);
}

static int map_selector_preview(u32 *pixels,const VersusMap *m,int unlocked){
 unsigned x,y;
 int origin_x=(int)m->width>=48?((int)m->width-48)/2:-((48-(int)m->width+1)/2);
 int origin_y=(int)m->height>=40?((int)m->height-40)/2:-((40-(int)m->height+1)/2);
 if(map_background(pixels,1))return -1;
 if(unlocked)for(y=0;y<160;++y)for(x=0;x<192;++x){
  int tx=origin_x+(int)x/4,ty=origin_y+(int)y/4;
  if(tx<0 || ty<0 || tx>=(int)m->width || ty>=(int)m->height)continue;
  u32 ink=selector_tile_pixel(m,(unsigned)tx,(unsigned)ty,x%4,y%4);
  if(ink)pixels[(y+16)*256+x+32]=ink;
 }
 selector_window(pixels,88,160,10,4);selector_map_name(pixels,96,168,64,unlocked?port_versus_map_name(m):"???????",0);
 selector_window(pixels,-8,128,10,9);
 selector_properties(pixels,m,unlocked,4,128);
 mode_heading(pixels,0x7d000005);return 0;
}

static int map_selector_top(u32 *pixels){return map_selector_preview(pixels,&versus_maps[versus_choice],1);}

int port_front_battle_background(u32 *pixels,unsigned tick){
 unsigned i;
 if(!map_wall.ts && map_skin_load())return -1;
 if(port_text_bg(map_wall.tiles,map_wall.ts,map_wall.map,sizeof(map_wall.map),map_wall.palette,32,4,32,64,0,(tick/2)%320,pixels))return -1;
 for(i=0;i<256*192;++i)if(!pixels[i])pixels[i]=colour(map_wall.palette,0);
 return 0;
}

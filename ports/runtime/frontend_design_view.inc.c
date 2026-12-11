#include "native_battle_art.h"
/* Design Room presentation. The upper screen summarizes the entire map.
 * The lower screen follows the editor cursor through a tile-sized viewport. */
static const u32 design_ink=0xff173740;
static const u32 design_paper=0xffe9f1db;
static unsigned design_width(void)
{
 if (design_retail_map) return design_retail_map->width;
 return design_retail ? 0 : DESIGN_WIDTH;
}

static unsigned design_height(void)
{
 if (design_retail_map) return design_retail_map->height;
 return design_retail ? 0 : DESIGN_HEIGHT;
}

static unsigned design_terrain_at(unsigned x,unsigned y)
{
 if(design_retail_map)return design_retail_terrain(design_retail_map->tileCodes[design_retail_cell(x,y)]);
 return design_terrain[design_tiles[y][x]];
}

static unsigned design_unit_at(unsigned x,unsigned y)
{
 if(design_retail_map)return design_retail_map->units[y*design_width()+x];
 return design_roster[y][x];
}

extern u16 gArmyPalettes[][16];
u8 *NativeCorner_Terrain_GetIconTiles(int terrain);
u8 *NativeCorner_UnitType_GetPictureTiles(int type);
const void *NativeCorner_Terrain_GetPalette(int terrain, int army);
extern u8 data_021406f8[0x3300];
extern u16 data_ov000_022f5d88[][27];

static unsigned design_army_colour(unsigned owner)
{
 if(design_retail_map && owner && owner<=design_retail_map->playerCount)
  return design_retail_map->armyColours[owner];
 return owner;
}

static void design_icon(u32 *pixels,int x,int y,unsigned unit,unsigned owner)
{
 unsigned army=design_army_colour(owner);
 if(!army || army>5 || unit>=27)return;
 unsigned offset=data_ov000_022f5d88[army-1][unit]*128;
 if(offset+128<=sizeof(data_021406f8))
  sprite(pixels,x,y,16,16,data_021406f8+offset,(const u8 *)gArmyPalettes[army-1]);
}

static unsigned design_word(const u8 *bytes)
{
 return bytes[0]|(unsigned)bytes[1]<<8;
}

/* These mapedit animations each have one repeating frame at time zero. */
static void design_cell(u32 *pixels,const u8 *file,size_t size,unsigned anim,
                        const u8 *tiles,size_t tile_size,const u8 *palette,int x,int y)
{
 unsigned cells=design_word(file),table=design_word(file+2);
 if(table+anim*2+2>size)return;
 unsigned entry=table+design_word(file+table+anim*2);
 if(entry+4>size || !design_word(file+entry))return;
 unsigned index=cells+design_word(file+entry+2)*2;
 if(index+2>size)return;
 unsigned offset=cells+design_word(file+index);
 if(offset+2>size)return;
 unsigned count=design_word(file+offset);
 if(offset+2+count*6>size)return;
 static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}};
 static const u8 heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 while(count--){
  const u8 *part=file+offset+2+count*6;
  unsigned a=design_word(part),b=design_word(part+2),tile=design_word(part+4)&1023;
  unsigned shape=a>>14,scale=b>>14;
  if(shape>=3)continue;
  unsigned w=widths[shape][scale],h=heights[shape][scale];
  int px=(int)(b&255)-(int)(b&256),py=(int)(a&127)-(int)(a&128);
  if(tile*32+w*h/2<=tile_size)
   sprite(pixels,x+px,y+py,w,h,tiles+tile*32,palette);
 }
}

static u8 design_labels[736],design_label_cells[96],design_cards[2944],
          design_card_cells[80],design_obj_palette[64],design_toolbar[8192],design_army_buttons[640];
static int design_objs_ready;
static int design_load_objects(void)
{
 if(design_objs_ready)return 0;
 if(load("mapedit/001",design_obj_palette,64,0) ||
    load("mapedit/002",design_army_buttons,sizeof design_army_buttons,1) ||
    load("mapedit/004",design_labels,736,1) ||
    load("mapedit/005",design_label_cells,96,0) ||
    load("mapedit/009",design_cards,2944,1) ||
    load("mapedit/00a",design_card_cells,80,0) ||
    load("mapedit/000",design_toolbar,8192,1))return -1;
 design_objs_ready=1;
 return 0;
}

static void design_label(u32 *pixels,unsigned anim,int x,int y)
{
 design_cell(pixels,design_label_cells,sizeof(design_label_cells),anim,
             design_labels,sizeof(design_labels),design_obj_palette,x,y);
}

/* Ov006_LoadMapeditGraphics loads these three files for BG3.
 * Keep the map's palette-bank bits and supply both original banks. */
static FrontBg design_wall;
static int design_wall_ready;
static int design_background(u32 *pixels)
{
 if(!design_wall_ready){
  if(load("mapedit/006",design_wall.tiles,27008,1) ||
     load("mapedit/007",design_wall.map,4096,1) ||
     load("mapedit/008",design_wall.palette,64,0))return -1;
  design_wall_ready=1;
 }
 if(port_text_bg(design_wall.tiles,27008,design_wall.map,2048,
                 design_wall.palette,64,4,32,32,0,((frame-design_open_frame)/2)&255,pixels))return -1;
 for(unsigned i=0;i<256*192;++i)
  if(!pixels[i])pixels[i]=colour(design_wall.palette,0);
 return 0;
}

/* Window_DrawFrameStriped uses alternating middle and bottom tiles. */
static void design_striped_window(u32 *pixels,int x,int y,unsigned width,unsigned height)
{
 const u16 *const left = art_data_02158748_u16;
 const u16 *const middle = art_data_0215874c_u16;
 const u16 *const right_inner = art_data_02158758_u16;
 const u16 *const right = art_data_02158754_u16;
 const u16 *const bottom = art_gWindowFrameBottomTiles_u16;
 for(unsigned row=0;row<height;++row)for(unsigned col=0;col<width;++col){
  unsigned tile,kind=row&1;
  if(!row)tile=!col?1:col==width-1?3:2;
  else if(row==height-1)tile=!col?7:col==width-1?9:bottom[(col-1)&1];
  else tile=!col?left[kind]:col==width-1?right[kind]:
            col==width-2?right_inner[kind]:middle[kind];
  if(tile*32+32<=sizeof(map_frame_tiles))
   sprite(pixels,x+(int)col*8,y+(int)row*8,8,8,map_frame_tiles+tile*32,ui_palette);
 }
}

static const u8 *const design_small_digits = art_data_02139fd0_u8;

static const u8 *const design_digit_palette = art_data_02138c68_u8;

static const u8 *const design_army_hq_tiles = art_data_0214c79c_u8;

/* Oam_PutSmallNumber anchors the ones digit at x and works leftward. */
static void design_small_number(u32 *pixels, int x, int y, unsigned value)
{
 do {
  unsigned digit = value % 10;
  sprite(pixels, x, y, 8, 8, design_small_digits + (16 + digit) * 32,
         design_digit_palette);
  value /= 10;
  x -= 7;
 } while (value);
}

static u32 design_count_background[256 * 192];

/* Ov006_ResetScreen1Effects gives translucent count sprites no foreground
 * weight and weights their background by 14/16. A zero count therefore
 * darkens the underlying panel only where the icon has coverage. */
static void design_count_sprite(u32 *pixels, int x, int y, unsigned height,
                                const u8 *tiles, const u8 *palette, unsigned count)
{
 if (count) {
  sprite(pixels, x, y, 16, height, tiles, palette);
  return;
 }
 for (unsigned dy = 0; dy < height; ++dy) {
  for (unsigned dx = 0; dx < 16; ++dx) {
   size_t tile = (dy / 8) * 2 + dx / 8;
   unsigned texel = tiles[tile * 32 + (dy % 8) * 4 + (dx % 8) / 2];
   if (!((texel >> (4 * (dx & 1))) & 15)) continue;
   unsigned destination = (y + dy) * 256 + x + dx;
   u32 *pixel = &pixels[destination];
   u32 background = design_count_background[destination];
   u32 shaded = 0xff000000;
   for (unsigned shift = 0; shift < 24; shift += 8) {
    unsigned channel = ((background >> shift) & 255) >> 3;
    /* Blending keeps the extra RGB666 bit before display expansion. */
    unsigned level = (channel * 2) * 14 / 16;
    shaded |= ((level << 2) | (level >> 4)) << shift;
   }
   *pixel = shaded;
  }
 }
}

static const u8 *design_unit_icon_tiles(unsigned type, unsigned army)
{
 if (!army || army > 5 || type >= 27) return NULL;
 unsigned offset = data_ov000_022f5d88[army - 1][type] * 128;
 return offset + 128 <= sizeof(data_021406f8) ? data_021406f8 + offset : NULL;
}

static const u16 *const design_preview_dots = art_data_02139d90_u16;

static const u16 *const design_preview_dot_mask = art_gMapPreviewUnitMask_u16;

/* MapPreview_DrawLowerHalf chooses the terrain picture by army colour.
 * MapPreview_DrawUnits replaces its centre pixels with a unit dot. */
static unsigned design_preview_army(const DesignMapRecord *record,unsigned owner)
{
 if(record && owner && owner<=record->playerCount)return record->armyColours[owner];
 return owner;
}
static void design_draw_preview_tile(u32 *pixels,unsigned x,unsigned y,
                                     unsigned tile,unsigned unit,const DesignMapRecord *record,
                                     unsigned origin_x,unsigned origin_y)
{
 unsigned terrain = MAP_TILE_TERRAIN(tile);
 unsigned army = design_preview_army(record,MAP_TILE_OWNER(tile));
 if (terrain == TERRAIN_MINICANNON ||
     terrain == TERRAIN_GRAND_BOLT_WEAK_POINT ||
     terrain == TERRAIN_VOLCANO)
  army = 0;

 unsigned picture = mini_terrain[terrain];
 if (terrain == TERRAIN_OBJECT_PART && y) {
  unsigned above = MAP_TILE_TERRAIN(record?design_retail_terrain(record->tileCodes[(y-1)*record->width+x]):design_terrain_at(x,y-1));
  if (above == TERRAIN_BLACK_CANNON || above == TERRAIN_DEATHRAY)
   picture = 31;
 }
 if (picture + army >= ARRAY_COUNT(art_data_021587e0_u16)) return;
 unsigned offset = mini_offsets[picture + army];

 const u16 *dot = NULL;
 if (unit) {
  unsigned unit_army = design_preview_army(record,(unit >> DESIGN_OWNER_SHIFT) + 1);
  if (18 + unit_army < ARRAY_COUNT(art_data_021587e0_u16)) {
   unsigned dot_offset = mini_offsets[18 + unit_army];
   if (dot_offset + 6 < ARRAY_COUNT(art_data_02139d90_u16))
    dot = design_preview_dots + dot_offset;
  }
 }

 const unsigned left=origin_x+x*4,top=origin_y+y*4;
 for (unsigned row = 0; row < 4 && top + row < 192; ++row) {
  unsigned at = offset + row * 2;
  if (at >= ARRAY_COUNT(art_data_02149080_u16)) break;
  unsigned texels = mini_pictures[at];
  if (dot) texels = (texels & design_preview_dot_mask[row]) | dot[row * 2];
  for (unsigned col = 0; col < 4 && left + col < 256; ++col) {
   unsigned ink = (texels >> (col * 4)) & 15;
   if (ink) pixels[(top + row) * 256 + left + col] = colour((const u8 *)mini_palette, ink);
  }
 }
}

static void design_draw_overview(u32 *pixels)
{
 design_striped_window(pixels,128,24,16,20);
 design_striped_window(pixels,24,16,10,4);
 memcpy(design_count_background, pixels, sizeof(design_count_background));
 /* Retail preview uses four pixels per map tile. */
 unsigned width=design_width(),height=design_height();
 unsigned counts[5][6]={{0}},unit_count[4]={0},properties=0;
 unsigned silos=0,seams=0;
 static const unsigned columns[]={TERRAIN_HQ,TERRAIN_CITY,TERRAIN_BASE,
                                 TERRAIN_AIRPORT,TERRAIN_PORT,TERRAIN_COM_TOWER};
 for(unsigned y=0;y<height;++y)for(unsigned x=0;x<width;++x){
  unsigned tile=design_terrain_at(x,y),terrain=MAP_TILE_TERRAIN(tile);
  unsigned owner=MAP_TILE_OWNER(tile),unit=design_unit_at(x,y);
  unsigned preview_unit=port_design_preview_unit_visible(frame-design_open_frame,y,height)?unit:0;
  design_draw_preview_tile(pixels,x,y,tile,preview_unit,design_retail_map,6,48);
  if(Ov006_GetPropertyKind(tile))++properties;
  silos += terrain==TERRAIN_SILO;
  seams += terrain==TERRAIN_PIPE_SEAM;
  if(unit)++unit_count[(unit>>DESIGN_OWNER_SHIFT)&3];
  for(unsigned col=0;col<6;++col)
   if(terrain==columns[col] && owner<5)++counts[owner][col];
 }
 /* Ov006_DrawPropertyCounts positions the six columns 19 pixels apart.
  * Each army row uses its building palette, including its native HQ art. */
 /* OAM displays earlier submissions above later ones. Draw the rows in
  * reverse order so upper property sprites cover the row beneath them. */
 for (unsigned owner = 5; owner-- > 0;) {
  unsigned army = design_army_colour(owner);
  for (unsigned col = 6; col-- > 0;) {
   if (!owner && !col) continue;
   unsigned terrain = columns[col];
   unsigned bank = army ? army + 6 : property_info[TERRAIN_LAB * 2 + 1];
   const u8 *tiles = property_pictures + terrain * 256;
   if (col == 0 && army >= 1 && army <= 5)
    tiles = design_army_hq_tiles + ((army - 1) * 2 + ((owner - 1) & 1)) * 256;
   int x = 136 + (int)col * 19;
   int y = 21 + (int)owner * 25;
   unsigned count = counts[owner][col];
   design_count_sprite(pixels, x, y, 32, tiles, property_palettes + bank * 32, count);
   if (count) design_small_number(pixels, x + 9, y + 25, count);
  }
 }

 const unsigned special_terrain[] = {TERRAIN_SILO, TERRAIN_PIPE_SEAM};
 const unsigned palette_terrain[] = {TERRAIN_SILO, TERRAIN_PIPE};
 const unsigned special_counts[] = {silos, seams};
 for (unsigned i = 0; i < 2; ++i) {
  int x = 136 + (int)i * 20;
  unsigned bank = property_info[palette_terrain[i] * 2 + 1];
  design_count_sprite(pixels, x, 144, 32, property_pictures + special_terrain[i] * 256,
                      property_palettes + bank * 32, special_counts[i]);
  if (special_counts[i]) design_small_number(pixels, x + 8, 168, special_counts[i]);
 }
 for (unsigned owner = 1; owner <= 4; ++owner) {
  unsigned army = design_army_colour(owner);
  const u8 *tiles = design_unit_icon_tiles(UNIT_MECH, army);
  unsigned count = unit_count[owner - 1];
  int x = 174 + (int)(owner - 1) * 20;
  if (tiles) design_count_sprite(pixels, x, 156, 16, tiles,
                                (const u8 *)gArmyPalettes[army - 1], count);
  if (count) design_small_number(pixels, x + 8, 168, count);
 }
 design_label(pixels,2,10,145);
 design_label(pixels,1,10,167);
 design_label(pixels,3,26,138);
 design_label(pixels,3,70,138);
 if(!design_play_error())design_label(pixels,0,18,4);
 design_small_number(pixels,58,137,unit_count[design_army]<50?50-unit_count[design_army]:0);
 design_small_number(pixels,102,137,properties<60?60-properties:0);
 design_cell(pixels,design_card_cells,sizeof(design_card_cells),0,
             design_cards,sizeof(design_cards),design_obj_palette,88,166);
 design_cell(pixels,design_card_cells,sizeof(design_card_cells),1,
             design_cards,sizeof(design_cards),design_obj_palette,48,166);
 /* Ov006_QueueScreen1Sprites places the icon and name on each card. */
 unsigned unit = design_selected_unit(design_panel==DESIGN_PANEL_UNITS?design_panel_selection:design_unit);
 if (unit) {
  design_icon(pixels, 40, 150, unit, design_army + 1);
  sprite(pixels, 32, 169, 32, 16, NativeCorner_UnitType_GetPictureTiles(unit),
         design_obj_palette);
 }

 unsigned index = design_panel==DESIGN_PANEL_TERRAIN?design_panel_selection:
                  design_retail?design_retail_brush:design_brush;
 unsigned brush = design_brush_tile(index);
 unsigned ground = MAP_TILE_TERRAIN(brush);
 unsigned owner = MAP_TILE_OWNER(brush);

 unsigned army = design_army_colour(owner);
 const u8 *palette = NativeCorner_Terrain_GetPalette(ground, army);
 const u8 *picture=property_pictures+ground*256;
 if(ground==TERRAIN_HQ && army>=1 && army<=5)
  picture=design_army_hq_tiles+((army-1)*2+((owner-1)&1))*256;
 sprite(pixels, 80, 136, 16, 32, picture, palette);
 sprite(pixels, 72, 169, 32, 16, NativeCorner_Terrain_GetIconTiles(ground),
        design_obj_palette);
 design_small_number(pixels,18,153,width?design_x+1:0);
 design_small_number(pixels,18,175,height?design_y+1:0);
}

#include "game/map_bg.h"
#include "native-battle/land_assets.inc"
static const u32 *const design_owner_offsets = art_data_0216826c_u32;

static u8 design_ground_tiles[0x5c00],design_ground_palette[512];
static int design_ground_ready;
static int design_load_ground(void)
{
 if(design_ground_ready)return 0;
 u8 palettes[288];
 if(load(land_tiles[0]+1,design_ground_tiles,sizeof(design_ground_tiles),1) ||
    load(land_bg_pal[0]+1,palettes,sizeof(palettes),0) ||
    load("bmap/003",design_tile_codes,sizeof(design_tile_codes),1))return -1;
 memcpy(design_ground_palette+64,palettes,192);
 design_ground_ready=1;
 return 0;
}

static int design_draw_canvas(u32 *pixels)
{
 unsigned width=design_width(),height=design_height();
 if(!width || !height)return 0;
 u16 codes[0x508];
 u8 terrain[0x508],placements[0x508],armies[5]={0};
 for(unsigned owner=1;owner<5;++owner)armies[owner]=design_army_colour(owner);
 for(unsigned y=0;y<height;++y)for(unsigned x=0;x<width;++x){
  unsigned at=y*width+x;
  terrain[at]=design_terrain_at(x,y);
  placements[at]=design_unit_at(x,y);
  codes[at]=design_retail_map?design_retail_map->tileCodes[at]:
                              design_find_retail_code(terrain[at]);
 }
 if(!design_retail_map)port_design_refit_draft(codes,terrain,width,height);
 if(port_map_editor_draw(codes,terrain,placements,width,height,armies,
                         design_x,design_y,frame-design_open_frame,design_pointer_tool==DESIGN_ERASE_UNIT,pixels))return -1;
 return 0;
}

static void design_draw_toolbar(u32 *pixels)
{
 /* Ov006_AddSlotButtons draws eight 32x32 sprites from mapedit/000. */
 int units=design_retail?design_retail_tool==DESIGN_EDIT_UNITS:design_unit_mode;
 unsigned selected=units?DESIGN_PAINT_UNIT:DESIGN_PAINT_TERRAIN;
 if(design_pointer_tool>=0)selected=(unsigned)design_pointer_tool;
 else if(design_pointer_tool==-2)selected=DESIGN_TOOLBAR_COUNT;
 if(design_is_popup())selected=DESIGN_MENU;
 for(unsigned i=0;i<DESIGN_TOOLBAR_COUNT;++i){
  unsigned picture=i+(i && i==selected?7:0);
  sprite(pixels,port_design_toolbar_x(i,frame-design_toolbar_frame,design_transition==DESIGN_TRANS_TOOLBAR_OUT),0,32,32,design_toolbar+picture*512,design_obj_palette);
 }
}

/* Runtime text bank 0x7e000000 is extracted from the user's ROM. Use the
 * original coordinates for the Help pages and the original toolbar art. */
static void design_text(u32 *pixels,int x,int y,unsigned width,unsigned id)
{
 const u8 *p=Text_Get(0x7e000000+id);
 if(!p)return;
 char line[160];unsigned n=0;
 for(unsigned guard=0;guard<1024 && *p && y<184;++guard){
  unsigned ch=*p++;
  if(ch==9 || ch==10 || ch==11){if(*p)++p;continue;}
  if(ch==13 || ch==12 || ch==15){
   if(n){line[n]=0;selector_map_name(pixels,x,y,width,line,0);y+=16;n=0;}
   continue;
  }
  if(ch>=32 && n+1<sizeof line)line[n++]=(char)ch;
 }
 if(n && y<184){line[n]=0;selector_map_name(pixels,x,y,width,line,0);}
}
static void design_popup_frame(u32 *pixels,PortDesignRect box);
static void design_draw_help(u32 *pixels)
{
 static const unsigned positions[][3]={{1,1,6},{9,1,7},{9,3,8},{1,5,9},{9,5,10},{9,7,11},{1,9,45},
  {4,15,47},{10,15,46},{16,15,48},{22,15,49},{4,21,51},{10,21,50},{16,21,52}};
 if(design_retail)design_popup_frame(pixels,(PortDesignRect){0,0,256,192});
 else campaign_fill(pixels,0,0,256,192,design_paper);
 if(!design_help_page){
  for(unsigned i=0;i<ARRAY_COUNT(positions);++i)
   design_text(pixels,positions[i][0]*8,positions[i][1]*8,i>=7?48:256-positions[i][0]*8,positions[i][2]);
  for(unsigned i=1;i<=7;++i){unsigned j=i-1;
   sprite(pixels,32+(j%4)*48,j<4?88:136,32,32,design_toolbar+i*512,design_obj_palette);
  }
 }else{
  static const unsigned ids[]={12,13,16,14,15};
  static u8 tiles[640],cells[104];static int loaded;
  if(!loaded)loaded=load("mapedit/00b",tiles,sizeof tiles,1) || load("mapedit/00c",cells,sizeof cells,0)?-1:1;
  for(unsigned i=0;i<5;++i){
   design_text(pixels,56,40+16*i,196,ids[i]);
   if(loaded==1)design_cell(pixels,cells,sizeof cells,i,tiles,sizeof tiles,design_obj_palette,40,48+16*i);
  }
  if(!design_retail)design_text(pixels,8,144,240,53);
 }
 if(design_retail)sprite(pixels,224,128,32,32,common_controls+1024,common_palette);
 back_button(pixels);
}
/* Read-only preview of the selected save slot using the same retail
 * MapPreview terrain and unit dot renderer as the active draft overview. */
static void design_draw_saved_preview(u32 *pixels,unsigned slot)
{
 selector_window(pixels,48,24,20,18);
 char label[48];snprintf(label,sizeof label,"Design Map %u",slot+1);
 selector_map_name(pixels,56,32,144,label,0);
 if(!design_slot_present[slot] || !design_slot_valid[slot]){
  selector_map_name(pixels,64,92,128,design_slot_present[slot]?"Unreadable map":"No data",1);return;
 }
 const DesignMapRecord *record=&design_slot_records[slot];
 char name[PORT_NAME_CAPACITY];port_design_name_copy(name,record->name);
 selector_map_name(pixels,56,48,144,*name?name:"Unnamed map",0);
 unsigned left=128-record->width*2,top=106-record->height*2;
 for(unsigned y=0;y<record->height;++y)for(unsigned x=0;x<record->width;++x){
  unsigned i=y*record->width+x;
  design_draw_preview_tile(pixels,x,y,design_retail_terrain(record->tileCodes[i]),record->units[i],record,left,top);
 }
 snprintf(label,sizeof label,"%u x %u   %u players",record->width,record->height,record->playerCount);
 selector_map_name(pixels,56,150,144,label,0);
}
/* NameEntry_SetUpScreen / NameEntry_LoadButtonSprites. The actual retail
 * keyboard background, control buttons and caret are read from the local
 * extracted ROM. The adapter leaves the DS task/script state untouched. */
static u8 design_name_map[2048],design_name_button_tiles[1536],design_name_button_cells[84],design_name_button_pal[32],
          design_name_caret_tiles[64],design_name_caret_cells[24],design_name_caret_pal[32];
static int design_name_art_state;
static void design_name_art_load(void)
{
 if(design_name_art_state)return;
 if(load("rikiishi/055",design_name_map,sizeof design_name_map,1) ||
    load("rikiishi/059",design_name_button_tiles,sizeof design_name_button_tiles,1) ||
    load("rikiishi/05a",design_name_button_cells,sizeof design_name_button_cells,0) ||
    load("rikiishi/05b",design_name_button_pal,sizeof design_name_button_pal,0) ||
    load("rikiishi/056",design_name_caret_tiles,sizeof design_name_caret_tiles,1) ||
    load("rikiishi/057",design_name_caret_cells,sizeof design_name_caret_cells,0) ||
    load("rikiishi/058",design_name_caret_pal,sizeof design_name_caret_pal,0))design_name_art_state=-1;
 else design_name_art_state=1;
}
static void design_draw_name(u32 *pixels)
{
 design_name_art_load();
 if(map_background(pixels,0))campaign_fill(pixels,0,0,256,192,design_paper);
 int rendered=0;
 if(design_name_art_state==1){
  u16 map[1024];memcpy(map,design_name_map,sizeof map);
  for(unsigned row=0;row<4;++row){unsigned base=row*32;u16 a=map[base],b=map[base+1],c=map[base+2];
   memset(map+base,0,64);map[base+11]=a;for(unsigned i=0;i<8;++i)map[base+12+i]=b;map[base+20]=c;}
  if(!port_text_bg(map_frame_tiles,sizeof map_frame_tiles,(const u8 *)map,sizeof map,ui_palette,sizeof ui_palette,4,32,32,0,0,scratch)){
   for(unsigned i=0;i<256*192;++i)if(scratch[i])pixels[i]=scratch[i];rendered=1;
  }
 }
 if(!rendered){selector_window(pixels,88,0,10,4);selector_window(pixels,0,32,32,11);}
 selector_map_name(pixels,96,8,64,design_name_edit,0);
 for(unsigned i=0;i<PORT_NAME_KEYS;++i){
  int x=8+(int)(i%15)*16,y=40+(int)(i/15)*16;char key[2]={port_design_name_char(i),0};
  int width=Text_GetPrintWidth(key);
  selector_map_name(pixels,x+(width<6?(6-width)/2:0),y,14,key,0);
 }
 static const int centers[]={42,122,210};static const char *const labels[]={"Cancel","OK","Delete"};
 for(unsigned i=0;i<3;++i){
  if(design_name_art_state==1)design_cell(pixels,design_name_button_cells,sizeof design_name_button_cells,i,
        design_name_button_tiles,sizeof design_name_button_tiles,design_name_button_pal,centers[i],128);
  else{selector_window(pixels,centers[i]-28,120,8,3);selector_map_name(pixels,centers[i]-20,128,56,labels[i],0);}
 }
 int caret=Text_GetPrintWidth(design_name_edit)+4;if(caret>60)caret=60;
 if(design_name_art_state==1)design_cell(pixels,design_name_caret_cells,sizeof design_name_caret_cells,0,
       design_name_caret_tiles,sizeof design_name_caret_tiles,design_name_caret_pal,96+caret,24);
 if(!design_name_intro && design_name_cursor<PORT_NAME_KEYS){int x=6+(int)(design_name_cursor%15)*16,y=36+(int)(design_name_cursor/15)*16;
  corner(pixels,x,y,0,0);corner(pixels,x+8,y+8,1,1);}
 else if(!design_name_intro){int x=centers[design_name_cursor-PORT_NAME_CANCEL]-32;corner(pixels,x,120,0,0);corner(pixels,x+56,136,1,1);}
 if(design_name_message){selector_window(pixels,24,152,26,4);selector_map_name(pixels,32,160,192,design_name_message,0);}
}
static void design_draw_confirmation(u32 *pixels)
{
 static u32 dialogue[256*192];char question[128];
 design_confirm_question(question,sizeof question);
 unsigned n=design_confirm_visible(),age=frame-design_confirm_frame,height=age>=12?48:age*4;
 question[n]=0;
 if(n>design_confirm_spoken){if(!design_confirm_forced)port_unit_audio_effect(0x10003);design_confirm_spoken=n;}
 port_front_draw_dialogue_frame(dialogue,144);
 int portrait=design_retail && design_confirm_parent!=DESIGN_PANEL_NAME;
 if(portrait)port_front_draw_dialogue_portrait(dialogue,CO_RACHEL,144,0);
 port_ui_text(dialogue,portrait?56:16,152,question,0xff101010);
 if(design_confirm_ready()){
  const char *choices=Text_Get(0xc00002ae);
  if(choices)port_ui_text(dialogue,portrait?64:24,168,choices,0xff101010);
  unsigned t=frame%46,step=t<12?0:t<18?1:t<40?2:1;
  sprite(dialogue,(portrait?64:24)+(int)design_panel_selection*32,168,8,16,campaign_cursor_tiles+(3+step*2)*32,ui_palette);
 }
 for(unsigned y=0;y<height;++y)memcpy(pixels+(192-height+y)*256,dialogue+(144+y)*256,256*sizeof(u32));
}
/* Original single-line Rachel messages, with reveal and continue cursor. */
static void design_draw_rachel_message(u32 *pixels,u32 id,unsigned start,unsigned ready)
{
 static u32 dialogue[256*192];
 if(frame<start)return;
 unsigned age=frame-start,height=age>=12?48:age*4;
 const u8 *text=Text_Get(id);char line[64];unsigned n=0;
 unsigned visible=age<12?0:(age-12)/2;
 if(text)while(*text>=32 && n<sizeof(line)-1 && n<visible)line[n++]=(char)*text++;
 line[n]=0;
 port_front_draw_dialogue_frame(dialogue,144);
 port_front_draw_dialogue_portrait(dialogue,CO_RACHEL,144,0);
 port_ui_text(dialogue,56,152,line,0xff101010);
 if(age>=ready){unsigned t=frame%46,step=t<12?0:t<18?1:t<40?2:1;
  int x=56+(Text_GetPrintWidth(line)/8)*8+8;if(x>248)x=248;
  sprite(dialogue,x,160,8,8,campaign_cursor_tiles+step*32,ui_palette);}
 for(unsigned y=0;y<height;++y)memcpy(pixels+(192-height+y)*256,dialogue+(144+y)*256,256*sizeof(u32));
}
static const char *design_popup_label(unsigned i,char *buffer,size_t size)
{
 if(design_panel==DESIGN_PANEL_MENU)return design_popup_labels[i];
 if(design_panel==DESIGN_PANEL_FILE)return design_file_labels[i];
 if(design_panel==DESIGN_PANEL_FILL)return design_fill_labels[i];
 if(design_panel==DESIGN_PANEL_CONFIRM)return i?"No":"Yes";
 if(design_retail && design_slot_valid[i]){char name[PORT_NAME_CAPACITY];port_design_name_copy(name,design_slot_records[i].name);
  snprintf(buffer,size,"%u  %s",i+1,*name?name:"Unnamed map");}
 else snprintf(buffer,size,"Design Map %u%s",i+1,design_slot_present[i]?(design_slot_valid[i]?"":" - Unreadable"):" - Empty");
 return buffer;
}
/* Window_DrawFrameStriped and PopupMenu_DrawItems, using the same
 * ROM frame tiles and icon-control data as the field command popup. */
static void design_popup_frame(u32 *pixels,PortDesignRect box)
{
 /* Use all of the original Window_DrawFrameStriped tile tables,
  * including the penultimate right-edge tile and alternating bottom
  * edge. A generic nine-slice loses part of the retail frame. */
 design_striped_window(pixels,box.x,box.y,box.w/8,box.h/8);
}
static void design_popup_cursor(u32 *pixels,PortDesignRect row)
{
 corner(pixels,row.x-4,row.y-4,0,0);corner(pixels,row.x+row.w-4,row.y-4,1,0);
 corner(pixels,row.x-4,row.y+row.h-4,0,1);corner(pixels,row.x+row.w-4,row.y+row.h-4,1,1);
}
static void design_popup_text(u32 *pixels,PortDesignRect row,unsigned id,int grey)
{
 const u8 *text=Text_Get(0x7e000000+id);
 if(!text)return;
 /* Retail Text_PrintImmediate draws on a separate BG layer. The frame's
  * right tile has four visible paper pixels beyond the nominal row width;
  * allow glyphs to reach that inset instead of clipping the final column
  * of Help/Exit (x=56 in the root menu). Keep touch/cursor bounds unchanged. */
 row.w+=4;
 if(text[0]==9 && text[1]>=128 && text[1]-128<sizeof art_data_0215875c_u8){
  unsigned icon_id=art_data_0215875c_u8[text[1]-128];
  const FactoryIcon *icon=&factory_icons[icon_id];
  if(icon->tiles)sprite(pixels,row.x,row.y,icon->width,icon->height,icon->tiles,factory_icon_palettes[icon->bank]);
  text+=2;row.x+=16;row.w-=16;
 }
 /* Text control 0x18 is used as a word space in Name Entry. */
 char name[64];unsigned n=0;
 while(*text && n+1<sizeof name){unsigned c=*text++;if(c==24)c=' ';if(c>=32)name[n++]=(char)c;}
 name[n]=0;selector_map_name(pixels,row.x,row.y,row.w,name,grey);
}
static void design_draw_panel(u32 *pixels)
{
 if(design_panel==DESIGN_PANEL_HELP){design_draw_help(pixels);return;}
 if(design_panel==DESIGN_PANEL_CONFIRM){design_draw_confirmation(pixels);return;}
 unsigned count=design_panel_count();
 if(!count)return;
 if(design_is_popup()){
  PortDesignRect box=design_popup_box();
  design_popup_frame(pixels,box);
  sprite(pixels,112,0,32,16,common_controls+3*512+256,common_palette);
  for(unsigned i=0;i<count;++i){
   PortDesignRect row=design_popup_row(i);
   int y=row.y;
   if(design_retail && (design_panel==DESIGN_PANEL_LOAD || design_panel==DESIGN_PANEL_SAVE)){
    if(design_slot_valid[i]){
     const FactoryIcon *icon=&factory_icons[3];
     if(icon->tiles)sprite(pixels,24,y,icon->width,icon->height,icon->tiles,factory_icon_palettes[icon->bank]);
     char name[PORT_NAME_CAPACITY];port_design_name_copy(name,design_slot_records[i].name);
     selector_map_name(pixels,40,y,64,name,0);
    }else if(!design_slot_present[i])design_text(pixels,32,y,72,17);
    else selector_map_name(pixels,32,y,72,"Unreadable",1);
   }else if(design_panel==DESIGN_PANEL_MENU){
    static const unsigned ids[]={39,40,42,43};design_popup_text(pixels,row,ids[i],0);
   }else if(design_panel==DESIGN_PANEL_FILE){
    static const unsigned ids[]={36,37,38};design_popup_text(pixels,row,ids[i],design_retail && i==0 && !design_any_slot());
   }else if(design_retail && design_panel==DESIGN_PANEL_FILL){
    if(i<4){
     unsigned terrain=design_fill_terrain[i];
     /* Original terrain graphics, clipped to the menu's 16-pixel icon cell. */
     sprite(pixels,row.x,y,16,16,property_pictures+terrain*256+128,
            NativeCorner_Terrain_GetPalette(terrain,0));
     row.x+=16;row.w-=16;
    }
    design_popup_text(pixels,row,24+i,0);
   }else{
    char label[64];selector_map_name(pixels,row.x+2,y,row.w-4,design_popup_label(i,label,sizeof label),design_panel==DESIGN_PANEL_LOAD && !design_slot_valid[i]);
   }
  }
  design_popup_cursor(pixels,design_popup_row(design_panel_selection));
  return;
 }
 /* Original window 0 controls darkening (BLDY 9), not a whole-screen
  * overlay. Entries appear only when state 4 installs the buttons. */
 int units=design_panel==DESIGN_PANEL_UNITS;
 int opening=design_transition==DESIGN_TRANS_PALETTE_IN,closing=design_transition==DESIGN_TRANS_PALETTE_OUT;
 PortDesignWindow w=port_design_palette_window(opening||closing?frame-design_transition_frame:64,units,closing);
 for(int y=w.top;y<w.bottom;++y)for(int x=w.left;x<=w.right;++x){
  u32 v=pixels[y*256+x];pixels[y*256+x]=0xff000000|((((v>>16)&255)*7/16)<<16)|((((v>>8)&255)*7/16)<<8)|((v&255)*7/16);
 }
 if(opening || closing)return;
 /* Render only the affine entries into an independent transparent layer.
  * The original page change scales X around each entry's centre. */
 u32 *destination=pixels;
 unsigned scale=design_transition==DESIGN_TRANS_PALETTE_PAGE?port_design_palette_scale(frame-design_transition_frame):256;
 static u32 entry_layer[256*192];
 if(scale!=256){memset(entry_layer,0,sizeof entry_layer);pixels=entry_layer;}
 for(unsigned i=0;i<count;++i){
  if(!design_palette_selectable(i))continue;
  PortDesignRect r=port_design_palette_rect(i,units,count);
  if(design_retail){PortDesignRect hit=port_design_retail_entry(i,units,count);
   r.x=hit.x-4;r.y=units?hit.y:hit.y-14;
  }
  if(units){
   unsigned unit=design_selected_unit(i);
   if(unit){
    design_icon(pixels,r.x+8,r.y,unit,design_army+1);
    sprite(pixels,r.x,r.y+17,32,16,NativeCorner_UnitType_GetPictureTiles(unit),design_obj_palette);
   }else{
    selector_window(pixels,r.x,r.y,6,3);
    selector_map_name(pixels,r.x+7,r.y+5,40,"Erase",0);
   }
  }else{
   unsigned brush=design_brush_tile(i);
   unsigned terrain=MAP_TILE_TERRAIN(brush);
   unsigned owner=MAP_TILE_OWNER(brush);
   unsigned army=design_army_colour(owner);
   const u8 *tiles=property_pictures+terrain*256;
   if(terrain==TERRAIN_HQ && army>=1 && army<=5)
    tiles=design_army_hq_tiles+((army-1)*2+((owner-1)&1))*256;
   sprite(pixels,r.x+8,r.y,16,32,tiles,NativeCorner_Terrain_GetPalette(terrain,army));
   sprite(pixels,r.x,r.y+(design_retail?34:32),32,16,NativeCorner_Terrain_GetIconTiles(terrain),design_obj_palette);
  }
  if(i==design_panel_selection && design_transition!=DESIGN_TRANS_PALETTE_PAGE){
   if(design_retail)design_popup_cursor(pixels,port_design_retail_entry(i,units,count));
   else{corner(pixels,r.x,r.y,0,0);corner(pixels,r.x+r.w-8,r.y,1,0);
   corner(pixels,r.x,r.y+r.h-8,0,1);corner(pixels,r.x+r.w-8,r.y+r.h-8,1,1);}
  }
 }
 if(scale!=256){
  if(scale)for(unsigned i=0;i<count;++i){
   if(!design_palette_selectable(i))continue;
   PortDesignRect r=port_design_palette_rect(i,units,count);
   if(design_retail){PortDesignRect hit=port_design_retail_entry(i,units,count);r.x=hit.x-4;r.y=units?hit.y:hit.y-14;r.h=units?33:50;}
   int width=(r.w*(int)scale+255)/256,left=r.x+(r.w-width)/2;
   for(int y=r.y;y<r.y+r.h;++y)for(int x=0;x<width;++x){
    u32 v=entry_layer[y*256+r.x+x*r.w/width];if(v)destination[y*256+left+x]=v;
   }
  }
  pixels=destination;
 }
 if(design_retail){
  /* mapedit/002 occupies OBJ tiles 0x24a..0x25d; its second palette
   * is loaded into bank 17. All retail colour buttons are visible. */
  static const unsigned art[]={0,1,3,2,4};
  for(unsigned army=0;army<(units?4:5);++army){
   PortDesignRect r=port_design_retail_army(units,army);
   unsigned index=units?art[army]:army?art[army-1]:art[4];
   sprite(pixels,r.x,r.y,16,16,design_army_buttons+index*128,design_obj_palette+32);
  }
  selector_window(pixels,0,160,28,4);design_text(pixels,8,168,208,53);
 }else for(unsigned army=0;army<design_palette_armies();++army){
  PortDesignRect r=design_army_button(army);
  if(!units && design_retail){
   sprite(pixels,r.x+7,r.y-4,16,32,property_pictures+TERRAIN_CITY*256,
          NativeCorner_Terrain_GetPalette(TERRAIN_CITY,design_army_colour(army)));
  }else design_icon(pixels,r.x+7,r.y+2,UNIT_INFANTRY,army+1);
  if(army==design_palette_army()){
   corner(pixels,r.x,r.y,0,0);corner(pixels,r.x+r.w-8,r.y,1,0);
   corner(pixels,r.x,r.y+r.h-8,0,1);corner(pixels,r.x+r.w-8,r.y+r.h-8,1,1);
  }
 }
 back_button(pixels);
}

/* Host-only messages cover the map only when there is something to report. */
static void design_draw_status(u32 *pixels)
{
 if(!strcmp(design_status,"Empty slot") || !strcmp(design_status,"Imported map") ||
    !strcmp(design_status,"Unsaved changes") || !strcmp(design_status,"Retail map loaded") ||
    !strcmp(design_status,"Retail draft loaded") || !strcmp(design_status,"New retail draft") ||
    !strcmp(design_status,"Saved map loaded") || !strcmp(design_status,"Returned from test battle") ||
    !strcmp(design_status,"Map saved") || !strcmp(design_status,"Map saved to retail file"))return;
 selector_window(pixels,0,168,32,3);
 selector_map_name(pixels,8,173,240,design_status,0);
}

static int design_draw(u32 *pixels,int upper)
{
 if(!upper){
  if(design_intro && design_guide_exit && frame-design_guide_exit>=14){
   design_intro=0;design_guide_exit=0;design_toolbar_frame=frame;
  }
  design_transition_tick();
 }
 unsigned draw_bit = upper ? 2u : 1u;
 int first_draw = !(design_logged_draws & draw_bit);
 const char *side = upper ? "upper" : "lower";
 if(first_draw)port_diagnostic("Design Room: first %s draw started", side);
 if(design_load_objects()){
  port_diagnostic("Design Room: failed to load interface graphics");
  return -1;
 }
 if(design_load_ground()){
  port_diagnostic("Design Room: failed to load terrain graphics");
  return -1;
 }
 const u32 background=upper?design_paper:0xff000000;
 campaign_fill(pixels,0,0,256,192,background);
 if(upper){
  if(design_background(pixels)){
   port_diagnostic("Design Room: failed to draw upper background");
   return -1;
  }
  int slot=design_preview_slot();
  if(design_retail && slot>=0 && (unsigned)slot<design_file_slots())design_draw_saved_preview(pixels,(unsigned)slot);
  else design_draw_overview(pixels);
 }else if(design_panel==DESIGN_PANEL_NAME || (design_panel==DESIGN_PANEL_CONFIRM && design_confirm_parent==DESIGN_PANEL_NAME)){
  design_draw_name(pixels);
  if(design_panel==DESIGN_PANEL_CONFIRM)design_draw_panel(pixels);
  else if(design_name_intro)design_draw_rachel_message(pixels,0xc00002fb,design_name_prompt_frame,56);
  unsigned light=design_panel==DESIGN_PANEL_CONFIRM?32:port_design_name_fade(frame-design_name_frame,
   design_transition==DESIGN_TRANS_NAME_OUT || design_transition==DESIGN_TRANS_SAVE);
  if(light<32)for(unsigned i=0;i<256*192;++i){u32 v=pixels[i];
   pixels[i]=0xff000000|((((v>>16)&255)*light/32)<<16)|((((v>>8)&255)*light/32)<<8)|((v&255)*light/32);
  }
 }else{
  if(design_draw_canvas(pixels)){
   port_diagnostic("Design Room: failed to draw lower canvas");
   return -1;
  }
  if(!design_intro && design_panel==DESIGN_PANEL_NONE &&
     (!design_transition || design_transition==DESIGN_TRANS_TOOLBAR_OUT))design_draw_toolbar(pixels);
  if(!design_intro && (design_panel==DESIGN_PANEL_NONE || design_is_popup()))design_draw_status(pixels);
  design_draw_panel(pixels);
  if(design_no_data)design_draw_rachel_message(pixels,0x7e000012,design_no_data_frame,44);
  if(design_transition==DESIGN_TRANS_LOAD){
   unsigned age=frame-design_transition_frame;
   unsigned delay=design_transition_delay;
   int closing=age<delay;
   unsigned tick=closing?(age>PORT_DESIGN_LOAD_PREWAIT?age-PORT_DESIGN_LOAD_PREWAIT:0):
    (age>delay+PORT_DESIGN_LOAD_HOLD?age-delay-PORT_DESIGN_LOAD_HOLD:0);
   unsigned progress=tick*PORT_DESIGN_WIPE_SPEED;
   if(progress>PORT_DESIGN_WIPE_END)progress=PORT_DESIGN_WIPE_END;
   int width=Math_Ease(closing?4:1,closing?0:256,closing?256:0,progress,PORT_DESIGN_WIPE_END);
   int height=Math_Ease(closing?4:1,closing?0:192,closing?192:0,progress,PORT_DESIGN_WIPE_END);
   for(int y=0;y<192;++y)for(int x=0;x<256;++x){
    int top=y<height,bottom=y>=192-height,left=x<width,right=x>=256-width;
    if(closing?((top && left)||(bottom && right)):((top && right)||(bottom && left)))pixels[y*256+x]=0xff000000;
   }
  }else if(design_transition==DESIGN_TRANS_FILL){
   unsigned age=frame-design_transition_frame,delay=design_transition_delay,tail=PORT_DESIGN_FILL_AFTER;
   unsigned light=age<delay?(delay-age)*32/delay:(age-delay)*32/tail;
   if(light>32)light=32;
   for(unsigned i=0;i<256*192;++i){u32 v=pixels[i];pixels[i]=0xff000000|((((v>>16)&255)*light/32)<<16)|((((v>>8)&255)*light/32)<<8)|((v&255)*light/32);}
  }
  if(design_transition==DESIGN_TRANS_SAVE){
   unsigned age=frame-design_transition_frame,delay=design_transition_delay;
   unsigned height=48; /* The existing question window stays open for the write. */
   if(age>delay+PORT_DESIGN_SAVE_AFTER){unsigned t=age-delay-PORT_DESIGN_SAVE_AFTER;height=t>=12?0:48-t*4;}
   static u32 save_dialogue[256*192];port_front_draw_dialogue_frame(save_dialogue,144);
   if(!design_transition_applied || age<delay+2){
    const u8 *p=Text_Get(0xc00002b1);char line[128];unsigned row=0,n=0;
    if(p){if(*p==11)p+=2;for(;*p && row<2;++p){if(*p==13 || *p==14){line[n]=0;port_ui_text(save_dialogue,8,152+16*(int)row,line,0xff101010);n=0;++row;}else if(*p>=32 && n<127)line[n++]=(char)*p;}
     if(n && row<2){line[n]=0;port_ui_text(save_dialogue,8,152+16*(int)row,line,0xff101010);}}
   }else if(design_save_success){const u8 *p=Text_Get(0xc00002b2);char line[128];unsigned n=0;
    if(p){if(*p==12)++p;if(*p==11)p+=2;while(*p>=32 && n<127)line[n++]=(char)*p++;line[n]=0;port_ui_text(save_dialogue,8,152,line,0xff101010);}}
   else port_ui_text(save_dialogue,8,152,design_status,0xff101010);
   for(unsigned y=0;y<height;++y)memcpy(pixels+(192-height+y)*256,save_dialogue+(144+y)*256,256*sizeof(u32));
  }
  if(design_intro && frame-design_open_frame>=PORT_DESIGN_INTRO_DELAY){
   /* Event window slides 4 pixels/frame over its 48-pixel height. The
    * original picture 0x15 stays on Rachel for the welcome guide. */
   unsigned age=frame-design_open_frame-PORT_DESIGN_INTRO_DELAY;
   unsigned height=age>=12?48:age*4;
   if(design_guide_exit){unsigned t=frame-design_guide_exit;height=t<=2?48:(t>=14?0:48-(t-2)*4);}
   static u32 dialogue[256*192];
   port_front_draw_dialogue_frame(dialogue,144);
   if(port_front_draw_dialogue_portrait(dialogue,CO_RACHEL,144,0))return -1;
   unsigned remaining=design_guide_visible();
   if(remaining>design_guide_spoken){if(!design_guide_forced && !design_guide_exit)port_unit_audio_effect(0x10003);design_guide_spoken=remaining;}
   if(design_guide_exit && frame-design_guide_exit>2)remaining=0;
   for(unsigned row=0;row<2;++row){char line[128];unsigned n=(unsigned)strlen(design_guide_text[design_guide_page][row]);
    if(n>remaining)n=remaining;
    memcpy(line,design_guide_text[design_guide_page][row],n);line[n]=0;
    port_ui_text(dialogue,56,152+(int)row*16,line,0xff101010);remaining-=n;
   }
   if(!design_guide_exit && design_guide_visible()>=design_guide_length()){
    unsigned row=design_guide_text[design_guide_page][1][0]?1:0,t=frame%46,step=t<12?0:t<18?1:t<40?2:1;
    int width=Text_GetPrintWidth(design_guide_text[design_guide_page][row]);
    int x=56+(width/8)*8+8;if(x>248)x=248;
    sprite(dialogue,x,160+(int)row*16,8,8,campaign_cursor_tiles+step*32,ui_palette);
   }
   for(unsigned y=0;y<height;++y)memcpy(pixels+(192-height+y)*256,dialogue+(144+y)*256,256*sizeof(u32));
  }
 }
 if(first_draw){
  design_logged_draws |= draw_bit;
  port_diagnostic("Design Room: first %s draw completed", side);
 }
 return 0;
}

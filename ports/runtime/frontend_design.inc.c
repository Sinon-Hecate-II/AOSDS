#include "design_ui_layout.h"
/* The editor keeps its draft separate from the active battle and retail save. */
enum { DESIGN_WIDTH = 16, DESIGN_HEIGHT = 12, DESIGN_SLOTS = 4, DESIGN_ARMY_UNIT_LIMIT = 50 };
static const char design_magic[] = "AWDMAP4";
static const s8 *const design_standard_units = art_data_ov006_0236a7b4_s8;
static const s8 *const design_unlocked_units = art_data_ov006_0236a7d0_s8;
/* v2 used positions in a reduced palette. v3 stores retail unit and army codes. */
static const u8 design_legacy_units[]={
 0,UNIT_INFANTRY,UNIT_MECH,UNIT_RECON,UNIT_TANK,UNIT_ARTILLERY,UNIT_B_COPTER
};
enum { DESIGN_OWNER_SHIFT=6, DESIGN_UNIT_MASK=63 };
BOOL GameFlag_IsSet(int flag);

static unsigned design_palette_count(void)
{
 /* Erase occupies the first position. The retail tables end at -1. */
 return GameFlag_IsSet(0x2b)?27:26;
}

static unsigned design_selected_unit(unsigned brush)
{
 const s8 *palette=GameFlag_IsSet(0x2b)?design_unlocked_units:design_standard_units;
 return brush && brush<design_palette_count()?(unsigned)palette[brush-1]:0;
}

static u8 design_roster[DESIGN_HEIGHT][DESIGN_WIDTH];
static unsigned design_unit,design_army,design_unit_mode;
_Static_assert(UNIT_TYPE_COUNT<=DESIGN_UNIT_MASK+1,"unit type fits in six bits");
/* Keep the first six brush IDs stable for older local maps. Property values
 * use the same terrain and owner bits as Ov006_SetEntryTile. */
static const unsigned design_terrain[]={
 TERRAIN_PLAIN,TERRAIN_ROAD,TERRAIN_WOOD,TERRAIN_MOUNTAIN,TERRAIN_SEA,TERRAIN_CITY,
 MAP_TILE(TERRAIN_HQ,1),MAP_TILE(TERRAIN_HQ,2),
 MAP_TILE(TERRAIN_BASE,1),MAP_TILE(TERRAIN_BASE,2),
 MAP_TILE(TERRAIN_AIRPORT,1),MAP_TILE(TERRAIN_AIRPORT,2),
 MAP_TILE(TERRAIN_PORT,1),MAP_TILE(TERRAIN_PORT,2),
 MAP_TILE(TERRAIN_CITY,1),MAP_TILE(TERRAIN_CITY,2),
 MAP_TILE(TERRAIN_COM_TOWER,1),MAP_TILE(TERRAIN_COM_TOWER,2)
};
static const struct {
 const char *name;
 u32 colour;
} design_brushes[] = {
 {"Plain", 0xff91aa5e}, {"Road", 0xffbca67b}, {"Woods", 0xff477451},
 {"Mountain", 0xff82797d}, {"Water", 0xff4c83b0}, {"City", 0xffb88a65},
 {"P1 HQ",0xffd98570}, {"P2 HQ",0xff82a8d9},
 {"P1 Base",0xffd07159}, {"P2 Base",0xff5f93cc},
 {"P1 Airport",0xffe19481}, {"P2 Airport",0xff9fbfe6},
 {"P1 Port",0xffbd634d}, {"P2 Port",0xff4b79ad},
 {"P1 City",0xffcc7d69}, {"P2 City",0xff769bc7},
 {"P1 Tower",0xffad5848}, {"P2 Tower",0xff4d6f98}
};
enum { DESIGN_BRUSHES = sizeof(design_brushes)/sizeof(*design_brushes) };
_Static_assert(DESIGN_BRUSHES==sizeof(design_terrain)/sizeof(*design_terrain),"terrain brushes correspond to map tiles");
static u8 design_tiles[DESIGN_HEIGHT][DESIGN_WIDTH];
static unsigned design_x,design_y,design_brush,design_slot;
static int design_dirty,design_invalid,design_leave;
static const char *design_status;
static unsigned design_intro;
static unsigned design_guide_page,design_guide_count,design_guide_frame,design_guide_exit;
static char design_guide_text[16][2][128];
static int design_guide_forced;
static unsigned design_guide_spoken,design_confirm_frame,design_confirm_spoken;
/* A retail no-data message overlays the current popup without changing selection. */
static int design_no_data;
static unsigned design_no_data_frame;
static int design_confirm_ready(void);
static unsigned design_terrain_owner=1,design_help_page;
enum { DESIGN_LEGACY_SLOT, DESIGN_IMPORTED_SLOT, DESIGN_NEW_SLOT };
/* Non-legacy slots share the 30x20 DesignMapRecord editor and codec. */
static unsigned design_retail;
enum DesignRetailTool { DESIGN_BROWSE, DESIGN_EDIT_UNITS, DESIGN_EDIT_TERRAIN, DESIGN_TOOL_COUNT };
static enum DesignRetailTool design_retail_tool;
enum DesignToolbarButton {
 DESIGN_MENU, DESIGN_PICK_UNIT, DESIGN_PAINT_UNIT, DESIGN_ERASE_UNIT,
 DESIGN_UNIT_PALETTE, DESIGN_PICK_TERRAIN, DESIGN_PAINT_TERRAIN,
 DESIGN_TERRAIN_PALETTE, DESIGN_TOOLBAR_COUNT
};
enum DesignAction { DESIGN_STAY, DESIGN_LEAVE, DESIGN_PLAY };
static enum DesignPanel design_panel;
static unsigned design_panel_selection;
static enum DesignPanel design_pending_panel;
static unsigned design_pending_selection,design_toolbar_frame,design_name_frame;
enum DesignTransition { DESIGN_TRANS_NONE, DESIGN_TRANS_TOOLBAR_OUT, DESIGN_TRANS_NAME_OUT,
 DESIGN_TRANS_PALETTE_IN, DESIGN_TRANS_PALETTE_OUT, DESIGN_TRANS_PALETTE_PAGE,
 DESIGN_TRANS_SLOT_OPEN, DESIGN_TRANS_FILL, DESIGN_TRANS_LOAD, DESIGN_TRANS_SAVE };
static enum DesignTransition design_transition;
static unsigned design_transition_frame,design_pending_army,design_transition_target,design_transition_delay;
static int design_transition_applied,design_return_release,design_stroke_active;
static unsigned design_intro_pages;
static int design_pointer_tool=-1;
static unsigned design_retail_brush;
static u8 design_tile_codes[MAP_TILE_CODE_COUNT];
static DesignMapRecord design_retail_draft;
static DesignMapRecord *design_retail_map;

static FILE *design_open_slot(const char *path)
{
 if(!*path){errno=ENAMETOOLONG;return NULL;}
 FILE *file=fopen(path,"rb");
 if(!file && errno==ENOENT){
  char backup[1030];
  snprintf(backup,sizeof(backup),"%s.bak",path);
  file=fopen(backup,"rb");
 }
 return file;
}

static unsigned design_retail_cell(unsigned x,unsigned y)
{
 return y*design_retail_map->width+x;
}

/* Ov006_PackArmySlots stores packed player IDs in property cells.
 * The record's armyColours table separately preserves unit palettes. */
static unsigned design_retail_terrain(unsigned code)
{
 return design_tile_codes[code];
}

static void design_slot_path(char *path,size_t size,unsigned slot,int retail)
{
 const char *directory=getenv("AWDS_DESIGN_DIR");
 if(!directory || !*directory)directory=".";
 int length=snprintf(path,size,retail==DESIGN_NEW_SLOT?"%s/awds-design-new-%u.map":
                     retail?"%s/awds-design-retail-%u.map":"%s/awds-design-%u.map",
          directory,slot+1);
 if(length<0 || (size_t)length>=size)path[0]=0;
}

#include "game/rng.h"
void Ov006_GenerateRandomMap(void);

/* Run the retail generator against draft-local tiles and restore the active
 * battle pointers and random state before returning to the menu. */
static void design_generate_map(void)
{
 enum { WIDTH=30, HEIGHT=20 };
 static union { MapTiles tiles; u8 storage[sizeof(MapTiles)+HEIGHT*2]; } draft;
 Unk_02080440_1c4 header={.mapWidth=WIDTH,.mapHeight=HEIGHT};
 Unk_02080440_1c4 *saved_header=MAP_STATE->unk_1c4;
 MapTiles *saved_tiles=MAP_STATE->mapTiles;
 u32 saved_rng=gRngState;
 memset(&draft,0,sizeof(draft));
 for(unsigned y=0;y<HEIGHT;++y)draft.tiles.rowStart[y]=y*WIDTH;
 MAP_STATE->unk_1c4=&header;
 MAP_STATE->mapTiles=&draft.tiles;
 gRngState+=frame;
 Ov006_GenerateRandomMap();
 port_design_refit_map();
 MAP_STATE->unk_1c4=saved_header;
 MAP_STATE->mapTiles=saved_tiles;
 gRngState=saved_rng;

 design_retail_draft=(DesignMapRecord){
  .width=WIDTH,.height=HEIGHT,.playerCount=2,.armyColours={0,1,2}
 };
 memcpy(design_retail_draft.tileCodes,draft.tiles.mapCells,
        sizeof(design_retail_draft.tileCodes));
 design_status="Unsaved changes";
 design_retail_tool=DESIGN_EDIT_TERRAIN;
 design_x=7;
 design_y=4;
}

/* Older generated drafts can contain the generator's unfinished shoal code.
 * Codes 3 and 67 are the plain variants used by the retail refit routine. */
static void design_refit_generated_draft(DesignMapRecord *draft)
{
 u8 terrain[ARRAY_COUNT(draft->tileCodes)];
 unsigned count=draft->width*draft->height;
 for(unsigned i=0;i<count;++i){
  unsigned code=draft->tileCodes[i];
  terrain[i]=port_design_is_river_mouth(code)?TERRAIN_RIVER:code==0?TERRAIN_SHOAL:
             (code==3 || code==67)?TERRAIN_PLAIN:design_tile_codes[code];
 }
 port_design_refit_draft(draft->tileCodes,terrain,draft->width,draft->height);
}

static void design_load_retail(void)
{
 char path[1024];
 design_slot_path(path,sizeof(path),design_slot,design_retail);
 if(port_retail_save_enabled()){
  const DesignMapRecord *map=port_retail_design_map(design_slot);
  if(map)design_retail_draft=*map;
  else design_generate_map();
  if(load("bmap/003",design_tile_codes,sizeof(design_tile_codes),1)){
   design_status="Terrain table unavailable";
   return;
  }
  design_retail_map=&design_retail_draft;
  design_status=map?"Retail map loaded":"New retail draft";
  return;
 }
 FILE *file=design_open_slot(path);
 int needs_refit=file!=NULL && design_retail==DESIGN_NEW_SLOT;
 if(file){
  int valid=fread(&design_retail_draft,1,sizeof(design_retail_draft),file)==sizeof(design_retail_draft) &&
   fgetc(file)==EOF && !ferror(file) && port_retail_design_record_valid(&design_retail_draft);
  fclose(file);
  if(!valid){
   design_invalid=1;
   design_status="Invalid retail draft";
   return;
  }
  design_status="Retail draft loaded";
 }else{
  if(errno!=ENOENT){
   design_invalid=1;
   design_status="Cannot open retail draft";
   return;
  }
  if(design_retail==DESIGN_NEW_SLOT){
   design_generate_map();
  }else{
   const DesignMapRecord *original=port_retail_design_map(design_slot);
   if(!original){
    design_status="Empty retail slot";
    return;
   }
   design_retail_draft=*original;
   design_status="Imported map";
  }
 }
 if(load("bmap/003",design_tile_codes,sizeof(design_tile_codes),1)){
  design_status="Terrain table unavailable";
  return;
 }
 if(needs_refit)design_refit_generated_draft(&design_retail_draft);
 design_retail_map=&design_retail_draft;
}

/* Versioned byte format: signature, width, height, then row-major brush IDs. */
static void design_reset_draft(void)
{
 port_map_editor_reset_view();
 memset(design_tiles,0,sizeof(design_tiles));
 memset(design_roster,0,sizeof(design_roster));
 design_status="Empty slot";
 design_dirty=design_invalid=design_leave=0;
 design_x=design_y=design_army=0;
 design_terrain_owner=1;
 design_retail_map=NULL;
 design_panel=DESIGN_PANEL_NONE;design_no_data=0;
 design_transition=0;design_toolbar_frame=frame;design_stroke_active=0;
 design_pointer_tool=-1;
}

/* Saved records are opened only by the explicit slot-loading paths. */
static void design_load(void)
{
 design_reset_draft();
 char path[1024];
 design_slot_path(path,sizeof(path),design_slot,0);
 if(design_retail){
  design_load_retail();
  return;
 }
 FILE *file=design_open_slot(path);
 if(!file){
  if(errno!=ENOENT){
   design_invalid=1;
   design_status="Cannot open save slot";
  }
  return;
 }
 char magic[sizeof(design_magic)-1];
 int valid=fread(magic,1,sizeof(magic),file)==sizeof(magic) &&
  !memcmp(magic,design_magic,sizeof(magic)-1) &&
  (magic[sizeof(magic)-1]>='1' && magic[sizeof(magic)-1]<='4') &&
  fgetc(file)==DESIGN_WIDTH && fgetc(file)==DESIGN_HEIGHT &&
  fread(design_tiles,1,sizeof(design_tiles),file)==sizeof(design_tiles) &&
  (magic[sizeof(magic)-1]=='1' ||
   fread(design_roster,1,sizeof(design_roster),file)==sizeof(design_roster)) &&
  fgetc(file)==EOF && !ferror(file);
 fclose(file);
 for(unsigned y=0;valid && y<DESIGN_HEIGHT;++y){
  for(unsigned x=0;x<DESIGN_WIDTH;++x){
   unsigned placement=design_roster[y][x];
   unsigned brush_count=magic[sizeof(magic)-1]=='4'?DESIGN_BRUSHES:6;
   if(design_tiles[y][x]>=brush_count){valid=0;break;}
   if(!placement)continue;
   if(magic[sizeof(magic)-1]=='2'){
    unsigned brush=placement&15;
    unsigned army=placement>>4;
    if(!brush || brush>=sizeof(design_legacy_units) || army>=2){valid=0;break;}
    placement=(army<<DESIGN_OWNER_SHIFT)|design_legacy_units[brush];
    design_roster[y][x]=(u8)placement;
   }
   unsigned unit=placement&DESIGN_UNIT_MASK;
   if(!unit || unit>=UNIT_TYPE_COUNT || (placement>>DESIGN_OWNER_SHIFT)>=2){
    valid=0;
    break;
   }
  }
 }
 if(valid){design_status="Saved map loaded";return;}
 memset(design_tiles,0,sizeof(design_tiles));
 memset(design_roster,0,sizeof(design_roster));
 design_invalid=1;
 design_status="Invalid map file";
}

/* func_ov006_023580c0 selects the short welcome only if a saved map exists.
 * The host also recognises its separately stored native drafts. */
static int design_introduction_seen(void)
{
 for(unsigned slot=0;slot<LINK_DESIGN_MAPS_PER_PLAYER;++slot){
  if(port_retail_design_map(slot))return 1;
  if(!port_retail_save_enabled())for(unsigned kind=DESIGN_IMPORTED_SLOT;kind<=DESIGN_NEW_SLOT;++kind){
   char path[1024];DesignMapRecord map;design_slot_path(path,sizeof path,slot,kind);
   FILE *f=design_open_slot(path);if(!f)continue;
   int valid=fread(&map,1,sizeof map,f)==sizeof map && fgetc(f)==EOF && !ferror(f) && port_retail_design_record_valid(&map);
   fclose(f);if(valid)return 1;
  }
 }
 return 0;
}

static unsigned design_open_frame, design_logged_draws;
/* The original US guide already has explicit line breaks and page waits.
 * Keep its pages separate: text record 4 spans two dialogue windows. */
static void design_guide_prepare(void)
{
 unsigned page=0,row=0,n=0;
 memset(design_guide_text,0,sizeof design_guide_text);
 for(unsigned id=0;id<design_intro_pages && page<16;++id){
  const u8 *p=Text_Get(0x7e000000+id);if(!p)continue;
  for(unsigned guard=0;*p && guard<1024 && page<16;++guard){
   unsigned c=*p++;
   if(c==9 || c==10 || c==11){if(*p)++p;continue;}
   if(c==12 || c==15){if(row || n){++page;row=n=0;}continue;}
   if(c==13){if(row==1){++page;row=0;}else ++row;n=0;continue;}
   if(c>=32 && n<127)design_guide_text[page][row][n++]=(char)c;
  }
  if(page<16 && (row || n)){++page;row=n=0;}
 }
 unsigned used=0;
 for(unsigned i=0;i<page;++i){
  int ink=0;for(unsigned y=0;y<2;++y)for(unsigned j=0;design_guide_text[i][y][j];++j)
   if((u8)design_guide_text[i][y][j]>32)ink=1;
  if(ink){if(used!=i)memcpy(design_guide_text[used],design_guide_text[i],sizeof design_guide_text[used]);++used;}
 }
 design_guide_count=used?used:1;design_guide_page=0;
 design_guide_frame=design_open_frame+PORT_DESIGN_INTRO_DELAY+12;
 design_guide_exit=0;design_guide_forced=0;design_guide_spoken=0;
}
static unsigned design_guide_length(void)
{
 return (unsigned)(strlen(design_guide_text[design_guide_page][0])+strlen(design_guide_text[design_guide_page][1]));
}
static unsigned design_guide_visible(void)
{
 if(design_guide_forced)return design_guide_length();
 unsigned n=frame<design_guide_frame?0:(frame-design_guide_frame)/2;
 unsigned first=(unsigned)strlen(design_guide_text[design_guide_page][0]);
 if(n>first && design_guide_text[design_guide_page][1][0])--n; /* CR consumes a printer tick */
 unsigned length=design_guide_length();return n>length?length:n;
}
static int design_guide_busy(void)
{
 return design_intro && (frame<design_open_frame+PORT_DESIGN_INTRO_DELAY+12 || design_guide_exit);
}

static void design_open(void)
{
 port_diagnostic("Design Room: opening editor");
 port_map_editor_close();
 design_open_frame=frame;
 design_return_release=0;
 design_logged_draws=0;
 /* func_ov006_02352764 resets the tool preview to Infantry and Plain.
  * Palette index zero is Erase in the host UI, not the retail Infantry ID. */
 design_unit=1;
 design_brush=design_retail_brush=0;
 design_unit_mode=0;
 /* Request 0 posts a 30-frame wait, then the original short or long
  * welcome script. Keep the native Back shortcut to skip the guide. */
 design_intro_pages=design_introduction_seen()?1:6;
 design_intro=1;design_guide_prepare();
 /* DesignRoom_Init -> Ov006_ResetMapView(0) -> Ov006_NewMap.
  * Enter with a fresh 30x20 draft, regardless of the contents of slot 1.
  * Saved maps only influence the length of the welcome dialogue. */
 design_retail=DESIGN_NEW_SLOT;
 design_slot=0;
 design_reset_draft();
 if(load("bmap/003",design_tile_codes,sizeof(design_tile_codes),1)){
  design_status="Terrain table unavailable";
  design_invalid=1;
 }else{
  design_generate_map();
  design_retail_map=&design_retail_draft;
 }
 port_diagnostic("Design Room: draft ready (retail mode %u, intro %u)",
                 design_retail, design_intro);
}

static void design_finish_introduction(void)
{
 if(!design_guide_exit)design_guide_exit=frame;
}
static void design_guide_advance(void)
{
 if(design_guide_busy())return;
 if(design_guide_visible()<design_guide_length()){design_guide_forced=1;return;}
 if(design_guide_page+1<design_guide_count){++design_guide_page;design_guide_frame=frame;design_guide_forced=0;design_guide_spoken=0;}
 else design_finish_introduction();
}

static void design_save(void)
{
 if(design_invalid){design_status="Choose another slot";return;}
 if(design_retail && !design_retail_map)return;
 if(port_retail_save_enabled()){
  if(design_retail==DESIGN_NEW_SLOT &&
     port_retail_design_save(design_slot,design_retail_map)){
   design_dirty=0;
   design_status="Map saved to retail file";
  }else design_status="Could not save retail map";
  return;
 }
 char path[1024],temporary[1030];
 design_slot_path(path,sizeof(path),design_slot,design_retail);
 if(!*path){design_status="Design save path too long";return;}
 snprintf(temporary,sizeof(temporary),"%s.tmp",path);
 FILE *file=fopen(temporary,"wb");
 if(!file){design_status="Could not write map";return;}
 int ok;
 if(design_retail){
  ok=fwrite(design_retail_map,1,sizeof(*design_retail_map),file)==sizeof(*design_retail_map);
 }else{
  ok=fputs(design_magic,file)>=0 && fputc(DESIGN_WIDTH,file)!=EOF &&
  fputc(DESIGN_HEIGHT,file)!=EOF &&
  fwrite(design_tiles,1,sizeof(design_tiles),file)==sizeof(design_tiles) &&
  fwrite(design_roster,1,sizeof(design_roster),file)==sizeof(design_roster);
 }
 if(fflush(file))ok=0;
 if(fclose(file))ok=0;
 if(ok && rename(temporary,path)){
#ifdef _WIN32
  char backup[1030];
  snprintf(backup,sizeof(backup),"%s.bak",path);
  /* Windows rename requires an unoccupied destination. */
  ok=rename(path,backup)==0;
  if(ok){
   ok=rename(temporary,path)==0;
   if(ok)remove(backup);
   else rename(backup,path);
  }
#else
  ok=0;
#endif
 }
 if(ok){
  design_dirty=0;
  char backup[1030];
  snprintf(backup,sizeof(backup),"%s.bak",path);
  remove(backup);
  design_status="Map saved";
 }else{
  remove(temporary);
  design_status="Could not save map";
 }
}

/* Ov006_PlaceUnitAtCursor uses the unmodified movement chart. Weather and
 * the current battle's CO bonuses do not affect placement in Design Room. */
static int design_unit_fits(unsigned terrain,unsigned unit)
{
 if(!unit)return 1;
 const s8 (*movement)[32]=(const s8 (*)[32])
  gCoTable[0].blocks[0].movementCost[MOVE_CHART_DEFAULT];
 return movement[Ov000_gUnitStats[unit].moveType][MAP_TILE_TERRAIN(terrain)]!=-1;
}

static unsigned design_count_units(unsigned army)
{
 unsigned count=0;
 for(unsigned y=0;y<DESIGN_HEIGHT;++y)
  for(unsigned x=0;x<DESIGN_WIDTH;++x)
   if(design_roster[y][x] && (design_roster[y][x]>>DESIGN_OWNER_SHIFT)==army)++count;
 return count;
}

enum { DESIGN_PROPERTY_LIMIT=60 };
int Ov006_GetPropertyKind(int terrain);

static unsigned design_count_properties(void)
{
 unsigned count=0;
 for(unsigned y=0;y<DESIGN_HEIGHT;++y)
  for(unsigned x=0;x<DESIGN_WIDTH;++x)
   if(Ov006_GetPropertyKind(design_terrain[design_tiles[y][x]]))++count;
 return count;
}

/* Ov006_PlaceProperty checks the destination before moving an existing HQ. */
static int design_tile_can_be_placed(unsigned previous,unsigned next)
{
 return !Ov006_GetPropertyKind(next) || Ov006_GetPropertyKind(previous) ||
        design_count_properties()<DESIGN_PROPERTY_LIMIT;
}

static void design_relocate_hq(unsigned brush)
{
 for(unsigned y=0;y<DESIGN_HEIGHT;++y){
  for(unsigned x=0;x<DESIGN_WIDTH;++x){
   if((x!=design_x || y!=design_y) && design_tiles[y][x]==brush){
    design_tiles[y][x]=0; /* The source replaces the old HQ with plain. */
    return;
   }
  }
 }
}

/* The retail record keeps its authored cell codes, including terrain joins.
 * Property colours in those codes are translated back to player slots. */
static const char *design_retail_play_error(void)
{
 if(!design_retail_map)return "Load a retail map first";
 if(!port_retail_design_record_valid(design_retail_map))return "Invalid map dimensions, army or unit count";
 unsigned hqs[ARMY_SLOT_COUNT]={0},units[ARMY_SLOT_COUNT]={0};
 unsigned production[ARMY_SLOT_COUNT]={0};
 unsigned cells=design_retail_map->width*design_retail_map->height,sites=0;
 extern s8 Ov000_gUrbanTerrain[];
 for(unsigned cell=0;cell<cells;++cell){
  unsigned tile=design_retail_terrain(design_retail_map->tileCodes[cell]);
  unsigned owner=MAP_TILE_OWNER(tile),terrain=MAP_TILE_TERRAIN(tile);
  if(owner>design_retail_map->playerCount)return "Property belongs to an inactive army";
  if((Ov000_gUrbanTerrain[terrain] || terrain==TERRAIN_SILO || terrain==TERRAIN_PIPE_SEAM) &&
     ++sites>=MAP_SITE_COUNT)
   return "Too many map sites";
  unsigned unit=design_retail_map->units[cell];
  if(unit){
   if(!design_unit_fits(tile,unit&DESIGN_UNIT_MASK))return "Move units off invalid terrain";
   ++units[(unit>>DESIGN_OWNER_SHIFT)+1];
  }
  if(terrain==TERRAIN_HQ)++hqs[owner];
  if(terrain==TERRAIN_BASE || terrain==TERRAIN_AIRPORT || terrain==TERRAIN_PORT)
   ++production[owner];
 }
 for(unsigned player=1;player<=design_retail_map->playerCount;++player)
  if(hqs[player]>1 || (!units[player] && (!hqs[player] || !production[player])))
   return "Each army needs units or HQ and production";
 return NULL;
}

static const char *design_play_error(void)
{
 if(design_retail)return design_retail_play_error();
 unsigned units[2]={0,0}, headquarters[2]={0,0}, production[2]={0,0};
 if(design_invalid)return design_status;
 if(design_count_properties()>DESIGN_PROPERTY_LIMIT)return "Limit is 60 properties";
 for(unsigned y=0;y<DESIGN_HEIGHT;++y){
  for(unsigned x=0;x<DESIGN_WIDTH;++x){
   unsigned tile=design_terrain[design_tiles[y][x]];
   unsigned owner=MAP_TILE_OWNER(tile);
   unsigned terrain=MAP_TILE_TERRAIN(tile);
   if(owner){
    if(terrain==TERRAIN_HQ)++headquarters[owner-1];
    if(terrain==TERRAIN_BASE || terrain==TERRAIN_AIRPORT || terrain==TERRAIN_PORT)
     ++production[owner-1];
   }
   unsigned placement=design_roster[y][x];
   if(!placement)continue;
   if(!design_unit_fits(design_terrain[design_tiles[y][x]],placement&DESIGN_UNIT_MASK))return "Move units off invalid terrain";
   ++units[placement>>DESIGN_OWNER_SHIFT];
  }
 }
 /* Local drafts allow either an HQ-based setup or predeployed armies. */
 if(headquarters[0] || headquarters[1]){
  for(unsigned army=0;army<2;++army){
   if(headquarters[army]!=1 || (!units[army] && !production[army]))return "Both armies need HQ and units or production";
  }
 }else if(!units[0] || !units[1])return "Place units for both players";
 if(units[0]>DESIGN_ARMY_UNIT_LIMIT || units[1]>DESIGN_ARMY_UNIT_LIMIT)return "Limit is 50 units per player";
 return NULL;
}

static int design_can_play(void)
{
 const char *error=design_play_error();
 if(error)design_status=error;
 return error==NULL;
}

static int design_prepare_retail_battle(void)
{
 u8 tiles[ARRAY_COUNT(design_retail_draft.tileCodes)];
 unsigned width=design_retail_map->width,height=design_retail_map->height;
 unsigned players=design_retail_map->playerCount;
 for(unsigned cell=0;cell<width*height;++cell)
  tiles[cell]=(u8)design_retail_terrain(design_retail_map->tileCodes[cell]);
 if(!port_battle_apply_design_cells(design_retail_map->tileCodes,tiles,width,height))
  return -1;
 MAP_STATE->unk_1c4->playerCount=players;
 for(unsigned player=1;player<ARMY_SLOT_COUNT;++player){
  MAP_STATE->team[player]=(u8)player;
  int active=player<=players;
  /* Native field graphics load texture banks for all four slots. */
  MAP_STATE->army[player]=active?design_retail_map->armyColours[player]:player;
  MAP_STATE->slotControllers[player]=active?PLAYER_CONTROLLER_HUMAN:PLAYER_CONTROLLER_NONE;
 }
 memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(*MAP_STATE->units));
 port_battle_no_co_init();
 MapUnit *Unit_Create(int,int,int);
 for(unsigned y=0;y<height;++y){
  for(unsigned x=0;x<width;++x){
   unsigned unit=design_retail_map->units[y*width+x];
   if(!unit)continue;
   MAP_STATE->currentPlayer=(unit>>DESIGN_OWNER_SHIFT)+1;
   if(!Unit_Create(x,y,unit&DESIGN_UNIT_MASK))return -1;
  }
 }
 MAP_STATE->currentPlayer=1;
 MAP_STATE->currentUnitBase=0;
 void Map_RebuildUnitTiles(void);
 Map_RebuildUnitTiles();
 return 0;
}

/* The native battle uses the current draft, including unsaved edits. */
int port_front_prepare_design_battle(void)
{
 static const unsigned template_map=1;
 if(!design_can_play() || port_battle_prepare(template_map))return -1;
 MAP_STATE->gameMode=GAME_MODE_VERSUS;
 if(design_retail)return design_prepare_retail_battle();
 void Map_RebuildUnitTiles(void);
 MapUnit *Unit_Create(int,int,int);
 if(!port_battle_apply_design_terrain((const u8 *)design_tiles,design_terrain,DESIGN_BRUSHES,
                                     DESIGN_WIDTH,DESIGN_HEIGHT))return -1;
 MAP_STATE->slotControllers[1]=PLAYER_CONTROLLER_HUMAN;
 MAP_STATE->slotControllers[2]=PLAYER_CONTROLLER_HUMAN;
 port_battle_no_co_init();
 for(unsigned y=0;y<DESIGN_HEIGHT;++y){
  for(unsigned x=0;x<DESIGN_WIDTH;++x){
   unsigned placement=design_roster[y][x];
   if(!placement)continue;
   MAP_STATE->currentPlayer=(placement>>DESIGN_OWNER_SHIFT)+1;
   if(!Unit_Create(x,y,placement&DESIGN_UNIT_MASK))return -1;
  }
 }
 MAP_STATE->currentPlayer=1;
 MAP_STATE->currentUnitBase=0;
 Map_RebuildUnitTiles();
 return 0;
}

int port_front_design_intro_active(void){return screen==PORT_FRONT_DESIGN && design_intro!=0;}
/* UI diagnostics and deterministic replay: no mutation of the editor. */
int port_front_design_transition_active(void){return screen==PORT_FRONT_DESIGN && (design_transition ||
 design_guide_busy() || (design_panel==DESIGN_PANEL_CONFIRM && !design_confirm_ready()) ||
 (design_panel==DESIGN_PANEL_NAME && frame-design_name_frame<32));}
unsigned port_front_design_panel(void){return (unsigned)design_panel;}
unsigned port_front_design_selection(void){return design_panel_selection;}
const DesignMapRecord *port_front_design_draft(void){return screen==PORT_FRONT_DESIGN?design_retail_map:NULL;}

void port_front_return_to_design(void)
{
 screen=PORT_FRONT_DESIGN;
 design_panel=DESIGN_PANEL_NONE;design_transition=0;design_stroke_active=0;
 design_return_release=1;design_leave=0;design_toolbar_frame=frame;
 design_status=design_dirty?"Unsaved changes":"Returned from test battle";
}
void port_front_design_launch_failed(void)
{
 port_front_return_to_design();
 design_status="Could not start the test battle";
}

static void design_retail_place_unit(void)
{
 unsigned cell=design_retail_cell(design_x,design_y);
 unsigned unit=design_pointer_tool==DESIGN_ERASE_UNIT?0:design_selected_unit(design_unit);
 unsigned previous=design_retail_map->units[cell];
 unsigned next=unit?unit|(design_army<<DESIGN_OWNER_SHIFT):0;
 if(next==previous)return;
 unsigned terrain=design_retail_terrain(design_retail_map->tileCodes[cell]);
 if(!design_unit_fits(terrain,unit)){
  design_status="Unit cannot stand on this tile";
  return;
 }
 if(unit && (!previous || previous>>DESIGN_OWNER_SHIFT!=design_army)){
  unsigned count=0,cells=design_retail_map->width*design_retail_map->height;
  for(unsigned index=0;index<cells;++index){
   unsigned placed=design_retail_map->units[index];
   if(placed && placed>>DESIGN_OWNER_SHIFT==design_army)++count;
  }
  if(count>=DESIGN_ARMY_UNIT_LIMIT){
   design_status="Limit is 50 units per player";
   return;
  }
 }
 design_retail_map->units[cell]=(u8)next;
 design_dirty=1;
 design_status="Unsaved changes";
}

/* Order from data_ov006_0236a7a0. One property page per owner, including
 * neutral; HQ is only selectable for an active army. Legacy brush IDs stay stable. */
static const struct { unsigned terrain; int owned; } design_retail_brushes[]={
 {TERRAIN_PLAIN,0},{TERRAIN_ROAD,0},{TERRAIN_WOOD,0},{TERRAIN_MOUNTAIN,0},
 {TERRAIN_PIPE,0},{TERRAIN_PIPE_SEAM,0},{TERRAIN_RIVER,0},{TERRAIN_SEA,0},
 {TERRAIN_SHOAL,0},{TERRAIN_REEF,0},{TERRAIN_BRIDGE,0},{TERRAIN_SILO,0},
 {TERRAIN_HQ,1},{TERRAIN_CITY,1},{TERRAIN_BASE,1},{TERRAIN_AIRPORT,1},
 {TERRAIN_PORT,1},{TERRAIN_COM_TOWER,1}
};
static unsigned design_brush_tile(unsigned index)
{
 if(!design_retail)return design_terrain[index];
 return MAP_TILE(design_retail_brushes[index].terrain,
                 design_retail_brushes[index].owned?design_terrain_owner:0);
}

static unsigned design_find_retail_code(unsigned tile)
{
 /* The first table entry for sea is a coastline variant. Use the base
  * cell as the fallback when no more specific neighbour shape fits. */
 if(tile==TERRAIN_SEA)return PORT_DESIGN_SEA_CELL;
 if(tile==TERRAIN_WOOD)return 135;
 if(tile==TERRAIN_ROAD)return 97;
 for(unsigned code=0;code<MAP_TILE_CODE_COUNT;++code)
  if(design_tile_codes[code]==tile)return code;
 return MAP_TILE_CODE_COUNT;
}

static void design_retail_paint(void)
{
 extern s8 Ov000_gUrbanTerrain[];
 unsigned cell=design_retail_cell(design_x,design_y);
 unsigned terrain=design_retail_brushes[design_retail_brush].terrain;
 unsigned tile=design_brush_tile(design_retail_brush);
 if(terrain==TERRAIN_HQ && !MAP_TILE_OWNER(tile)){design_status="Select an army for HQ";return;}
 unsigned previous=design_tile_codes[design_retail_map->tileCodes[cell]];
 if(tile==previous && !(terrain==TERRAIN_SEA && port_design_is_river_mouth(design_retail_map->tileCodes[cell])))return;
 unsigned code=design_find_retail_code(tile);
 /* Connected terrain uses explicit retail cell codes or a checked shape.
  * Refuse unsupported placements rather than store a mismatched terrain. */
 if(terrain==TERRAIN_PIPE_SEAM || terrain==TERRAIN_BRIDGE || terrain==TERRAIN_PIPE || terrain==TERRAIN_RIVER){
  int shape=port_design_connected_cell(design_retail_map->tileCodes,design_tile_codes,
     design_retail_map->width,design_retail_map->height,design_x,design_y,terrain);
  if(shape<0){design_status="No matching terrain shape here";return;}
  code=(unsigned)shape;
 }
 if(terrain==TERRAIN_REEF && previous!=TERRAIN_SEA){design_status="Reef requires sea";return;}
 if(code>=MAP_TILE_CODE_COUNT || design_tile_codes[code]!=tile){
  design_status="Terrain has no cell code";
  return;
 }
 unsigned cells=design_retail_map->width*design_retail_map->height;
 unsigned old_hq=cells,properties=0;
 for(unsigned index=0;index<cells;++index){
  unsigned existing=design_tile_codes[design_retail_map->tileCodes[index]];
  if(Ov006_GetPropertyKind(existing))++properties;
  if(terrain==TERRAIN_HQ && existing==tile)old_hq=index;
 }
 if(!Ov006_GetPropertyKind(previous) && Ov006_GetPropertyKind(tile) &&
    properties>=DESIGN_PROPERTY_LIMIT){
  design_status="Limit is 60 properties";
  return;
 }
 /* Work on a copy so a rejected shoreline/shape edit never destroys
  * a property or unit in the original draft. */
 DesignMapRecord before=*design_retail_map;
 if(old_hq<cells){
  unsigned plain=design_find_retail_code(TERRAIN_PLAIN);
  if(plain==MAP_TILE_CODE_COUNT)return;
  design_retail_map->tileCodes[old_hq]=(u16)plain;
  if(!design_unit_fits(TERRAIN_PLAIN,design_retail_map->units[old_hq]&DESIGN_UNIT_MASK))
   design_retail_map->units[old_hq]=0;
 }
 design_retail_map->tileCodes[cell]=(u16)code;
 port_design_refit_connections(design_retail_map->tileCodes,design_tile_codes,design_retail_map->width,design_retail_map->height,design_x,design_y);
 u16 connected_cells[ARRAY_COUNT(design_retail_draft.tileCodes)];
 memcpy(connected_cells,design_retail_map->tileCodes,sizeof connected_cells);
 if(design_retail==DESIGN_NEW_SLOT)design_refit_generated_draft(design_retail_map);
 else {
  u8 types[ARRAY_COUNT(design_retail_draft.tileCodes)];
  for(unsigned i=0;i<cells;++i){unsigned c=design_retail_map->tileCodes[i];types[i]=port_design_is_river_mouth(c)?TERRAIN_RIVER:design_tile_codes[c];}
  port_design_refit_draft(design_retail_map->tileCodes,types,design_retail_map->width,design_retail_map->height);
 }
 /* Keep the connected-river/pipe propagation, but avoid applying the
  * generic road/coast refit to unrelated cells of imported maps. */
 if(design_retail!=DESIGN_NEW_SLOT)for(unsigned i=0;i<cells;++i){
  int dx=(int)(i%design_retail_map->width)-(int)design_x;
  int dy=(int)(i/design_retail_map->width)-(int)design_y;
  if((dx < -1 || dx > 1 || dy < -1 || dy > 1) && i!=old_hq)
   design_retail_map->tileCodes[i]=connected_cells[i];
 }
 if(design_tile_codes[design_retail_map->tileCodes[cell]]!=tile){
  *design_retail_map=before;design_status="No matching terrain shape here";return;
 }
 for(unsigned i=0;i<cells;++i)
  if(design_retail_map->tileCodes[i]!=before.tileCodes[i] &&
     !design_unit_fits(design_tile_codes[design_retail_map->tileCodes[i]],design_retail_map->units[i]&DESIGN_UNIT_MASK))
   design_retail_map->units[i]=0;

 unsigned counts[ARMY_COLOUR_COUNT]={0},total=0,largest=0;
 for(unsigned index=0;index<cells;++index){
  unsigned updated=design_tile_codes[design_retail_map->tileCodes[index]];
  unsigned owner=MAP_TILE_OWNER(updated);
  if(owner<ARMY_COLOUR_COUNT && Ov000_gUrbanTerrain[MAP_TILE_TERRAIN(updated)]){
   ++total;
   if(++counts[owner]>largest)largest=counts[owner];
  }
 }
 design_retail_map->propertyCount=(u8)total;
 design_retail_map->unk_4ca=(u8)(largest+1);
 design_dirty=1;
 design_status="Unsaved changes";
}

/* On DS the brush applies each frame while A is held. Apply on cursor
 * repeats too, without reprocessing a tile when the cursor stays put. */
static int design_apply_held(u16 pressed,u16 repeat)
{
 const u16 direction=PAD_KEY_UP|PAD_KEY_DOWN|PAD_KEY_LEFT|PAD_KEY_RIGHT;
 return (pressed&PAD_BUTTON_A) ||
        ((gKeypad->held&PAD_BUTTON_A) && (repeat&direction));
}

static void design_apply_legacy_brush(void)
{
 if(design_invalid)return;
 u8 *tile=&design_tiles[design_y][design_x];
 u8 *unit=&design_roster[design_y][design_x];
 unsigned next_tile=design_unit_mode?*tile:design_brush;
 unsigned selected=design_pointer_tool==DESIGN_ERASE_UNIT?0:design_selected_unit(design_unit);
 unsigned code=selected?selected|(design_army<<DESIGN_OWNER_SHIFT):0;
 unsigned next_unit=design_unit_mode?code:*unit;
 if(!design_unit_fits(design_terrain[next_tile],next_unit&DESIGN_UNIT_MASK)){
  if(design_unit_mode){
   design_status="Unit cannot stand on this tile";
   return;
  }
  /* Ov006_RemoveUnitOnImpassableTile clears stranded units after a terrain edit. */
  next_unit=0;
 }
 if(design_unit_mode && next_unit && (!*unit || (*unit>>DESIGN_OWNER_SHIFT)!=design_army) &&
    design_count_units(design_army)>=DESIGN_ARMY_UNIT_LIMIT){
  design_status="Limit is 50 units per player";
  return;
 }
 if(*tile!=next_tile && !design_tile_can_be_placed(design_terrain[*tile],design_terrain[next_tile])){
  design_status="Limit is 60 properties";
  return;
 }
 if(*tile!=next_tile && MAP_TILE_TERRAIN(design_terrain[next_tile])==TERRAIN_HQ)
  design_relocate_hq(next_tile);
 if(*tile!=next_tile || *unit!=next_unit){
  *tile=(u8)next_tile;
  *unit=(u8)next_unit;
  design_dirty=1;
  design_status="Unsaved changes";
 }
}

static unsigned design_width(void);
static unsigned design_height(void);
static unsigned design_terrain_at(unsigned x,unsigned y);
static unsigned design_unit_at(unsigned x,unsigned y);
#include "frontend_design_tools.inc.c"

static int design_retail_input(u16 pressed,u16 repeat)
{
 if(pressed&PAD_BUTTON_START){
  if(design_retail_map)design_retail_tool=(design_retail_tool+1)%DESIGN_TOOL_COUNT;
  design_pointer_tool=-1;
  return 0;
 }
 if(design_retail_tool==DESIGN_BROWSE && (pressed&(PAD_BUTTON_L|PAD_BUTTON_R|PAD_BUTTON_Y))){
  if(design_dirty)design_status="Save before switching slots";
  else{
   unsigned delta=(pressed&PAD_BUTTON_L)?LINK_DESIGN_MAPS_PER_PLAYER-1:1;
   design_slot=(design_slot+delta)%LINK_DESIGN_MAPS_PER_PLAYER;
   design_load();
  }
 }
 if(!design_retail_map)return 0;
 if(repeat&PAD_KEY_LEFT && design_x)--design_x;
 if(repeat&PAD_KEY_RIGHT && design_x+1<design_retail_map->width)++design_x;
 if(repeat&PAD_KEY_UP && design_y)--design_y;
 if(repeat&PAD_KEY_DOWN && design_y+1<design_retail_map->height)++design_y;
 if(pressed&PAD_BUTTON_X)design_save();
 if(pressed&PAD_BUTTON_SELECT)return design_request_play();
 if(design_retail_tool==DESIGN_BROWSE)return 0;
 int units=design_retail_tool==DESIGN_EDIT_UNITS;
 unsigned *brush=units?&design_unit:&design_retail_brush;
 unsigned count=units?design_palette_count():ARRAY_COUNT(design_retail_brushes);
 if(*brush>=count)*brush=0;
 if(pressed&(PAD_BUTTON_L|PAD_BUTTON_R)){
  *brush=(*brush+((pressed&PAD_BUTTON_L)?count-1:1))%count;
  design_pointer_tool=units?DESIGN_PAINT_UNIT:DESIGN_PAINT_TERRAIN;
 }
 if(pressed&PAD_BUTTON_Y){
  if(units)design_army=(design_army+1)%design_retail_map->playerCount;
  else design_terrain_owner=(design_terrain_owner+1)%(design_retail_map->playerCount+1);
 }
 if(!units && !design_terrain_owner && design_retail_brush==12)design_retail_brush=13;
 if(design_apply_held(pressed,repeat))design_use_tool();
 return 0;
}

static int design_input(u16 pressed,u16 repeat)
{
 if(design_return_release){if(!gKeypad->held)design_return_release=0;return DESIGN_STAY;}
 if(design_transition || (design_panel==DESIGN_PANEL_NAME && frame-design_name_frame<32))return DESIGN_STAY;
 if(design_intro){
  if(design_guide_busy())return DESIGN_STAY;
  if(pressed&PAD_BUTTON_B)design_finish_introduction();
  else if(pressed&(PAD_BUTTON_A|PAD_BUTTON_START))design_guide_advance();
  return 0;
 }
 if(design_panel!=DESIGN_PANEL_NONE)return design_panel_keys(pressed,repeat);
 if(pressed&PAD_BUTTON_B){
  /* Ov006_UpdateMapEditor: B copies the tile/unit, never exits the editor. */
  if(design_retail_map){design_pick_cursor(design_retail_tool==DESIGN_EDIT_UNITS);return DESIGN_STAY;}
  if(!design_dirty || design_leave)return 1;
  design_leave=1;
  design_status="Press Back again to discard changes";
  return 0;
 }
 if(pressed || repeat)design_leave=0;
 const u16 slot_keys=PAD_BUTTON_L|PAD_BUTTON_R;
 if((gKeypad->held&slot_keys)==slot_keys){
  if(!(pressed&slot_keys) || port_retail_save_enabled())return 0;
  if(design_dirty)design_status="Save before switching slots";
  else{
   switch(design_retail){
    case DESIGN_NEW_SLOT: design_retail=DESIGN_IMPORTED_SLOT; break;
    case DESIGN_IMPORTED_SLOT: design_retail=DESIGN_LEGACY_SLOT; break;
    default: design_retail=DESIGN_NEW_SLOT; break;
   }
   design_slot=0;
   design_unit_mode=0;
   design_retail_tool=DESIGN_BROWSE;
   design_load();
  }
  return 0;
 }
 if(design_retail)return design_retail_input(pressed,repeat);
 if(repeat&PAD_KEY_LEFT && design_x) --design_x;
 if(repeat&PAD_KEY_RIGHT && design_x+1<DESIGN_WIDTH) ++design_x;
 if(repeat&PAD_KEY_UP && design_y) --design_y;
 if(repeat&PAD_KEY_DOWN && design_y+1<DESIGN_HEIGHT) ++design_y;
 if(pressed&PAD_BUTTON_START){
  design_unit_mode=!design_unit_mode;
  design_pointer_tool=-1;
 }
 if(pressed&PAD_BUTTON_SELECT)return design_request_play();
 unsigned *brush=design_unit_mode?&design_unit:&design_brush;
 unsigned brush_count=design_unit_mode?design_palette_count():DESIGN_BRUSHES;
 if(*brush>=brush_count)*brush=0;
 if(pressed&(PAD_BUTTON_L|PAD_BUTTON_R)){
  *brush=(*brush+((pressed&PAD_BUTTON_L)?brush_count-1:1))%brush_count;
  design_pointer_tool=design_unit_mode?DESIGN_PAINT_UNIT:DESIGN_PAINT_TERRAIN;
 }
 if(pressed&PAD_BUTTON_X)design_save();
 if(pressed&PAD_BUTTON_Y){
  if(design_unit_mode)design_army^=1;
  else if(design_dirty)design_status="Save before switching slots";
  else{
   design_slot=(design_slot+1)%DESIGN_SLOTS;
   design_load();
  }
 }
 if(design_apply_held(pressed,repeat) && !(pressed&PAD_BUTTON_START))design_use_tool();
 return 0;
}


#include "frontend_design_view.inc.c"

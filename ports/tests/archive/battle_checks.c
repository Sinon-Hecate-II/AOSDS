#include "task_runtime.h"
#include "event_state.h"
#include "battle_state.h"
#include "native_memory.h"
#include "game/player.h"
#include "game/unit_stats.h"
#include "game/co_data.h"
#include "host_input.h"
#include "map_view.h"
#include "camera_state.h"
#include "top_screen.h"
#include "cutscene.h"
#include "battle_actions.h"
#include "move_route.h"
#include "combat_state.h"
#include "turn_state.h"
#include "production.h"
#include "game/build_menu.h"
#include "game/map_unit_marks.h"
#include "map_animation.h"
#include "unit_animation_view.h"
#include "host_files.h"
extern u8 data_02147f40[],data_021480c0[],data_02143f38[],data_02143f3c[];
#include "game/Unk_022a7c5c.h"
#include "battle_menu.h"
#include "game/menu_button.h"
#include "game/terrain.h"
#include "game/rng.h"
void Rng_SetState(u32);
void port_feedback_cursor(uint32_t *,unsigned);
void Map_RebuildUnitTiles(void);
#include "game/range_map.h"
void port_movement_prepare(void);
void RangeMap_FillUnitMoves(MapUnit *);
static uint32_t pixels[256*192];
MapUnit *Unit_Create(int x,int y,int type);
void MapCursor_MoveByKeysFree(void);
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game/Unk_02088d04.h"
void MapBg_DrawTileRow(int,int,int,int);
void MapBg_DrawTileColumn(int,int,int,int);
static u16 ground[2048],overhang[2048],saved_ground[2048],saved_overhang[2048];
static PortTaskRuntime runtime;
static unsigned selected;
static void prepare(void) { port_battle_prepare(selected); }
#define CHECK(test) do { if(!(test)) { fprintf(stderr,"Battle preparation check failed: line %d\n",__LINE__); return 1; } } while(0)
static void presentation_dump(const char *name,const uint32_t *pixels){
 FILE *file=fopen(name,"wb");unsigned i;if(!file)return;
 fprintf(file,"P6\n256 192\n255\n");
 for(i=0;i<256*192;++i){unsigned char rgb[3]={pixels[i]>>16,pixels[i]>>8,pixels[i]};fwrite(rgb,1,3,file);}fclose(file);
}
#include "native_battle_art.h"
typedef FactoryPicture ReferencePicture;
#define reference_pictures factory_pictures
/* The established compositor resolves overlapping OBJ pieces first-entry-first. */
static int check_factory_picture(const uint32_t *actual,unsigned type){
 static u8 picture_tiles[4096],picture_palette[64];static uint32_t expected[256*192];static PortComposeWork work;
 PortBackground empty[4]={{0}};PortSprite parts[PORT_MAX_SPRITES];
 static const unsigned sizes[3][4][2]={{{8,8},{16,16},{32,32},{64,64}},{{16,8},{32,8},{32,16},{64,32}},{{8,16},{8,32},{16,32},{32,64}}};
 unsigned style=MAP_STATE->players[1].armyStyle-1,army=MAP_STATE->players[1].armyColour-1,i,px,py,compared=0;
 const ReferencePicture *picture=&reference_pictures[type][style];int left=1000,top=1000,right=-1000,bottom=-1000;
 const char *root=getenv("AWDS_FILES");char path[1024];FILE *file;u32 File_UnpackTo(void *,const char *);
 if(!root)root="extract/files";
 snprintf(path,sizeof(path),"/xinfo/%s",picture->image);port_file_register(picture_tiles,sizeof(picture_tiles));File_UnpackTo(picture_tiles,path);
 snprintf(path,sizeof(path),"%s/battle/%s",root,reference_pictures[type][army].palette);file=fopen(path,"rb");CHECK(file);
 CHECK(fread(picture_palette,1,64,file)==64);fclose(file);
 CHECK(picture->cells[0]<=PORT_MAX_SPRITES);
 for(i=0;i<picture->cells[0];++i){
  unsigned a=picture->cells[1+3*i],b=picture->cells[2+3*i],c=picture->cells[3+3*i],shape=a>>14,size=b>>14;
  int x=(int)(b&511),y=(int)(a&255),w,h;unsigned offset=(c&1023)*32;
  CHECK(shape<3 && offset<sizeof(picture_tiles));if(x>=256)x-=512;if(y>=128)y-=256;
  w=sizes[shape][size][0];h=sizes[shape][size][1];
  if(x<left)left=x;
  if(y<top)top=y;
  if(x+w>right)right=x+w;
  if(y+h>bottom)bottom=y+h;
  parts[i]=(PortSprite){picture_tiles+offset,picture_palette,sizeof(picture_tiles)-offset,64,x,y,w,h,w/8,4,(c>>12)&1,(b&0x1000)!=0,(b&0x2000)!=0,(c>>10)&3};
 }
 for(i=0;i<picture->cells[0];++i){parts[i].x+=130+(76-(right-left))/2-left;parts[i].y+=2+(68-(bottom-top))/2-top;}
 CHECK(port_compose(empty,parts,picture->cells[0],0,expected,&work)==0);
 for(py=2;py<72;++py)for(px=129;px<202;++px)if(work.objects[py*256+px]){
  uint32_t want=expected[py*256+px],got=actual[py*256+px];unsigned shift;
  for(shift=0;shift<24;shift+=8)CHECK(abs((int)((want>>shift)&255)-(int)((got>>shift)&255))<=1);
  ++compared;
 }
 CHECK(compared>0 && !runtime.failed);return 0;
}
static int check_mountain_ground(void){
 static uint32_t plain[256*192],mountain[256*192];
 unsigned at=MAP_STATE->mapTiles->rowStart[10],old_tile=MAP_STATE->mapTiles->tiles[at],old_cell=MAP_STATE->mapTiles->mapCells[at],px,py,samples=0;
 int cx,bottom,width=(int)(16.0f/(1.24f-176.0f/1000.0f)+.5f),height=(int)(32.0f/(1.24f-176.0f/1000.0f)+.5f);
 MAP_STATE->mapTiles->tiles[at]=TERRAIN_PLAIN;MAP_STATE->mapTiles->mapCells[at]=0;
 CHECK(port_map_camera_draw(0,plain)==0);
 MAP_STATE->mapTiles->tiles[at]=TERRAIN_MOUNTAIN;MAP_STATE->mapTiles->mapCells[at]=32;
 CHECK(port_map_camera_draw(0,mountain)==0);port_map_camera_point(8,176,&cx,&bottom);
 for(py=0;py<192;++py)for(px=0;px<256;++px){
  float screen_y=py+10.0f,v=screen_y*1.24f/(.88f+screen_y/1000.0f),d=1.24f-v/1000.0f;
  int wx=(int)(128+((float)px-128)*d),wy=(int)v;
  if(wx>=0 && wx<16 && wy>=160 && wy<176 && !((int)px>=cx-width/2 && (int)px<cx-width/2+width && (int)py>=bottom-height && (int)py<bottom)){
   CHECK(mountain[py*256+px]==plain[py*256+px]);++samples;
  }
 }
 MAP_STATE->mapTiles->tiles[at]=(u8)old_tile;MAP_STATE->mapTiles->mapCells[at]=(u16)old_cell;
 CHECK(samples>0);return 0;
}
static unsigned menu_rows(void){unsigned n=0;while(n<MENU_BUTTON_COUNT && gMenuButtons[n].active)++n;return n;}
int main(void) {
 unsigned x,y;
 for(selected=1;selected<=3;++selected) {
  port_task_init(&runtime); port_event_prepare();
  CHECK(port_task_start(&runtime,prepare)==0 && !runtime.failed);
  CHECK(MAP_STATE->gameMode==GAME_MODE_VERSUS);
  CHECK(MAP_STATE->slotControllers[1]==PLAYER_CONTROLLER_HUMAN);
  CHECK(MAP_STATE->slotControllers[2]==PLAYER_CONTROLLER_AI);
  CHECK(MAP_STATE->fundsPerProperty==1000 && MAP_STATE->dayLimit==0);
  CHECK(MAP_STATE->unk_1c4->mapWidth==16 && MAP_STATE->unk_1c4->mapHeight==15);
  CHECK(MAP_STATE->unk_1c4->playerCount==2);
  for(y=0;y<15;++y) {
   CHECK(MAP_STATE->mapTiles->rowStart[y]==y*16);
   for(x=0;x<16;++x) {
    unsigned at=y*16+x;
    CHECK(MAP_STATE->mapTiles->tiles[at]==MAP_STATE->tileCodeTerrain[MAP_STATE->mapTiles->mapCells[at]]);
   }
  }
  printf("PASS: original map %u loaded into native world: %ux%u, %s\n",selected,
   MAP_STATE->unk_1c4->mapWidth,MAP_STATE->unk_1c4->mapHeight,(char *)MAP_STATE->unk_1c4);
  port_battle_no_co_init();
  CHECK(port_map_view_init()==0);
  {
   static u8 expected_terrain[0x3180],expected_units[0x4400];
   const unsigned terrain_order[]={0,1,2,3,2,1},unit_order[]={0,1,2,1};
   unsigned frame;
   CHECK(data_022a7c5c->anim2Frames[0]!=NULL);
   memcpy(expected_terrain,data_022a7c5c->animFrames[0],sizeof(expected_terrain));
   memcpy(expected_units,data_022a7c5c->anim2Frames[0],sizeof(expected_units));
   for(frame=0;frame<720;++frame) {
    unsigned phase=frame%72;
    if(phase>=1 && (phase-1)%3==0) {
     unsigned step=(phase-1)/3,part=step%4;
     memcpy(expected_terrain+part*0xc00,data_022a7c5c->animFrames[terrain_order[step/4]]+part*0xc00,part==3?0xd80:0xc00);
    }
    phase=frame%60;
    if(phase%3==0) {
     unsigned step=phase/3,part=step%5;
     memcpy(expected_units+part*0x1000,data_022a7c5c->anim2Frames[unit_order[step/5]]+part*0x1000,part==4?0x400:0x1000);
    }
    port_map_animation_tick(frame);
    CHECK(memcmp(expected_terrain,port_map_animation_terrain(),sizeof(expected_terrain))==0);
    CHECK(memcmp(expected_units,port_map_animation_units(),sizeof(expected_units))==0);
    {
     u8 cycle_palette[512]={0};
     unsigned bright=(frame%64)<48;
     const u8 *first=bright?data_021480c0:data_02147f40;
     const u8 *second=bright?data_02143f3c:data_02143f38;
     CHECK(port_map_animation_palette(cycle_palette,sizeof(cycle_palette))==0);
     CHECK(memcmp(cycle_palette+314,first+26,2)==0);
     CHECK(memcmp(cycle_palette+346,first+26,2)==0);
     CHECK(memcmp(cycle_palette+126,second,2)==0);
    }
   }
  }

  CHECK(check_mountain_ground()==0);
  {
   unsigned type,style,direction,tick;uint32_t first_move[256*192];
   for(type=1;type<UNIT_TYPE_COUNT;++type)for(style=1;style<=5;++style)for(direction=0;direction<4;++direction){
    memset(pixels,0,sizeof(pixels));
    CHECK(!port_map_moving_draw(pixels,type,style,direction,128,100,0));
    memcpy(first_move,pixels,sizeof(pixels));
    for(tick=1;tick<=24;++tick)CHECK(!port_map_moving_draw(pixels,type,style,direction,128,100,tick));
   }
   memset(pixels,0,sizeof(pixels));CHECK(!port_map_moving_draw(pixels,UNIT_INFANTRY,1,0,128,100,0));memcpy(first_move,pixels,sizeof(pixels));
   memset(pixels,0,sizeof(pixels));CHECK(!port_map_moving_draw(pixels,UNIT_INFANTRY,1,1,128,100,0));CHECK(memcmp(first_move,pixels,sizeof(pixels)));
   presentation_dump("build/native/moving-right.ppm",pixels);
   memcpy(first_move,pixels,sizeof(pixels));memset(pixels,0,sizeof(pixels));
   {unsigned changed=0;for(tick=1;tick<32;++tick){memset(pixels,0,sizeof(pixels));CHECK(!port_map_moving_draw(pixels,UNIT_INFANTRY,1,1,128,100,tick));changed|=memcmp(first_move,pixels,sizeof(pixels))!=0;}CHECK(changed);}
  }
  CHECK(port_map_view_draw(0,0,pixels)==0);
  data_027c0280->layer3Map=ground;
  data_027c0280->layer2Map=overhang;
  memset(ground,0,sizeof(ground)); memset(overhang,0,sizeof(overhang));
  memset(MAP_STATE->mapTiles->unk_2338,1,sizeof(MAP_STATE->mapTiles->unk_2338));
  for(y=0;y<13;++y) MapBg_DrawTileRow(0,y,0,y);
  memcpy(saved_ground,ground,sizeof(ground)); memcpy(saved_overhang,overhang,sizeof(overhang));
  memset(ground,0,sizeof(ground)); memset(overhang,0,sizeof(overhang));
  for(x=0;x<17;++x) MapBg_DrawTileColumn(x,0,x,0);
  CHECK(memcmp(ground,saved_ground,sizeof(ground))==0);
  CHECK(memcmp(overhang,saved_overhang,sizeof(overhang))==0);
  {
   MapUnit *unit;
   unsigned frame;
   MAP_STATE->currentPlayer=1;
   unit=Unit_Create(2,2,UNIT_INFANTRY);
   {
    static uint32_t still[256*192];unsigned f,different=0;
    static PortComposeWork animation_work;
    static u16 badge_map[2048];
    PortBackground empty[4]={{0}};
    PortSprite sprites[PORT_MAX_SPRITES];
    MapUnit saved_unit=*unit;
    Map_RebuildUnitTiles();
    for(f=0;f<=57;++f) {
     int count;
     port_map_animation_tick(f);CHECK(port_map_view_draw(0,0,pixels)==0);
     memset(badge_map,0,sizeof(badge_map));
     count=port_unit_animation_sprites(0,0,badge_map,sprites);CHECK(count==1);
     CHECK(sprites[0].width==16 && sprites[0].height==16 && sprites[0].x==32 && sprites[0].y==32);
     CHECK(port_compose(empty,sprites,(size_t)count,0xff000000,pixels,&animation_work)==0);
     CHECK(memcmp(unit,&saved_unit,sizeof(saved_unit))==0);
     if(f==12 || f==27 || f==42){
      static uint32_t legacy[256*192],camera[256*192];MapUnit original=*unit;unsigned kind,waited,px,py;int cx,bottom;
      for(kind=0;kind<2;++kind)for(waited=0;waited<2;++waited){
       PortSprite icon;
       unit->type=kind?UNIT_TANK:UNIT_INFANTRY;unit->fuel=Ov000_gUnitStats[unit->type].fuel;unit->ammo=Ov000_gUnitStats[unit->type].ammo;
       unit->flags=(original.flags&~MAP_UNIT_WAITED)|(waited?MAP_UNIT_WAITED:0);
       memset(badge_map,0,sizeof(badge_map));
       CHECK(port_unit_animation_sprites(0,0,badge_map,sprites)==1);icon=sprites[0];icon.x=icon.y=0;
       CHECK(port_compose(empty,&icon,1,0xff123456,legacy,&animation_work)==0);
       CHECK(port_map_camera_draw(0,camera)==0);
       port_map_camera_point(unit->x*16+8,unit->y*16+16,&cx,&bottom);
       {static uint32_t without[256*192];unsigned changed=0;u16 flags=unit->flags;unit->flags|=MAP_UNIT_LOCKED;CHECK(!port_map_camera_draw(0,without));unit->flags=flags;
        for(py=0;py<192;++py)for(px=0;px<256;++px)if(camera[py*256+px]!=without[py*256+px]){unsigned found=0;
         {extern const u16 gArmyPalettes[][16];for(unsigned ink=1;ink<16;++ink){unsigned c=gArmyPalettes[MAP_STATE->players[1].armyColour+(waited?4:-1)][ink],r=c&31,g=c>>5&31,b=c>>10&31;u32 rgb=0xff000000|(((r<<3)|(r>>2))<<16)|(((g<<3)|(g>>2))<<8)|((b<<3)|(b>>2));if(rgb==camera[py*256+px]){found=1;break;}}}
         CHECK(found);++changed;
        }CHECK(changed>0 && cx>=0 && cx<256 && bottom>=0 && bottom<192);
       }
      }
      *unit=original;
     }
     if(f==12) memcpy(still,pixels,sizeof(still));
     if(f==27 || f==42) different+=(memcmp(still,pixels,sizeof(still))!=0);
    }
    CHECK(different==2);
   }
   CHECK(unit && unit->x==2 && unit->y==2 && unit->hp==100 && unit->fuel==99);
   CHECK(MAP_STATE->players[1].unitCount==1 && MAP_STATE->players[1].unitsBuilt[UNIT_INFANTRY]==1);
   {
    unsigned at, reachable=0;
    port_movement_prepare();
    MAP_STATE->coEffectsOn=0;
    MAP_STATE->unk_1e=1;
    MAP_STATE->players[1].team=0;
    MAP_STATE->players[2].team=1;
    RangeMap_SetBuffer(MAP_STATE->mapTiles->rangeMapTiles);
    RangeMap_FillUnitMoves(unit);
    CHECK(MAP_STATE->rangeMap[2][2]==0);
    for(at=0;at<240;++at) if(MAP_STATE->mapTiles->rangeMapTiles[at]>=0) {
     CHECK(MAP_STATE->mapTiles->rangeMapTiles[at]<=3); ++reachable;
    }
    CHECK(reachable>1);
   }
   {
    unsigned destination=240,at,old_fuel=unit->fuel;
    port_battle_no_co_init();
    CHECK(port_battle_select(2,2));
    CHECK(!port_battle_move(99,99));
    for(at=0;at<240;++at) if(MAP_STATE->mapTiles->rangeMapTiles[at]==1 && !MAP_STATE->mapTiles->unitAt[at]) { destination=at; break; }
    CHECK(destination<240);
    unit->captureProgress=10;
    CHECK(port_battle_move(destination%16,destination/16));
    CHECK(unit->x==destination%16 && unit->y==destination/16);
    CHECK(unit->fuel==old_fuel-1 && unit->captureProgress==0);
    CHECK(unit->flags&MAP_UNIT_WAITED);
    CHECK(MAP_STATE->mapTiles->unitAt[2+2*16]==0);
    CHECK(MAP_STATE->mapTiles->unitAt[destination]==1);
    CHECK(!port_battle_select(unit->x,unit->y));
   }
   port_input_init();
   MAP_STATE->cursorX=0; MAP_STATE->cursorY=0;
   port_input_update(PAD_KEY_RIGHT); MapCursor_MoveByKeysFree();
   CHECK(MAP_STATE->cursorX==1 && MAP_STATE->cursorY==0);
   for(frame=0;frame<100;++frame) { port_input_update(PAD_KEY_RIGHT); MapCursor_MoveByKeysFree(); }
   CHECK(MAP_STATE->cursorX==15);
   port_input_update(0); port_input_update(PAD_KEY_DOWN); MapCursor_MoveByKeysFree();
   CHECK(MAP_STATE->cursorY==1);
   port_input_update(PAD_KEY_LEFT|PAD_KEY_RIGHT); MapCursor_MoveByKeysFree();
   CHECK(MAP_STATE->cursorX==15);
  }
  {
   MapUnit *a,*b;
   unsigned slot_a,slot_b;
   MAP_STATE->currentPlayer=1;
   a=Unit_Create(4,4,UNIT_INFANTRY);
   MAP_STATE->currentPlayer=2;
   b=Unit_Create(5,4,UNIT_INFANTRY);
   MAP_STATE->currentPlayer=1;
   slot_a=(unsigned)(a-MAP_STATE->units);slot_b=(unsigned)(b-MAP_STATE->units);
   MAP_STATE->mapTiles->tiles[4+4*16]=TERRAIN_PLAIN;
   MAP_STATE->mapTiles->tiles[5+4*16]=TERRAIN_PLAIN;
   Rng_SetState(0);
   {
    PortCombatForecast forecast;unsigned repeat;u32 seed=gRngState;
    unsigned char *snapshot=malloc(sizeof(*MAP_STATE));CHECK(snapshot);
    memcpy(snapshot,MAP_STATE,sizeof(*MAP_STATE));
    for(repeat=0;repeat<16;++repeat){
     CHECK(port_combat_forecast_from(slot_a,slot_b,4,4,&forecast));
     CHECK(forecast.damage==49 && forecast.defender_hp==51);
     CHECK(gRngState==seed && !memcmp(snapshot,MAP_STATE,sizeof(*MAP_STATE)));
    }
    CHECK(!port_combat_forecast_from(slot_a,slot_a,4,4,&forecast));
    CHECK(!port_combat_forecast_from(slot_a,slot_b,99,99,&forecast));
    CHECK(gRngState==seed && !memcmp(snapshot,MAP_STATE,sizeof(*MAP_STATE)));
    free(snapshot);
   }
   CHECK(port_combat_attack(slot_a,slot_b));
   CHECK(a->hp==76 && b->hp==50);
   CHECK(a->flags&MAP_UNIT_WAITED);
   CHECK(!port_combat_attack(slot_a,slot_b));
   a->flags=0; b->hp=1;
   Rng_SetState(0);
   CHECK(port_combat_attack(slot_a,slot_b));
   CHECK(b->type==UNIT_NONE);
   CHECK(MAP_STATE->mapTiles->unitAt[5+4*16]==0);
   CHECK(MAP_STATE->players[2].unitCount==0);
  }
  {
   MapUnit *a,*b;
   unsigned ai,bi;
   u32 seed;
   MAP_STATE->currentPlayer=1;a=Unit_Create(7,4,UNIT_INFANTRY);
   MAP_STATE->currentPlayer=2;b=Unit_Create(8,5,UNIT_INFANTRY);
   MAP_STATE->currentPlayer=1;
   ai=(unsigned)(a-MAP_STATE->units);bi=(unsigned)(b-MAP_STATE->units);
   MAP_STATE->mapTiles->tiles[7+4*16]=TERRAIN_PLAIN;
   MAP_STATE->mapTiles->tiles[7+5*16]=TERRAIN_PLAIN;
   MAP_STATE->mapTiles->tiles[8+5*16]=TERRAIN_PLAIN;
   Map_RebuildUnitTiles();
   CHECK(port_battle_select(7,4));
   Rng_SetState(0);seed=gRngState;
   CHECK(!port_combat_attack_from(ai,bi,99,99));
   CHECK(gRngState==seed && a->x==7 && a->y==4 && a->fuel==99);
   {
    PortCombatForecast forecast;MapUnit before_a=*a,before_b=*b;
    CHECK(port_combat_forecast_from(ai,bi,7,5,&forecast));
    CHECK(forecast.damage==49 && forecast.x==7 && forecast.y==5);
    CHECK(gRngState==seed && !memcmp(a,&before_a,sizeof(*a)) && !memcmp(b,&before_b,sizeof(*b)));
   }
   {
    unsigned tick;float px,py;MapUnit before_a=*a,before_b=*b;
    MAP_STATE->cursorX=b->x;MAP_STATE->cursorY=b->y;
    port_input_init();port_battle_input(PAD_BUTTON_A);
    CHECK(port_battle_motion_active());
    for(tick=0;tick<100 && port_battle_motion_active();++tick)port_battle_input(0);
    CHECK(port_battle_preview_active() && port_menu_active());
    CHECK(port_battle_motion_position(ai,&px,&py) && (px!=a->x || py!=a->y));
    CHECK(!memcmp(a,&before_a,sizeof(*a)) && !memcmp(b,&before_b,sizeof(*b)) && gRngState==seed);
    port_battle_input(PAD_BUTTON_B);
    CHECK(!port_menu_active() && !port_battle_preview_active() && port_battle_selection_active());
    CHECK(!port_battle_motion_position(ai,&px,&py));
    CHECK(!memcmp(a,&before_a,sizeof(*a)) && !memcmp(b,&before_b,sizeof(*b)) && gRngState==seed);
   }
   CHECK(port_combat_attack_from(ai,bi,7,5));
   CHECK(a->x==7 && a->y==5 && a->fuel==98);
   CHECK(a->hp==76 && b->hp==50);
   port_battle_cancel();
   {
    unsigned at,destination=240,fuel=a->fuel,old_x=a->x,old_y=a->y;
    a->flags=0;Map_RebuildUnitTiles();port_input_init();
    MAP_STATE->cursorX=a->x;MAP_STATE->cursorY=a->y;
    port_battle_input(PAD_BUTTON_A);CHECK(!port_menu_active() && port_battle_move_selection_active());
    for(at=0;at<240;++at) if(MAP_STATE->mapTiles->rangeMapTiles[at]==1 && !MAP_STATE->mapTiles->unitAt[at]) { destination=at;break; }
    CHECK(destination<240);
    MAP_STATE->cursorX=destination%16;MAP_STATE->cursorY=destination/16;
    port_battle_input(0);port_battle_input(PAD_BUTTON_A);CHECK(port_menu_active());
    port_battle_input(0);port_battle_input(PAD_BUTTON_B);
    CHECK(!port_menu_active() && a->x==old_x && a->y==old_y && a->fuel==fuel);
   }
  }
  {
   unsigned attacker=MAP_STATE->mapTiles->unitAt[7+5*16],defender=MAP_STATE->mapTiles->unitAt[8+5*16];
   MapUnit saved_a=MAP_STATE->units[attacker],saved_b=MAP_STATE->units[defender];u32 seed;
   MAP_STATE->units[attacker].flags=0;port_battle_cancel();port_input_init();
   MAP_STATE->cursorX=MAP_STATE->units[attacker].x;MAP_STATE->cursorY=MAP_STATE->units[attacker].y;
   port_battle_input(PAD_BUTTON_A);CHECK(port_battle_move_selection_active() && !port_menu_active());
   seed=gRngState;
   MAP_STATE->cursorX=MAP_STATE->units[defender].x;MAP_STATE->cursorY=MAP_STATE->units[defender].y;
   {PortCombatForecast forecast;CHECK(port_battle_forecast(&forecast));
    CHECK(forecast.attacker==attacker && forecast.defender==defender && forecast.damage>0);
    CHECK(!port_map_camera_draw(0,pixels));port_feedback_cursor(pixels,20);port_battle_forecast_draw(pixels);presentation_dump("build/native/target-panel.ppm",pixels);
   }
   port_battle_input(0);port_battle_input(PAD_BUTTON_A);
   CHECK(port_menu_active() && gMenuButtons[0].active && gMenuButtons[1].active && !gMenuButtons[2].active);
   CHECK(gRngState==seed && MAP_STATE->units[defender].hp==saved_b.hp && MAP_STATE->units[attacker].fuel==saved_a.fuel);
   port_battle_input(0);port_battle_input(PAD_BUTTON_B);
   CHECK(!port_menu_active() && MAP_STATE->units[defender].hp==saved_b.hp && gRngState==seed);
   MAP_STATE->units[attacker]=saved_a;MAP_STATE->units[defender]=saved_b;Map_RebuildUnitTiles();
   {
    MapUnit original=MAP_STATE->units[attacker];const unsigned *xs,*ys;unsigned at,dest=240,count,tick,day=MAP_STATE->day;float mx,my;
    MAP_STATE->units[attacker].flags=0;port_battle_cancel();port_input_init();
    MAP_STATE->cursorX=original.x;MAP_STATE->cursorY=original.y;port_battle_input(PAD_BUTTON_A);
    for(at=0;at<240;++at)if(MAP_STATE->rangeMap[at/16][at%16]==1 && !MAP_STATE->mapTiles->unitAt[at]){dest=at;break;}
    CHECK(dest<240);count=port_battle_route(dest%16,dest/16,&xs,&ys);
    CHECK(count==2 && xs[0]==original.x && ys[0]==original.y && xs[1]==dest%16 && ys[1]==dest/16);
    seed=gRngState;MAP_STATE->cursorX=dest%16;MAP_STATE->cursorY=dest/16;
    port_battle_input(0);port_battle_input(PAD_BUTTON_A);CHECK(port_menu_active());
    if(gMenuButtons[1].active){port_battle_input(0);port_battle_input(PAD_KEY_DOWN);}
    port_battle_input(0);port_battle_input(PAD_BUTTON_A);CHECK(port_battle_motion_active() && !port_menu_active());
    CHECK(MAP_STATE->units[attacker].x==original.x && MAP_STATE->units[attacker].y==original.y && MAP_STATE->units[attacker].fuel==original.fuel);
    for(tick=0;tick<4;++tick)port_battle_input(PAD_BUTTON_START);
    CHECK(port_battle_motion_position(attacker,&mx,&my));
    CHECK(mx!=(float)original.x || my!=(float)original.y);
    CHECK(mx!=(float)(dest%16) || my!=(float)(dest/16));
    CHECK(!port_menu_active() && (unsigned)MAP_STATE->day==day && gRngState==seed);
    for(tick=0;tick<32 && port_battle_motion_active();++tick)port_battle_input(0);
    CHECK(!port_battle_motion_active());
    CHECK(MAP_STATE->units[attacker].x==dest%16 && MAP_STATE->units[attacker].y==dest/16 && MAP_STATE->units[attacker].fuel==original.fuel-1);
    CHECK(MAP_STATE->units[attacker].flags&MAP_UNIT_WAITED);
    MAP_STATE->units[attacker]=original;Map_RebuildUnitTiles();
   }
  }
  {
   s32 funds1,funds2;
   u32 income1,income2;
   port_turn_start_battle();
   CHECK(MAP_STATE->currentPlayer==1 && MAP_STATE->currentUnitBase==0 && MAP_STATE->day==1);
   funds1=MAP_STATE->players[1].funds;funds2=MAP_STATE->players[2].funds;
   income1=MAP_STATE->players[1].unk_08;income2=MAP_STATE->players[2].unk_08;
   CHECK(port_turn_end());
   CHECK(MAP_STATE->currentPlayer==2 && MAP_STATE->currentUnitBase==64 && MAP_STATE->day==1);
   CHECK(MAP_STATE->players[2].funds==funds2+(s32)income2);
   CHECK(port_turn_end());
   CHECK(MAP_STATE->currentPlayer==1 && MAP_STATE->currentUnitBase==0 && MAP_STATE->day==2);
   CHECK(MAP_STATE->players[1].funds==funds1+(s32)income1);
   CHECK(!(MAP_STATE->units[1].flags&MAP_UNIT_WAITED));
   CHECK(port_map_view_draw(0,0,pixels)==0);
  }
  {
   unsigned frame,day=(unsigned)MAP_STATE->day;
   port_input_init();
   port_battle_input(PAD_BUTTON_START);CHECK(port_menu_active());
   port_battle_input(0);port_battle_input(PAD_KEY_UP);
   CHECK(gMenuCursor->selectedId==menu_rows()-1);
   for(frame=0;frame<40;++frame) port_battle_input(PAD_KEY_UP);
   CHECK(gMenuCursor->selectedId==0); /* Held repeats stop at the wrap edge. */
   port_battle_input(0);port_battle_input(PAD_BUTTON_B);
   CHECK(!port_menu_active() && (unsigned)MAP_STATE->day==day);
  }
  {
   unsigned day=MAP_STATE->day,seed=gRngState,co=MAP_STATE->players[MAP_STATE->currentPlayer].front.id;
   unsigned at;port_battle_cancel();port_menu_close();port_input_init();
   for(at=0;at<16*12;++at)if(!MAP_STATE->mapTiles->unitAt[at] && (MAP_STATE->mapTiles->tiles[at]&31)==TERRAIN_PLAIN)break;
   CHECK(at<16*12);MAP_STATE->cursorX=at%16;MAP_STATE->cursorY=at/16;
   port_battle_input(PAD_BUTTON_A);CHECK(port_menu_active() && menu_rows()==5);
   port_menu_draw(pixels);presentation_dump("build/native/battle-popup.ppm",pixels);
   port_battle_input(0);port_battle_input(PAD_BUTTON_A);CHECK(port_menu_active());
   port_menu_draw(pixels);port_battle_input(0);port_battle_input(PAD_KEY_RIGHT);port_menu_draw(pixels);
   port_battle_input(0);port_battle_input(PAD_BUTTON_B);CHECK(port_menu_active() && menu_rows()==5);
   {unsigned row;for(row=1;row<5;++row){MenuButton_Select(row);port_battle_input(0);port_battle_input(PAD_BUTTON_A);CHECK(port_menu_active());port_menu_draw(pixels);port_battle_input(0);port_battle_input(PAD_BUTTON_B);CHECK(menu_rows()==5);}}
   CHECK(MAP_STATE->day==day && gRngState==seed && MAP_STATE->players[MAP_STATE->currentPlayer].front.id==co);
   port_battle_input(0);port_battle_input(PAD_BUTTON_B);CHECK(!port_menu_active());
  }
  {
   unsigned at,site=240,unit_slot;
   for(at=0;at<240;++at) if(MAP_TILE_TERRAIN(MAP_STATE->mapTiles->tiles[at])==TERRAIN_BASE && MAP_TILE_OWNER(MAP_STATE->mapTiles->tiles[at])==1 && !MAP_STATE->mapTiles->unitAt[at]) { site=at;break; }
   CHECK(site<240);
   MAP_STATE->players[1].funds=0;
   CHECK(port_production_open(site%16,site/16));
   CHECK(!port_production_buy(0));
   CHECK(MAP_STATE->players[1].funds==0 && !MAP_STATE->mapTiles->unitAt[site]);
   CHECK(port_map_camera_draw(0,pixels)==0);
   {int left_top,top,left_bottom,bottom,right_top,right_bottom,unused;
    port_map_camera_point(0,0,&left_top,&top);port_map_camera_point(256,0,&right_top,&unused);
    port_map_camera_point(0,192,&left_bottom,&bottom);port_map_camera_point(256,192,&right_bottom,&unused);
    CHECK(top>=0 && top<16 && bottom<192 && bottom>top && right_top-left_top<right_bottom-left_bottom);
   }
   presentation_dump("build/native/perspective-map.ppm",pixels);
   {static uint32_t hd[768*576+2];int marker_x,marker_y;
    unsigned px,py,fine_detail=0;
    hd[0]=0x13572468;hd[768*576+1]=0x24681357;
    CHECK(port_map_camera_draw_hd(0,hd+1)==0);
    port_map_camera_outline(hd+1,0,0,0xffffffff);port_map_camera_outline(hd+1,15,14,0xffffffff);
    CHECK(hd[0]==0x13572468 && hd[768*576+1]==0x24681357);
    port_map_camera_point(80,16,&marker_x,&marker_y);CHECK(marker_y>=0 && marker_y<192);
    for(py=0;py<576;py+=3)for(px=0;px<768;px+=3){
     unsigned base=1+py*768+px;
     fine_detail+=(hd[base]!=hd[base+1] || hd[base]!=hd[base+768]);
    }
    CHECK(fine_detail>0); /* Direct raster detail, not just a tripled low-resolution frame. */
   }
   port_battle_cancel();port_input_init();MAP_STATE->cursorX=site%16;MAP_STATE->cursorY=site/16;
   port_battle_input(PAD_BUTTON_A);CHECK(port_menu_active());
   port_battle_input(0);port_battle_input(PAD_BUTTON_A);
   CHECK(port_menu_active() && MAP_STATE->players[1].funds==0 && !MAP_STATE->mapTiles->unitAt[site]);
   port_battle_input(0);port_battle_input(PAD_KEY_UP);
   CHECK(gMenuCursor->selectedId>5);port_menu_draw(pixels);
   port_battle_input(0);port_battle_input(PAD_BUTTON_B);CHECK(!port_menu_active());
   {
    unsigned saved_tile=MAP_STATE->mapTiles->tiles[site],kind,entry,army;
    unsigned saved_style=MAP_STATE->players[1].armyStyle,saved_colour=MAP_STATE->players[1].armyColour;const unsigned sites[]={TERRAIN_BASE,TERRAIN_AIRPORT,TERRAIN_PORT};
    for(kind=0;kind<3;++kind){
     MAP_STATE->mapTiles->tiles[site]=(u8)(sites[kind]|0x20);
     CHECK(port_production_open(site%16,site/16));port_menu_open_factory();
     for(army=1;army<=5;++army){
      MAP_STATE->players[1].armyStyle=(u8)army;MAP_STATE->players[1].armyColour=(u8)army;
      for(entry=0;entry<(unsigned)gBuildMenuCount;++entry){
       unsigned type=gBuildMenuEntries[entry].unitType;
       MenuButton_Select((int)entry);port_menu_draw(pixels);CHECK(!runtime.failed);
       CHECK(check_factory_picture(pixels,type)==0);
       if(type==UNIT_APC && army==1)presentation_dump("build/native/factory-apc.ppm",pixels);
       if(army==1 && (type==UNIT_ANTI_AIR || type==UNIT_MEDIUM_TANK || type==UNIT_TANK || type==UNIT_RECON)){
        char path[100];snprintf(path,sizeof(path),"build/native/factory-unit-%u.ppm",type);presentation_dump(path,pixels);
       }
      }
     }
     port_battle_input(0);port_battle_input(PAD_BUTTON_B);CHECK(!port_menu_active());
    }
    MAP_STATE->players[1].armyStyle=(u8)saved_style;MAP_STATE->players[1].armyColour=(u8)saved_colour;
    MAP_STATE->mapTiles->tiles[site]=(u8)saved_tile;
   }
   MAP_STATE->players[1].funds=50000;
   port_battle_cancel();port_input_init();
   MAP_STATE->cursorX=site%16;MAP_STATE->cursorY=site/16;
   port_battle_input(PAD_BUTTON_A);CHECK(port_menu_active());
   port_menu_draw(pixels);presentation_dump("build/native/factory-menu.ppm",pixels);
   port_battle_input(0);port_battle_input(PAD_BUTTON_A);
   CHECK(!port_menu_active());
   unit_slot=MAP_STATE->mapTiles->unitAt[site];
   CHECK(unit_slot && MAP_STATE->units[unit_slot].type==UNIT_INFANTRY);
   CHECK(MAP_STATE->units[unit_slot].flags&MAP_UNIT_WAITED);
   CHECK(MAP_STATE->players[1].funds==49000);
   CHECK(!port_production_buy(0));
   CHECK(MAP_STATE->players[1].funds==49000);
  }
  { /* Support commands on a controlled clear-terrain fixture. */
   MapUnit saved_units[MAP_UNIT_COUNT];u8 saved_tiles[240];unsigned type,cargo;
   BOOL Transport_HasRoomFor(MapUnit *,int);
   memcpy(saved_units,MAP_STATE->units,sizeof(saved_units));memcpy(saved_tiles,MAP_STATE->mapTiles->tiles,240);
   memset(MAP_STATE->units,0,sizeof(saved_units));memset(MAP_STATE->mapTiles->tiles,TERRAIN_PLAIN,240);
   MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;port_battle_cancel();port_input_init();
   for(type=1;type<UNIT_TYPE_COUNT;++type)for(cargo=1;cargo<UNIT_TYPE_COUNT;++cargo){
    MapUnit carrier={0};const u8 *allowed=Ov000_gUnitStats[type].carryTypes;carrier.type=type;
    CHECK(!!Transport_HasRoomFor(&carrier,cargo)==!!(allowed && allowed[cargo+1]));
    if(allowed){carrier.cargo[0]=1;carrier.cargo[1]=2;CHECK(!Transport_HasRoomFor(&carrier,cargo));}
   }
   MAP_STATE->units[1]=(MapUnit){.type=UNIT_INFANTRY,.x=5,.y=5,.hp=100,.fuel=99};
   MAP_STATE->units[2]=(MapUnit){.type=UNIT_T_COPTER,.x=6,.y=5,.hp=100,.fuel=99};Map_RebuildUnitTiles();
   CHECK(port_battle_select(5,5));MAP_STATE->cursorX=6;MAP_STATE->cursorY=5;port_battle_input(PAD_BUTTON_A);CHECK(port_menu_active());
   CHECK(port_battle_support_available(2));port_menu_close();CHECK(port_battle_support_action(2));
   CHECK(MAP_STATE->units[2].cargo[0]==1 && (MAP_STATE->units[1].flags&MAP_UNIT_CARRIED));CHECK(MAP_STATE->mapTiles->unitAt[5*16+6]==2);
   CHECK(port_battle_select(6,5));CHECK(port_battle_support_available(6));CHECK(port_battle_support_action(6));
   port_battle_input(0);MAP_STATE->cursorX=7;MAP_STATE->cursorY=5;port_battle_input(PAD_BUTTON_A);
   CHECK(!MAP_STATE->units[2].cargo[0] && !(MAP_STATE->units[1].flags&MAP_UNIT_CARRIED));CHECK(MAP_STATE->units[1].x==7 && (MAP_STATE->units[1].flags&MAP_UNIT_WAITED));
   MAP_STATE->units[2].type=UNIT_APC;MAP_STATE->units[2].flags=0;MAP_STATE->units[1].fuel=1;Map_RebuildUnitTiles();
   CHECK(port_battle_select(6,5));CHECK(port_battle_support_available(3));CHECK(port_battle_support_action(3));CHECK(MAP_STATE->units[1].fuel==Ov000_gUnitStats[UNIT_INFANTRY].fuel);
   MAP_STATE->units[2].type=UNIT_SUB;MAP_STATE->units[2].flags=0;MAP_STATE->mapTiles->tiles[5*16+6]=TERRAIN_SEA;Map_RebuildUnitTiles();
   CHECK(port_battle_select(6,5));CHECK(port_battle_support_available(4));CHECK(port_battle_support_action(4));CHECK(MAP_STATE->units[2].flags&MAP_UNIT_DIVED);
   MAP_STATE->units[2].flags&=~MAP_UNIT_WAITED;CHECK(port_battle_select(6,5));CHECK(!port_battle_support_available(4) && port_battle_support_available(5));CHECK(port_battle_support_action(5));CHECK(!(MAP_STATE->units[2].flags&MAP_UNIT_DIVED));
   {void port_turn_supply(void);int funds=MAP_STATE->players[1].funds;
    MAP_STATE->units[2].type=UNIT_APC;MAP_STATE->units[2].flags=0;MAP_STATE->units[1].fuel=1;MAP_STATE->units[1].ammo=0;
    port_turn_supply();CHECK(MAP_STATE->units[1].fuel==Ov000_gUnitStats[UNIT_INFANTRY].fuel);CHECK(MAP_STATE->players[1].funds==funds);
    MAP_STATE->units[2].type=UNIT_CARRIER;MAP_STATE->units[2].cargo[0]=1;MAP_STATE->units[1].type=UNIT_FIGHTER;MAP_STATE->units[1].flags=MAP_UNIT_CARRIED;MAP_STATE->units[1].fuel=1;
    port_turn_supply();CHECK(MAP_STATE->units[1].fuel==Ov000_gUnitStats[UNIT_FIGHTER].fuel);
    MAP_STATE->units[2].type=UNIT_STEALTH;MAP_STATE->units[2].cargo[0]=0;MAP_STATE->units[2].flags=0;Map_RebuildUnitTiles();
    CHECK(port_battle_select(6,5));CHECK(port_battle_support_action(4));CHECK(MAP_STATE->units[2].flags&MAP_UNIT_DIVED);
    MAP_STATE->units[2].flags&=~MAP_UNIT_WAITED;CHECK(port_battle_select(6,5));CHECK(port_battle_support_action(5));CHECK(!(MAP_STATE->units[2].flags&MAP_UNIT_DIVED));
   }
   {void port_turn_repair(void);int funds;unsigned at=5*16+6;u16 old_cell=MAP_STATE->mapTiles->mapCells[at];
    port_battle_cancel();MAP_STATE->coEffectsOn=0;MAP_STATE->units[2]=(MapUnit){.type=UNIT_INFANTRY,.x=6,.y=5,.hp=100,.fuel=99};
    MAP_STATE->mapTiles->tiles[at]=TERRAIN_CITY;MAP_STATE->mapTiles->mapCells[at]=0x1c0;Map_RebuildUnitTiles();
    CHECK(port_battle_select(6,5));CHECK(port_battle_support_available(8));CHECK(port_battle_support_action(8));CHECK(MAP_STATE->units[2].captureProgress==10);CHECK(MAP_TILE_OWNER(MAP_STATE->mapTiles->tiles[at])==0);
    MAP_STATE->units[2].flags&=~MAP_UNIT_WAITED;CHECK(port_battle_select(6,5));CHECK(port_battle_support_action(8));CHECK(MAP_TILE_OWNER(MAP_STATE->mapTiles->tiles[at])==1);CHECK(MAP_STATE->mapTiles->mapCells[at]==0x1c5);CHECK(!MAP_STATE->units[2].captureProgress);
    MAP_STATE->units[2].flags=0;CHECK(port_battle_select(6,5));CHECK(!port_battle_support_available(8));port_battle_cancel();
    MAP_STATE->units[2].hp=50;MAP_STATE->units[2].fuel=1;MAP_STATE->players[1].funds=1000;port_turn_repair();CHECK(MAP_STATE->units[2].hp==70);CHECK(MAP_STATE->units[2].fuel==99);CHECK(MAP_STATE->players[1].funds==800);
    MAP_STATE->players[1].funds=0;port_turn_repair();CHECK(MAP_STATE->units[2].hp==70);
    MAP_STATE->mapTiles->tiles[at]=TERRAIN_CITY|0x40;funds=MAP_STATE->players[1].funds;port_turn_repair();CHECK(MAP_STATE->units[2].hp==70 && MAP_STATE->players[1].funds==funds);
    MAP_STATE->mapTiles->mapCells[at]=old_cell;
   }
   {
    port_battle_cancel();port_menu_close();port_input_init();MAP_STATE->coEffectsOn=0;
    memset(MAP_STATE->units,0,sizeof(saved_units));MAP_STATE->units[1]=(MapUnit){.type=UNIT_INFANTRY,.x=5,.y=5,.hp=70,.fuel=30};MAP_STATE->units[2]=(MapUnit){.type=UNIT_INFANTRY,.x=6,.y=5,.hp=60,.fuel=30,.captureProgress=7};MAP_STATE->players[1].funds=1000;Map_RebuildUnitTiles();
    CHECK(port_battle_select(5,5));MAP_STATE->cursorX=6;MAP_STATE->cursorY=5;port_battle_input(PAD_BUTTON_A);CHECK(port_menu_active() && port_battle_support_available(9));port_menu_close();CHECK(port_battle_support_action(9));
    CHECK(!MAP_STATE->units[2].type && MAP_STATE->units[1].hp==100 && MAP_STATE->units[1].captureProgress==7);CHECK(MAP_STATE->players[1].funds==1300);CHECK(MAP_STATE->units[1].fuel==59 && (MAP_STATE->units[1].flags&MAP_UNIT_WAITED));CHECK(MAP_STATE->mapTiles->unitAt[5*16+6]==1);
    MAP_STATE->units[1]=(MapUnit){.type=UNIT_BLACK_BOAT,.x=5,.y=5,.hp=100,.fuel=99};MAP_STATE->units[2]=(MapUnit){.type=UNIT_TANK,.x=6,.y=5,.hp=70,.fuel=1,.ammo=0};MAP_STATE->mapTiles->tiles[5*16+5]=TERRAIN_SEA;MAP_STATE->players[1].funds=1000;Map_RebuildUnitTiles();
    CHECK(port_battle_select(5,5));CHECK(port_battle_support_available(10));CHECK(port_battle_support_action(10));port_battle_input(0);MAP_STATE->cursorX=6;MAP_STATE->cursorY=5;port_battle_input(PAD_BUTTON_A);
    CHECK(MAP_STATE->units[2].hp==80 && MAP_STATE->units[2].fuel==Ov000_gUnitStats[UNIT_TANK].fuel && MAP_STATE->units[2].ammo==Ov000_gUnitStats[UNIT_TANK].ammo);CHECK(MAP_STATE->players[1].funds==300 && (MAP_STATE->units[1].flags&MAP_UNIT_WAITED));
   }
   {unsigned t;MapUnit before;MAP_STATE->cursorX=6;MAP_STATE->cursorY=5;MAP_STATE->units[2].hp=37;MAP_STATE->units[2].fuel=2;
    for(t=1;t<32;++t){MAP_STATE->mapTiles->tiles[5*16+6]=t;Map_RebuildUnitTiles();port_battle_draw_top(pixels);CHECK(!runtime.failed);}
    MAP_STATE->mapTiles->tiles[5*16+6]=TERRAIN_CITY|0x20;Map_RebuildUnitTiles();
    for(t=1;t<UNIT_TYPE_COUNT;++t){MAP_STATE->units[2].type=t;before=MAP_STATE->units[2];port_battle_draw_top(pixels);CHECK(!runtime.failed && !memcmp(&before,&MAP_STATE->units[2],sizeof(before)));}
    MAP_STATE->units[2].type=UNIT_TANK;port_battle_draw_top(pixels);presentation_dump("build/native/top-highlight-intel.ppm",pixels);
    MAP_STATE->cursorX=7;port_battle_draw_top(pixels);presentation_dump("build/native/top-terrain-intel.ppm",pixels);CHECK(!runtime.failed);MAP_STATE->cursorX=6;
   }
   {unsigned ticks;port_battle_cancel();port_menu_close();MAP_STATE->currentPlayer=2;MAP_STATE->currentUnitBase=64;MAP_STATE->players[2].controller=PLAYER_CONTROLLER_AI;
    memset(MAP_STATE->units,0,sizeof(saved_units));MAP_STATE->units[65]=(MapUnit){.type=UNIT_INFANTRY,.x=6,.y=5,.hp=100,.fuel=99};MAP_STATE->mapTiles->tiles[5*16+6]=TERRAIN_CITY;Map_RebuildUnitTiles();
    for(ticks=0;ticks<12;++ticks)port_cpu_step();
    CHECK(MAP_STATE->units[65].captureProgress==10 && (MAP_STATE->units[65].flags&MAP_UNIT_WAITED));
    MAP_STATE->units[65]=(MapUnit){.type=UNIT_TANK,.x=6,.y=5,.hp=100,.fuel=99,.ammo=9};MAP_STATE->units[1]=(MapUnit){.type=UNIT_INFANTRY,.x=7,.y=5,.hp=100,.fuel=99};Map_RebuildUnitTiles();
    for(ticks=0;ticks<12;++ticks)port_cpu_step();
    CHECK(port_battle_motion_active() && MAP_STATE->units[65].x==6 && MAP_STATE->units[65].y==5 && MAP_STATE->units[1].hp==100);
    {float x,y;port_battle_input(0);CHECK(port_battle_motion_position(65,&x,&y) && (x!=6.0f || y!=5.0f));}
    for(ticks=0;ticks<12;++ticks){port_cpu_step();}CHECK(MAP_STATE->units[1].hp==100);
    for(ticks=0;ticks<600 && port_battle_motion_active();++ticks)port_battle_input(0);
    CHECK(ticks<600 && (MAP_STATE->units[65].flags&MAP_UNIT_WAITED));CHECK(MAP_STATE->units[1].hp<100);
    /* A non-attacking advance uses exactly the same route animation. */
    port_battle_cancel();memset(MAP_STATE->units,0,sizeof(saved_units));MAP_STATE->units[65]=(MapUnit){.type=UNIT_TANK,.x=2,.y=5,.hp=100,.fuel=99,.ammo=9};MAP_STATE->units[1]=(MapUnit){.type=UNIT_INFANTRY,.x=14,.y=5,.hp=100,.fuel=99};
    memset(MAP_STATE->mapTiles->tiles,TERRAIN_PLAIN,240);Map_RebuildUnitTiles();for(ticks=0;ticks<12;++ticks)port_cpu_step();
    CHECK(port_battle_motion_active() && MAP_STATE->units[65].x==2);
    for(ticks=0;ticks<600 && port_battle_motion_active();++ticks)port_battle_input(0);
    CHECK(ticks<600 && MAP_STATE->units[65].x>2 && (MAP_STATE->units[65].flags&MAP_UNIT_WAITED));
    /* Original production transactions, with a diverse native roster. */
    {unsigned n,seen=0;int choice;memset(MAP_STATE->units,0,sizeof(saved_units));MAP_STATE->players[2].unitCount=0;MAP_STATE->players[2].funds=100000;MAP_STATE->mapTiles->tiles[5*16+6]=TERRAIN_BASE|0x40;Map_RebuildUnitTiles();
     for(n=0;n<9;++n){unsigned slot;CHECK(port_production_open(6,5));choice=port_cpu_production_choice();CHECK(choice>=0);seen|=1u<<gBuildMenuEntries[choice].unitType;CHECK(port_production_buy(choice));slot=MAP_STATE->mapTiles->unitAt[5*16+6];CHECK(slot);MAP_STATE->units[slot].x=1+n;MAP_STATE->units[slot].y=1;Map_RebuildUnitTiles();}
     CHECK((seen&(1u<<UNIT_INFANTRY)) && (seen&(1u<<UNIT_RECON)) && (seen&(1u<<UNIT_ARTILLERY)) && (seen&(1u<<UNIT_ROCKETS)));
     MAP_STATE->players[2].funds=0;CHECK(port_production_open(6,5));CHECK(port_cpu_production_choice()==-1);
     MAP_STATE->players[2].funds=100000;MAP_STATE->mapTiles->tiles[5*16+6]=TERRAIN_AIRPORT|0x40;Map_RebuildUnitTiles();CHECK(port_production_open(6,5));choice=port_cpu_production_choice();CHECK(choice>=0 && Ov000_gUnitStats[gBuildMenuEntries[choice].unitType].unitClass==UNIT_CLASS_COPTER);
     MAP_STATE->mapTiles->tiles[5*16+6]=TERRAIN_PORT|0x40;Map_RebuildUnitTiles();CHECK(port_production_open(6,5));choice=port_cpu_production_choice();CHECK(choice>=0 && Ov000_gUnitStats[gBuildMenuEntries[choice].unitType].unitClass==UNIT_CLASS_NAVY);
    }
    MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;
   }
   {int Player_GetUnitVision(int,int);int Player_GetFuelRate(int);int GetUnitMaxRange(int,int);unsigned vision,range;
    port_battle_cancel();port_menu_close();memset(MAP_STATE->units,0,sizeof(saved_units));memset(MAP_STATE->mapTiles->tiles,TERRAIN_PLAIN,240);MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->coEffectsOn=0;
    MAP_STATE->units[1]=(MapUnit){.type=UNIT_RECON,.x=3,.y=3,.hp=100,.fuel=99};MAP_STATE->units[2]=(MapUnit){.type=UNIT_INFANTRY,.x=9,.y=3,.hp=100,.fuel=99,.flags=MAP_UNIT_CARRIED};
    MAP_STATE->units[65]=(MapUnit){.type=UNIT_INFANTRY,.x=10,.y=3,.hp=100,.fuel=99};MAP_STATE->units[66]=(MapUnit){.type=UNIT_INFANTRY,.x=6,.y=3,.hp=100,.fuel=99};MAP_STATE->units[67]=(MapUnit){.type=UNIT_INFANTRY,.x=4,.y=3,.hp=100,.fuel=99};
    MAP_STATE->mapTiles->tiles[3*16+6]=TERRAIN_WOOD;MAP_STATE->unk_1c4->fog=1;Map_RebuildUnitTiles();
    CHECK(!MAP_STATE->mapTiles->unitAt[3*16+10]);CHECK(!MAP_STATE->mapTiles->unitAt[3*16+6]);CHECK(MAP_STATE->mapTiles->unitAt[3*16+4]==67);CHECK(!MAP_STATE->mapTiles->inSight[3*16+10]);CHECK(!port_combat_can_attack_from(1,65,9,3));
    CHECK(port_battle_select(3,3));CHECK(!port_battle_move(6,3));CHECK(MAP_STATE->units[1].x==3);
    {unsigned tick;MAP_STATE->cursorX=5;MAP_STATE->cursorY=3;port_battle_input(0);port_battle_input(PAD_BUTTON_A);for(tick=0;tick<100 && port_battle_motion_active();++tick)port_battle_input(0);CHECK(port_battle_preview_active() && !MAP_STATE->mapTiles->unitAt[3*16+10] && !MAP_STATE->mapTiles->unitAt[3*16+6] && MAP_STATE->units[1].x==3);port_menu_close();port_battle_preview_cancel();CHECK(!MAP_STATE->mapTiles->unitAt[3*16+10]);}
    CHECK(port_battle_move(5,3));Map_RebuildUnitTiles();CHECK(MAP_STATE->mapTiles->unitAt[3*16+6]==66);CHECK(MAP_STATE->mapTiles->unitAt[3*16+10]==65);
    MAP_STATE->units[1].x=3;MAP_STATE->units[1].flags=0;MAP_STATE->cursorX=3;MAP_STATE->cursorY=3;Map_RebuildUnitTiles();CHECK(!port_map_camera_draw(0,pixels));presentation_dump("build/native/fog-map.ppm",pixels);
    MAP_STATE->currentPlayer=2;MAP_STATE->currentUnitBase=64;MAP_STATE->players[2].controller=PLAYER_CONTROLLER_AI;Map_RebuildUnitTiles();CHECK(MAP_STATE->mapTiles->unitAt[3*16+10]==65 && !MAP_STATE->mapTiles->unk_2338[3*16+10]);
    MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;MAP_STATE->players[2].controller=PLAYER_CONTROLLER_HUMAN;Map_RebuildUnitTiles();
    MAP_STATE->unk_1c4->fog=0;MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;vision=Player_GetUnitVision(1,UNIT_RECON);range=GetUnitMaxRange(1,UNIT_ARTILLERY);
    MAP_STATE->unk_1c4->weather=WEATHER_RAIN;CHECK(Player_GetUnitVision(1,UNIT_RECON)==(int)vision-1);Map_RebuildUnitTiles();CHECK(!MAP_STATE->mapTiles->unitAt[3*16+10]);
    port_cutscene_enable(1);CHECK(port_combat_attack(1,67));CHECK(port_cutscene_active());port_cutscene_reset();port_cutscene_enable(0);
    { /* Committed visibility and original hidden-enemy stop-short in fog AND rain. */
     unsigned setting,tick;MapUnit saved_fog_units[MAP_UNIT_COUNT];
     memcpy(saved_fog_units,MAP_STATE->units,sizeof(saved_fog_units));
     for(setting=0;setting<2;++setting){
      port_battle_cancel();port_menu_close();memset(MAP_STATE->units,0,sizeof(saved_fog_units));
      memset(MAP_STATE->mapTiles->tiles,TERRAIN_ROAD,240);
      MAP_STATE->unk_1c4->fog=setting==0;MAP_STATE->unk_1c4->weather=setting?WEATHER_RAIN:WEATHER_CLEAR;
      MAP_STATE->units[1]=(MapUnit){.type=UNIT_RECON,.x=2,.y=3,.hp=100,.fuel=99,.ammo=9};
      MAP_STATE->units[65]=(MapUnit){.type=UNIT_INFANTRY,.x=9,.y=3,.hp=100,.fuel=99};
      Map_RebuildUnitTiles();CHECK(!MAP_STATE->mapTiles->unitAt[3*16+9]);
      CHECK(port_battle_select(2,3));MAP_STATE->cursorX=5;MAP_STATE->cursorY=3;
      port_battle_input(0);port_battle_input(PAD_BUTTON_A);
      for(tick=0;tick<100 && port_battle_motion_active();++tick){CHECK(!MAP_STATE->mapTiles->unitAt[3*16+9]);port_battle_input(0);}
      CHECK(port_battle_preview_active() && !MAP_STATE->mapTiles->unitAt[3*16+9]);
      port_menu_close();port_battle_preview_cancel();CHECK(!MAP_STATE->mapTiles->unitAt[3*16+9] && MAP_STATE->units[1].x==2);
      MAP_STATE->cursorX=5;port_battle_input(0);port_battle_input(PAD_BUTTON_A);
      for(tick=0;tick<100 && port_battle_motion_active();++tick)port_battle_input(0);
      port_menu_close();CHECK(port_battle_confirm_wait());CHECK(MAP_STATE->units[1].x==5 && MAP_STATE->mapTiles->unitAt[3*16+9]==65);
      /* A concealed wood unit on the chosen destination cannot be overlapped,
       * canceled out of, or attacked after collision. Cost is only two tiles. */
      MAP_STATE->units[1].x=2;MAP_STATE->units[1].flags=0;MAP_STATE->units[1].fuel=99;
      MAP_STATE->units[65].x=5;MAP_STATE->mapTiles->tiles[3*16+5]=TERRAIN_WOOD;Map_RebuildUnitTiles();
      CHECK(!MAP_STATE->mapTiles->unitAt[3*16+5]);CHECK(port_battle_select(2,3));
      MAP_STATE->cursorX=5+setting;MAP_STATE->cursorY=3;port_battle_input(0);port_battle_input(PAD_BUTTON_A);
      CHECK(port_battle_motion_active() && port_battle_forced_wait() && !port_menu_active());
      port_battle_input(PAD_BUTTON_B);CHECK(port_battle_motion_active());
      for(tick=0;tick<100 && port_battle_motion_active();++tick)port_battle_input(0);
      CHECK(!port_battle_selection_active() && !port_menu_active() && !port_battle_preview_active());
      CHECK(MAP_STATE->units[1].x==4 && MAP_STATE->units[1].fuel==97 && (MAP_STATE->units[1].flags&MAP_UNIT_WAITED));
      CHECK(MAP_STATE->units[65].hp==100 && MAP_STATE->mapTiles->unitAt[3*16+5]==65);
      /* Battle results must not expose destination sight before presentation ends. */
      MAP_STATE->units[1].x=2;MAP_STATE->units[1].flags=0;MAP_STATE->units[65].x=4;
      MAP_STATE->units[66]=(MapUnit){.type=UNIT_INFANTRY,.x=8,.y=3,.hp=100,.fuel=99};
      MAP_STATE->mapTiles->tiles[3*16+5]=TERRAIN_ROAD;Map_RebuildUnitTiles();
      CHECK(!MAP_STATE->mapTiles->unitAt[3*16+8]);CHECK(port_battle_select(2,3));
      CHECK(!port_map_camera_draw(0,pixels));port_cutscene_capture_map(pixels);port_cutscene_map_transitions(1);
      port_cutscene_enable(1);CHECK(port_combat_attack_from(1,65,3,3));CHECK(port_cutscene_active());
      CHECK(!MAP_STATE->mapTiles->unitAt[3*16+8]);
      for(tick=0;tick<800 && port_cutscene_active();++tick){
       CHECK(!MAP_STATE->mapTiles->unitAt[3*16+8]);
       if(setting && port_cutscene_frame()==14)port_cutscene_input(PAD_BUTTON_B);
       if(port_cutscene_active())CHECK(port_cutscene_draw(pixels)==1);
      }
      CHECK(!port_cutscene_active());port_cutscene_map_transitions(0);
      /* Recon vision reaches eight in fog; rain reaches seven. */
      CHECK((MAP_STATE->mapTiles->unitAt[3*16+8]==66)==(setting==0));
      port_cutscene_enable(0);
     }
     memcpy(MAP_STATE->units,saved_fog_units,sizeof(saved_fog_units));
     MAP_STATE->unk_1c4->fog=0;MAP_STATE->unk_1c4->weather=WEATHER_RAIN;Map_RebuildUnitTiles();
    }
    MAP_STATE->unk_1c4->weather=WEATHER_SNOW;CHECK(Player_GetFuelRate(1)==2);MAP_STATE->players[1].front.id=CO_OLAF;MAP_STATE->coEffectsOn=1;CHECK(Player_GetFuelRate(1)==1);MAP_STATE->coEffectsOn=0;
    MAP_STATE->unk_1c4->weather=WEATHER_SAND;CHECK(GetUnitMaxRange(1,UNIT_ARTILLERY)==(int)range-1);
    MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;Map_RebuildUnitTiles();CHECK(MAP_STATE->mapTiles->unitAt[3*16+10]==65);
    port_battle_cancel();
   }
   {u32 before_rng=gRngState;MapUnit unit_before=MAP_STATE->units[1];
    MAP_STATE->unk_1c4->fog=0;MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;Map_RebuildUnitTiles();port_map_animation_tick(8);CHECK(!port_map_camera_draw(0,pixels));CHECK(port_map_cloud_pixels()>0);
    {static u32 first_cloud[256*192];memcpy(first_cloud,pixels,sizeof(first_cloud));CHECK(!port_map_camera_draw(0,pixels) && !memcmp(first_cloud,pixels,sizeof(first_cloud)));port_map_animation_tick(72);CHECK(!port_map_camera_draw(0,pixels) && memcmp(first_cloud,pixels,sizeof(first_cloud)));}
    CHECK(gRngState==before_rng && !memcmp(&unit_before,&MAP_STATE->units[1],sizeof(unit_before)));presentation_dump("build/native/clear-cloud-map.ppm",pixels);
    MAP_STATE->unk_1c4->weather=WEATHER_RAIN;CHECK(!port_map_camera_draw(0,pixels) && !port_map_cloud_pixels());MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;
   }
   {
    extern const u16 gArmyPalettes[][16];int KeyIcon_GetTextureOffset(u32);unsigned hp,phase,x,y,owner,waited;int cx,bottom;
    static u32 baseline[256*192];const u8 *marks=port_map_animation_marks();u32 rng=gRngState;
    port_battle_cancel();port_menu_close();MAP_STATE->unk_1c4->fog=0;MAP_STATE->unk_1c4->weather=WEATHER_CLEAR;MAP_STATE->coEffectsOn=0;
    memset(MAP_STATE->units,0,sizeof(saved_units));memset(MAP_STATE->mapTiles->tiles,TERRAIN_ROAD,240);
    for(owner=1;owner<=2;++owner)for(waited=0;waited<2;++waited){unsigned slot=(owner-1)*64+1,pal=MAP_STATE->players[owner].armyColour+(waited?4:-1);MapUnit *u=&MAP_STATE->units[slot];
     memset(MAP_STATE->units,0,sizeof(saved_units));*u=(MapUnit){.type=UNIT_TANK,.x=6,.y=5,.hp=100,.fuel=99,.ammo=9,.flags=waited?MAP_UNIT_WAITED:0};Map_RebuildUnitTiles();
     port_map_camera_point(6*16+8,5*16+16,&cx,&bottom);
     for(hp=1;hp<10;++hp){u->hp=hp*10;CHECK(!port_map_camera_draw(0,pixels));port_map_camera_point(6*16+12,5*16+16,&cx,&bottom);
      for(y=0;y<8;++y)for(x=0;x<8;++x){unsigned ink=marks[hp*32+y*4+x/2]>>((x&1)*4)&15;if(ink){unsigned c=gArmyPalettes[pal][ink];unsigned r=c&31,g=(c>>5)&31,b=(c>>10)&31;u32 rgb=0xff000000|(((r<<3)|(r>>2))<<16)|(((g<<3)|(g>>2))<<8)|((b<<3)|(b>>2));CHECK(pixels[(bottom-8+y)*256+cx-4+x]==rgb);}}
     }
     for(phase=0;phase<4;++phase){int offset;u->hp=30;u->fuel=1;u->ammo=0;port_map_animation_tick(phase*16);CHECK(!port_map_camera_draw(0,pixels));port_map_camera_point(6*16+4,5*16+16,&cx,&bottom);offset=KeyIcon_GetTextureOffset(UNIT_MARK_LOW_FUEL|UNIT_MARK_LOW_AMMO);CHECK(offset>=0);
      for(y=0;y<8;++y)for(x=0;x<8;++x){unsigned ink=marks[offset+y*4+x/2]>>((x&1)*4)&15;if(ink){unsigned c=gArmyPalettes[pal][ink];unsigned r=c&31,g=(c>>5)&31,b=(c>>10)&31;u32 rgb=0xff000000|(((r<<3)|(r>>2))<<16)|(((g<<3)|(g>>2))<<8)|((b<<3)|(b>>2));CHECK(pixels[(bottom-8+y)*256+cx-4+x]==rgb);}}
      if(owner==1 && !waited && phase==1)presentation_dump("build/native/unit-hp-status.ppm",pixels);
     }
     u->hp=100;u->fuel=99;u->ammo=9;u->type=UNIT_MEGATANK;
     u->flags=MAP_UNIT_LOCKED;CHECK(!port_map_camera_draw(0,baseline));u->flags=0;CHECK(!port_map_camera_draw(0,pixels));port_map_camera_point(6*16+8,5*16+16,&cx,&bottom);
     {int left=256,right=-1,xx;PortCameraVertex anchor;port_camera_project(6*16+8,5*16+16,0,&anchor);
      for(xx=cx-12;xx<cx+12;++xx)if(pixels[(bottom-1)*256+xx]!=baseline[(bottom-1)*256+xx]){if(xx<left)left=xx;right=xx;}
      /* Rasterized contact pixels straddle a fractional projected anchor. */
      double error=left+right+1-2*anchor.x;CHECK(right>=left && error>=-2 && error<=2);
     }
    }
    {unsigned direction,tick;MAP_STATE->currentPlayer=1;for(direction=0;direction<4;++direction)for(tick=0;tick<12;++tick){int yy,xx,low=-1,left=256,right=-1;memset(pixels,0,sizeof(pixels));CHECK(!port_map_moving_draw(pixels,UNIT_MEGATANK,1,direction,128,100,tick));
     for(yy=0;yy<192;++yy)for(xx=0;xx<256;++xx)if(pixels[yy*256+xx]){if(yy>low){low=yy;left=right=xx;}else if(yy==low){if(xx<left)left=xx;if(xx>right)right=xx;}}
     CHECK(low>=0 && abs(left+right-255)<=1);
    }}
    CHECK(gRngState==rng);
   }
   memcpy(MAP_STATE->units,saved_units,sizeof(saved_units));memcpy(MAP_STATE->mapTiles->tiles,saved_tiles,240);Map_RebuildUnitTiles();
  }
  port_task_destroy_all(&runtime); port_memory_reset();
 }
 puts("PASS: original units, cursor, movement range, commit, occupancy, fuel and capture reset. Combat/turns plus factory menu, payment, waited spawn, occupied-site and insufficient-funds checks passed.");
 return 0;
}

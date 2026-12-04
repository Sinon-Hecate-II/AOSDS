#include "campaign_battle.h"
#include "task_runtime.h"
#include "event_state.h"
#include "battle_state.h"
#include "battle_actions.h"
#include "turn_state.h"
#include "native_memory.h"
#include "map_view.h"
#include "camera_state.h"
#include "camera_clip.h"
#include "game/Unk_02080440.h"
#include "game/rng.h"
#include "game/unit_stats.h"
#include <limits.h>
#include <string.h>
#include <stdio.h>
static PortTaskRuntime runtime;
static unsigned map_id;
static u32 pixels[256*192],repeated[256*192],hd[768*576+2];
MapUnit *Unit_Create(int,int,int);
void Map_RebuildUnitTiles(void);
static void dump(const char *corner){char path[100];FILE *f;snprintf(path,sizeof(path),"build/native/camera-map-%u-%s.ppm",map_id,corner);f=fopen(path,"wb");if(!f)return;fprintf(f,"P6\n256 192\n255\n");for(unsigned i=0;i<256*192;++i){u8 rgb[]={pixels[i]>>16,pixels[i]>>8,pixels[i]};fwrite(rgb,1,3,f);}fclose(f);}
void Map_LoadPredeployedUnits(void);
static void prepare(void){port_battle_prepare(map_id);}
#define CHECK(x) do{if(!(x)){fprintf(stderr,"Versus map %u line %d: %s\n",map_id,__LINE__,runtime.failed_callback?runtime.failed_callback:"assertion");return 1;}}while(0)
int main(void){
 for(map_id=1;map_id<=67;++map_id){
  if(port_campaign_map(map_id) || !port_battle_map_supported(map_id) || port_battle_map_players(map_id)!=2)continue;
  port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));
  port_battle_no_co_init();MAP_STATE->players[2].controller=1;Map_LoadPredeployedUnits();port_turn_start_battle();
  CHECK(!runtime.failed && MAP_STATE->unk_1c4->mapId==map_id && MAP_STATE->unk_1c4->playerCount==2);
  CHECK(!port_map_view_init());CHECK(!port_map_camera_draw(0,pixels));
  if(map_id==1){
   static const s32 views[5][12]={
    {4096,0,0,0,4040,-675,0,675,4040,-4096,3090,-6357},
    {4096,0,0,0,4040,-675,0,675,4040,-4096,2080,-6188},
    {4096,0,0,0,3837,-1433,0,1433,3837,-3072,2704,-5929},
    {4096,0,0,0,4095,-101,0,101,4095,-3584,2426,-5438},
    {4096,0,0,0,4095,-101,0,101,4095,-3072,2445,-4670}};
   unsigned seed=gRngState;
   {PortCameraVertex q[4]={{.w=2,.clip_x=1,.clip_y=-1,.clip_z=0},{.w=2,.clip_x=1,.clip_y=1,.clip_z=-4},{.w=2,.clip_x=-1,.clip_y=1,.clip_z=-4},{.w=2,.clip_x=-1,.clip_y=-1,.clip_z=0}};PortCameraClipVertex clipped[PORT_CAMERA_CLIP_VERTICES];
    unsigned count=port_camera_clip_quad(q,clipped);CHECK(count>=3);
    for(unsigned i=0;i<count;++i)CHECK(clipped[i].p.clip_z>=-clipped[i].p.w && clipped[i].u>=0 && clipped[i].u<=1 && clipped[i].v>=0 && clipped[i].v<=1);
    for(unsigned i=0;i<4;++i)q[i].clip_z=-4;
    CHECK(!port_camera_clip_quad(q,clipped));
    for(unsigned i=0;i<4;++i)q[i].clip_z=4;
    CHECK(!port_camera_clip_quad(q,clipped));
    for(unsigned i=0;i<4;++i){q[i].clip_z=0;q[i].clip_x+=2;}
    CHECK(port_camera_clip_quad(q,clipped)>=3);
   }
   for(unsigned preset=0;preset<5;++preset){CHECK(!port_camera_preset(preset));MAP_STATE->unk_1c4->scrollX=MAP_STATE->unk_1c4->scrollY=0;port_camera_prepare(-1);
    CHECK(!memcmp(port_camera_data()->mtx43.m,views[preset],sizeof(views[preset])));
    for(unsigned y=0;y<port_camera_view_height();y+=2)for(unsigned x=0;x<port_camera_view_width();x+=2){PortCameraVertex at;double wx,wy;int tx,ty;
     port_camera_project(x*16+8,y*16+8,0,&at);CHECK(at.w>0);port_camera_ground(at.x,at.y,&wx,&wy);
     CHECK(wx>x*16+7.8 && wx<x*16+8.2 && wy>y*16+7.8 && wy<y*16+8.2);
     port_camera_tile_at((int)at.x,(int)at.y,&tx,&ty);CHECK(tx==(int)x && ty==(int)y);
    }
   }
   CHECK(!port_camera_preset(0));port_camera_prepare(-1);MAP_STATE->cursorX=2;MAP_STATE->cursorY=2;
   for(unsigned reverse=0;reverse<2;++reverse){s32 start=port_camera_data()->x;port_camera_pan(reverse,32);CHECK(port_camera_busy());
    port_map_camera_follow(0);port_camera_prepare(-1);CHECK(reverse?port_camera_data()->x==start:port_camera_data()->x!=start);
    for(unsigned tick=0;tick<33;++tick){port_map_camera_follow(0);port_camera_prepare(-1);}CHECK(!port_camera_busy());
   }
   CHECK(gRngState==seed);MAP_STATE->unk_1c4->scrollX=MAP_STATE->unk_1c4->scrollY=0;
   MAP_STATE->cursorX=8;MAP_STATE->cursorY=10;
   for(unsigned tick=1;tick<=4;++tick){port_map_camera_follow(0);CHECK(MAP_STATE->unk_1c4->scrollY==(int)tick*4);}
   CHECK(!port_camera_busy());
   MAP_STATE->unk_1c4->scrollY=0;MAP_STATE->cursorY=14;
   {static const int positions[]={4,12,20,27,33,38,42,45,47,48};
    for(unsigned tick=0;tick<sizeof(positions)/sizeof(positions[0]);++tick){port_map_camera_follow(0);CHECK(MAP_STATE->unk_1c4->scrollY==positions[tick]);}}
   CHECK(!port_camera_busy() && gRngState==seed);MAP_STATE->unk_1c4->scrollY=0;
  }

  {unsigned width=MAP_STATE->unk_1c4->mapWidth,height=MAP_STATE->unk_1c4->mapHeight;
   unsigned limit_x=width>16?width-16:0,limit_y=height>12?height-12:0,seed=gRngState;
   const unsigned corners[6][2]={{0,0},{width-1,0},{width-1,height-1},{0,height-1},{0,0},{width/2,height/2}};
   for(unsigned i=0;i<6;++i){int px,py;unsigned oldx,oldy;
    MAP_STATE->cursorX=corners[i][0];MAP_STATE->cursorY=corners[i][1];for(unsigned tick=0;tick<512;++tick){port_map_camera_follow(0);if(!port_camera_busy())break;}CHECK(!port_camera_busy());
    CHECK(MAP_STATE->unk_1c4->scrollX>=0 && (unsigned)MAP_STATE->unk_1c4->scrollX<=limit_x*16);
    CHECK(MAP_STATE->unk_1c4->scrollY>=0 && (unsigned)MAP_STATE->unk_1c4->scrollY<=limit_y*16);
    CHECK(!port_map_camera_draw(MAP_STATE->unk_1c4->scrollY/16,pixels));
    port_map_camera_point(MAP_STATE->cursorX*16+8,MAP_STATE->cursorY*16+8,&px,&py);
    CHECK(px>=0 && px<256 && py>=0 && py<192);
    CHECK(!port_map_camera_draw(MAP_STATE->unk_1c4->scrollY/16,repeated));CHECK(!memcmp(pixels,repeated,sizeof(pixels)) && gRngState==seed);
    if(map_id==1 || map_id==2 || map_id==18 || map_id==45){if(i==0)dump("top-left");if(i==2)dump("bottom-right");}
    oldx=MAP_STATE->unk_1c4->scrollX;oldy=MAP_STATE->unk_1c4->scrollY;
    MAP_STATE->cursorX=oldx/16+(width-oldx/16>8?8:0);MAP_STATE->cursorY=oldy/16+(height-oldy/16>6?6:0);
    port_map_camera_follow(0);CHECK((unsigned)MAP_STATE->unk_1c4->scrollX==oldx && (unsigned)MAP_STATE->unk_1c4->scrollY==oldy);
   }
   /* Explicit oversized and stale origins cannot scroll outside the map. */
   CHECK(!port_map_camera_draw(UINT_MAX,pixels) && port_map_camera_scroll_y()==limit_y);
   CHECK(!port_map_camera_draw(limit_y,repeated) && !memcmp(pixels,repeated,sizeof(pixels)));
   MAP_STATE->unk_1c4->scrollX=-16;CHECK(!port_map_camera_draw(0,pixels) && !port_map_camera_scroll_x());
   MAP_STATE->cursorX=width-1;MAP_STATE->cursorY=0;port_map_camera_follow(1);
   CHECK(!port_map_camera_draw(0,pixels));
   /* Perspective exposes a column to the left of a scrolled 16-tile view.
    * A unit anchored there must remain visible, rather than being culled. */
   if(limit_x){unsigned x=limit_x-1,y=2;int px,py;MapUnit *probe;
    MAP_STATE->unk_1c4->scrollX=limit_x*16;MAP_STATE->cursorX=limit_x+8;MAP_STATE->cursorY=y;
    CHECK(!port_map_camera_draw(0,pixels));port_map_camera_point(x*16+8,y*16+16,&px,&py);
    CHECK(px>=8 && px<248 && py>=16 && py<192);
    if(!MAP_STATE->mapTiles->unk_508[MAP_STATE->mapTiles->rowStart[y]+x]){
     probe=Unit_Create(x,y,UNIT_INFANTRY);CHECK(probe);Map_RebuildUnitTiles();
     CHECK(!port_map_camera_draw(0,repeated));CHECK(memcmp(pixels,repeated,sizeof(pixels)));
    }
   }
   CHECK(gRngState==seed);
   if(map_id==1 || map_id==2 || map_id==18 || map_id==45){CHECK(!port_map_camera_draw(0,pixels));hd[0]=0x12345678;hd[768*576+1]=0x87654321;CHECK(!port_map_camera_draw_hd(0,hd+1));CHECK(hd[0]==0x12345678 && hd[768*576+1]==0x87654321);CHECK(!port_map_camera_draw(0,repeated) && !memcmp(pixels,repeated,sizeof(pixels)));}
  }
  CHECK(!runtime.failed && port_turn_end());
  port_task_destroy_all(&runtime);port_memory_reset();
  printf("PASS: Two-player Versus map %u, terrain, deployment, camera corners/bounds/edge columns, repeat/RNG stability and turn\n",map_id);
 }
 return 0;
}

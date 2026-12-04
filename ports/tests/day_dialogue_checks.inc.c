#include "day_banner.h"
static int day_dialogue_checks(void){
 void port_front_event_text(unsigned,unsigned);int port_front_event_input(unsigned);int port_front_event_draw(u32*);void port_front_event_close(void);
 void port_feedback_marker_frame(u32*,unsigned,int,int,unsigned);
 port_campaign_reset();port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));CHECK(!port_map_view_init());
 /* A fresh process uses source Save_ResetProgress's Visual A; a deliberate
  * None is respected by the next rules initialization. */
 unsigned mode=gPlayRecords.visualMode;gPlayRecords.visualMode=VISUAL_NONE;CHECK(!port_task_start(&runtime,prepare));CHECK(MAP_STATE->visualMode==VISUAL_NONE);gPlayRecords.visualMode=VISUAL_A;CHECK(!port_task_start(&runtime,prepare));CHECK(MAP_STATE->visualMode==VISUAL_A);gPlayRecords.visualMode=mode;
 MAP_STATE->cursorX=6;MAP_STATE->cursorY=6;port_map_camera_follow(1);CHECK(!port_map_camera_draw_current(pixels));
 unsigned seed=gRngState;u32 white[256*192],red[256*192];memset(white,0,sizeof(white));memset(red,0,sizeof(red));port_feedback_marker_frame(white,0,96,96,7);port_feedback_marker_frame(red,28,96,96,7);
 unsigned r0=0,r1=0,w0=0;for(unsigned i=0;i<256*192;++i){w0+=white[i]==0xffffffff;r0+=white[i]==0xffff0000;r1+=red[i]==0xffff0000;}CHECK(w0 && r1>r0 && r1>10);CHECK(!port_map_camera_draw_current(pixels));port_feedback_marker_frame(pixels,28,96,96,7);dump("build/native/campaign-highlight-red.ppm");
 port_day_banner_enable(1);
 static const unsigned days[]={1,23,123};
 for(unsigned army=1;army<=5;army+=4)for(unsigned j=0;j<3;++j){MAP_STATE->players[MAP_STATE->currentPlayer].armyColour=army;MAP_STATE->day=days[j];port_day_banner_start();CHECK(port_day_banner_active());CHECK(!port_turn_end());unsigned total=0,held=0;
  while(port_day_banner_active()){CHECK(!port_map_camera_draw_current(pixels));CHECK(!port_day_banner_draw(pixels));++total;CHECK(total<150);if(port_day_banner_stage()==2 && !held++){char path[96];snprintf(path,sizeof(path),"build/native/day-banner-%u-%u.ppm",army,days[j]);dump(path);}}
  CHECK(total==112+j*12 && held && seed==gRngState);
 }
 port_day_banner_start();port_day_banner_input(0);port_day_banner_input(PAD_BUTTON_A);CHECK(!port_day_banner_active());port_day_banner_enable(0);
 /* Actual source messages and portrait alignment, with the WAIT cursor
  * following the last word rather than sitting at a fixed x coordinate. */
 CHECK(!port_front_init());
 static const unsigned ids[]={0x3d000009,0x3e000006,0x3d000005};
 for(unsigned k=0;k<3;++k){port_front_event_context(k==0?0:1,k==0?5:1);port_front_event_text(k==0?32:CO_RACHEL,ids[k]);unsigned done=0,guard=0;
  while(!done){CHECK(!port_front_event_input(PAD_BUTTON_A));int x,end,cx,cy;unsigned pages;port_front_event_layout(&x,&end,&cx,&cy,&pages);CHECK(x==(k==0?8:56) && end<cx && cx+8<=(k==0?208:256) && cy%144<=40 && pages<=4);if(k==0)CHECK(pages==2);for(unsigned i=0;i<256*192;++i)pixels[i]=0xff123456;CHECK(!port_front_event_draw(pixels));if(!guard){char path[96];snprintf(path,sizeof(path),"build/native/dialogue-wrapped-%u.ppm",k);dump(path);}done=port_front_event_input(PAD_BUTTON_A);CHECK(++guard<8);}
  port_front_event_close();
 }
 port_front_close();CHECK(!runtime.failed);puts("PASS: source red highlight pulse, Visual A defaults/explicit None, original allied and Black Hole day-banner callbacks for 1/2/3 digits, timing/skip/gameplay lock, bottom-screen top dialogue and cursor-safe word wrapping");return 0;
}

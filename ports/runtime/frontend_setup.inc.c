#include "native_battle_art.h"
/* Native Normal Battle setup using original wallpaper, mode font and icons. */
#include "co_state.h"
#include "weather_state.h"
#include "cutscene.h"
#include "game/player.h"
#include "game/co_data.h"
#include "game/icon.h"
#include "game/unlocks.h"
#include "game/skills.h"
#include "campaign_skills.h"
extern u8 port_co_palettes[CO_COUNT][32];
extern char port_co_battle_names[CO_COUNT][4];
void port_front_icon(u32 *,unsigned,int,int);
static unsigned setup_players(void){return versus_maps[versus_choice].players;}
static unsigned setup_pair_start(void){unsigned n=setup_players(),p=setup_row/6*2;return p>=n?(n-1)/2*2:p;}
static void setup_goal_bounds(unsigned *min,unsigned *max){
 extern s8 Ov000_gUrbanTerrain[];const VersusMap *m=&versus_maps[versus_choice];unsigned i,counts[5]={0},total=0,most=0;
 for(i=0;i<m->width*m->height;++i)if(Ov000_gUrbanTerrain[m->tiles[i]&31]){++total;++counts[m->tiles[i]>>5];}
 for(i=1;i<5;++i)if(counts[i]>most)most=counts[i];
 *max=total;*min=most+(most<total);
}
static void setup_validate_teams(void){unsigned i,other=0;for(i=1;i<setup_players();++i)other|=setup_team[i]!=setup_team[0];if(!other)setup_team[setup_players()-1]=(setup_team[0]+1)%4;}
static void setup_cycle_team(unsigned player){
 unsigned i,opponents;
 do{setup_team[player]=(setup_team[player]+1)%4;opponents=0;for(i=0;i<setup_players();++i)if(setup_team[i]!=setup_team[player])++opponents;}while(!opponents);
}
/* Retail BuildCoPickList order loaded from the first-run field data pack. */
#define setup_pick_order art_gCoPickOrder_u8
static unsigned setup_sets[4][2];
static int setup_skill_picker;
static unsigned setup_co_at(unsigned p,unsigned slot){return slot?setup_partner[p]:setup_co[p];}
static int setup_co_allowed(unsigned p,unsigned slot,unsigned co){
 if(!co)return slot && !versus_ds;
 return co<CO_COUNT && ((gGameFlagsMid.value[44+co/8]>>(co%8))&1) && co!=setup_co_at(p,!slot);
}
static unsigned setup_step_co(unsigned p,unsigned slot,unsigned co,int delta){
 unsigned n=ARRAY_COUNT(setup_pick_order)+1,i;
 for(i=0;i<n-1 && setup_pick_order[i]!=co;++i){}
 for(unsigned step=0;step<n;++step){i=(i+n+(delta<0?-1:1))%n;unsigned candidate=i==n-1?0:setup_pick_order[i];if(setup_co_allowed(p,slot,candidate))return candidate;}
 return co; /* A corrupt/empty unlock list must never hang the menu. */
}
static void shop_seed_flags(void);
static void shop_seed_co_flags(void);
static void setup_begin_cos(void){
 /* Older native saves may not have the retail unlock arrays yet. */
 unsigned have=0;for(unsigned i=44;i<48;++i)have|=gGameFlagsMid.value[i];
 if(!have){shop_seed_flags();shop_seed_co_flags();}
 static const unsigned fallback[4][2]={{CO_ANDY,CO_MAX},{CO_OLAF,CO_GRIT},{CO_EAGLE,CO_DRAKE},{CO_KANBEI,CO_SONJA}};
 setup_skill_picker=0;
 for(unsigned p=0;p<4;++p){
  if(!setup_co_allowed(p,0,setup_co[p]) || !setup_co_allowed(p,1,setup_partner[p])){setup_co[p]=fallback[p][0];setup_partner[p]=fallback[p][1];}
  if(!setup_co_allowed(p,0,setup_co[p]))setup_co[p]=setup_step_co(p,0,setup_co[p],1);
  if(!setup_co_allowed(p,1,setup_partner[p]))setup_partner[p]=setup_step_co(p,1,setup_partner[p],1);
  for(unsigned slot=0;slot<2;++slot)setup_sets[p][slot]=port_versus_skill_set(setup_co_at(p,slot),p+1);
 }
}
/* Retail IDs: controllers first, then the two CO buttons of each army. */
static unsigned setup_order_row(unsigned i){unsigned n=setup_players();return i<n?i*3+2:((i-n)/2)*3+(i-n)%2;}
static void setup_move_cursor(int delta){unsigned n=setup_players()*3,i;for(i=0;i<n && setup_order_row(i)!=setup_row;++i){}if(i==n)i=0;setup_row=setup_order_row((i+n+delta)%n);}
static void setup_step_set(int delta){if(setup_row<setup_players()*3 && setup_row%3<2){unsigned *set=&setup_sets[setup_row/3][setup_row%3];*set=(*set+4+delta)%4;port_unit_audio_effect(0x10002);}}
static void setup_change(int delta){
 setup_blocked=0;
 if(screen==PORT_FRONT_CO_SETUP){if(setup_row<setup_players()*3){unsigned p=setup_row/3,slot=setup_row%3;
  if(slot==2)setup_cpu[p]^=1;
  else {unsigned value=setup_step_co(p,slot,setup_co_at(p,slot),delta);
   if(slot)setup_partner[p]=value;else setup_co[p]=value;
  }
  port_unit_audio_effect(0x10002);
 }}
 else if(setup_row==0)setup_fog^=1;
 else if(setup_row==1)setup_weather=(setup_weather+5+delta)%5;
 else if(setup_row==2)setup_land=(setup_land+4+delta)%4;
 else if(setup_row==3){int funds=(int)setup_funds+delta*500;if(funds>=500 && funds<=9500)setup_funds=funds;}
 else if(setup_row==4){if(delta>0)setup_days=setup_days==99?0:setup_days==0?5:setup_days+1;else setup_days=setup_days==0?99:setup_days==5?0:setup_days-1;}
 else if(setup_row==5){unsigned min,max;setup_goal_bounds(&min,&max);if(!max)setup_goal=0;else if(delta>0)setup_goal=setup_goal==max?0:setup_goal<min?min:setup_goal+1;else setup_goal=setup_goal==0?max:setup_goal<=min?0:setup_goal-1;}
 else if(setup_row==6)setup_powers^=1;
 else if(setup_row==7)setup_visual=(setup_visual+5+delta)%5;
 else if(setup_row==8)setup_ai=(setup_ai+4+delta)%4;
}
static int setup_next(void) {
    if (screen == PORT_FRONT_CO_SETUP) {
        screen = PORT_FRONT_RULES;
        setup_row = 0;
        setup_blocked = 0;
        return PORT_FRONT_STAY;
    }
    if (!versus_ds) {
        return PORT_FRONT_LAUNCH_VERSUS;
    }
#ifdef AWDS_RETAIL_AI_INTEGRATION
    if (dual_layout) {
        return PORT_FRONT_LAUNCH_TWO_FRONTS;
    }
#endif
    setup_blocked = 1;
    return PORT_FRONT_STAY;
}
#include "campaign_skills.h"

static int force_rank_open_for(unsigned co,unsigned set);
static int force_rank_input(u16 pressed,u16 repeat);
static int force_rank_pointer(int x,int y);
static int force_rank_draw(u32 *pixels,int top);
static unsigned setup_skill_co(void)
{
 if(screen!=PORT_FRONT_CO_SETUP || setup_row>=setup_players()*3 ||
    setup_row%3==2)return 0;
 return setup_row%3?setup_partner[setup_row/3]:setup_co[setup_row/3];
}

static int setup_skill_available(void)
{
 return port_campaign_skill_rank(setup_skill_co())!=0;
}

static int setup_input(void){
 if(setup_skill_picker){
  if(force_rank_input(gKeypad->pressed,gKeypad->repeat))setup_skill_picker=0;
  return 0;
 }
 if(dual_layout && screen==PORT_FRONT_CO_SETUP){
  u16 pressed=gKeypad->pressed,repeat=gKeypad->repeat;
  if(pressed&PAD_BUTTON_B){screen=PORT_FRONT_MAPS;setup_row=0;return 0;}
  if(repeat&PAD_KEY_LEFT)setup_move_cursor(-1);
  if(repeat&PAD_KEY_RIGHT)setup_move_cursor(1);
  if(repeat&PAD_KEY_UP)setup_change(-1);
  if(repeat&PAD_KEY_DOWN)setup_change(1);
  if(GameFlag_IsSet(39)){
   if(pressed&PAD_BUTTON_L)setup_step_set(-1);
   if(pressed&PAD_BUTTON_R)setup_step_set(1);
  }
  if(pressed&(PAD_BUTTON_X|PAD_BUTTON_SELECT)){
   if(setup_skill_available())setup_skill_picker=force_rank_open_for(setup_skill_co(),setup_sets[setup_row/3][setup_row%3]);
   else port_unit_audio_effect(0x10009);
   return 0;
  }
  /* Preserve native team editing until the separate retail team page is ported. */
  if(pressed&PAD_BUTTON_Y)setup_cycle_team(setup_row/3);
  if(pressed&(PAD_BUTTON_A|PAD_BUTTON_START))return setup_next();
  return 0;
 }
 if((gKeypad->pressed&PAD_BUTTON_SELECT) && setup_skill_available()){
  setup_skill_picker=force_rank_open_for(setup_skill_co(),setup_sets[setup_row/3][setup_row%3]);
  return 0;
 }
 unsigned rows=screen==PORT_FRONT_CO_SETUP?setup_players()*3+1:10;
 if(gKeypad->pressed&PAD_BUTTON_B){screen=screen==PORT_FRONT_RULES?PORT_FRONT_CO_SETUP:PORT_FRONT_MAPS;setup_row=0;return 0;}
 if(screen==PORT_FRONT_CO_SETUP && (gKeypad->pressed&(PAD_BUTTON_L|PAD_BUTTON_R))){setup_row=(setup_pair_start()+2)%setup_players()*3;}
 if(screen==PORT_FRONT_CO_SETUP && (gKeypad->pressed&PAD_BUTTON_X))setup_cycle_team(setup_row<setup_players()*3?setup_row/3:0);
 if(gKeypad->repeat&PAD_KEY_DOWN)setup_row=(setup_row+1)%rows;
 if(gKeypad->repeat&PAD_KEY_UP)setup_row=(setup_row+rows-1)%rows;
 if(gKeypad->repeat&PAD_KEY_LEFT)setup_change(-1);
 if(gKeypad->repeat&PAD_KEY_RIGHT)setup_change(1);
 if(gKeypad->pressed&PAD_BUTTON_START)return setup_next();
 if(gKeypad->pressed&PAD_BUTTON_A){if(setup_row==rows-1)return setup_next();setup_change(1);}
 return 0;
}
static void setup_portrait(u32 *pixels,unsigned co,int x,int y){
 static u8 portraits[CO_COUNT][960],ready[CO_COUNT];char path[64];unsigned px,py;
 if(!co)return;
 if(!ready[co]){snprintf(path,sizeof(path),"syogun/%s",port_co_battle_names[co]);if(load(path,portraits[co],960,1))return;ready[co]=1;}
 for(py=0;py<48;++py)for(px=0;px<40;++px){unsigned at=((py/8)*5+px/8)*32+(py&7)*4+(px&7)/2,index=portraits[co][at]>>((px&1)*4)&15;if(index && x+(int)px>=0 && x+(int)px<256 && y+(int)py>=0 && y+(int)py<192)pixels[(y+py)*256+x+px]=colour(port_co_palettes[co],index);}
}
/* VsSetup_GetPanelTileX and original res_versus one-map panel. */
extern char port_co_medium_names[CO_COUNT][4];
static int setup_panel_x(unsigned p){return (int)(p*7+(setup_players()==4?1:setup_players()==3?5:9))*8;}
static u8 setup_panel_tiles[4096],setup_panel_resource[2092];static int setup_panel_ready;
static int setup_panels_load(void){size_t size,written,used;u8 *data=NULL;
 if(setup_panel_ready)return 0;
 if(read_file("ohashi/res_versus",&data,&size))return -1;
 if(size!=sizeof(setup_panel_resource) || port_lz77(data,size,setup_panel_tiles,sizeof(setup_panel_tiles),&written,&used) || written!=sizeof(setup_panel_tiles)){free(data);return -1;}
 memcpy(setup_panel_resource,data,size);free(data);setup_panel_ready=1;return 0;
}
static void setup_panel_at(u32 *pixels,unsigned army,int x,int summary){
 const u8 *block=setup_panel_resource+(summary?0x798:versus_ds?0x660:0x59c),*pal=setup_panel_resource+0x4fc+army*32;
 unsigned w=block[0]+1,h=block[1]+1,at=2,col;int row;
 for(row=(int)h-1;row>=0;--row)for(col=0;col<w;++col,at+=2){
  unsigned e=block[at]|block[at+1]<<8,t=e&1023,dx,dy;
  /* The army emblem occupies original panel rows 8/9, columns 2/3. */
  if(summary ? row<2 && (col==3 || col==4) : (row==6 || row==7) && (col==2 || col==3))t+=army*4;
  if((t+1)*32>sizeof(setup_panel_tiles))continue;
  for(dy=0;dy<8;++dy)for(dx=0;dx<8;++dx){unsigned sx=e&1024?7-dx:dx,sy=e&2048?7-dy:dy,index=(setup_panel_tiles[t*32+sy*4+sx/2]>>((sx&1)*4))&15;
   int px=x+(int)col*8+(int)dx,py=(summary?64:16)+row*8+(int)dy;
   if(index && px>=0 && px<256 && py>=0 && py<192)pixels[py*256+px]=colour(pal,index);
  }
 }
}
static void setup_panel(u32 *pixels,unsigned player,int summary)
{
 int x=summary?(int)(8*player+16-4*setup_players())*8:setup_panel_x(player);
 setup_panel_at(pixels,player,x,summary);
}

static void setup_medium(u32 *pixels,unsigned co,int x,int y){
 static u8 pictures[CO_COUNT][576],ready[CO_COUNT];char path[32];
 static const unsigned pieces[][5]={{0,0,16,32,0},{16,0,8,32,256},{0,32,16,16,384},{16,32,8,16,512}};
 if(!co)return;
 if(!ready[co]){snprintf(path,sizeof(path),"syogun/%s",port_co_medium_names[co]);if(load(path,pictures[co],576,1)){draw_failed=1;return;}ready[co]=1;}
 for(unsigned i=0;i<4;++i)sprite(pixels,x+(int)pieces[i][0],y+(int)pieces[i][1],pieces[i][2],pieces[i][3],pictures[co]+pieces[i][4],port_co_palettes[co]);
}
static void setup_draw_skills(u32 *pixels,int x,int y,unsigned co,unsigned set){
 ForceRankSet skills={0};selector_window(pixels,x,y,10,4);
 if(!co)return;
 unsigned slots=port_campaign_skill_slots(port_campaign_skill_rank(co));
 port_skill_read_for(co,set,skills);
 for(unsigned i=0;i<slots;++i){
  int px=x+8+16*i,py=y+8;
  for(unsigned tile=0;tile<4;++tile)sprite(pixels,px+(tile&1)*8,py+(tile/2)*8,8,8,map_frame_tiles+(21+tile)*32,ui_palette);
  if(skills[i]>=SKILL_RANK_BRUISER && skills[i]<SKILL_ID_COUNT){
   const u8 *tiles=force_rank_skill_icons+(skills[i]-SKILL_RANK_BRUISER+1)*128;
   for(unsigned tile=0;tile<4;++tile)sprite(pixels,px+(tile&1)*8,py+(tile/2)*8,8,8,tiles+tile*32,force_rank_skill_palette);
  }
 }
}
static void setup_arrow(u32 *pixels,int x,int y,int down){sprite(pixels,x,y,16,16,tp_icons2+(down?52:48)*32,common_palette);}
static int setup_dual_cos(u32 *pixels,int upper){
 unsigned p,co=setup_skill_co(),selected=setup_row%3<2?setup_sets[setup_row/3][setup_row%3]:0;
 int skills=GameFlag_IsSet(39);
 if(upper){
  mode_heading(pixels,versus_ds?0x7d000018:0x7d000017);
  if(skills)for(unsigned i=0;i<4;++i){int x=32+(i%2)*112,y=80+(i/2)*48;setup_draw_skills(pixels,x,y,co,i);port_front_icon(pixels,ICON_TEAM_LETTERS+i,x+32,y-8);}
  for(unsigned y=176;y<192;++y)for(unsigned x=0;x<256;++x)pixels[y*256+x]=0xff000000;
  port_ui_text(pixels,0,175,Text_Get(0x7f000000+(setup_row%3==2?0x19:0x18)),0xffffffff);return 0;
 }
 if(setup_panels_load())return -1;
 for(p=0;p<setup_players();++p){int x=setup_panel_x(p);setup_panel(pixels,p,0);
  if(versus_ds){setup_arrow(pixels,x+4,8,0);setup_arrow(pixels,x+4,40,1);setup_arrow(pixels,x+28,8,0);setup_arrow(pixels,x+28,40,1);port_front_icon(pixels,setup_cpu[p]?208:204+p,x+4,24);port_front_icon(pixels,208,x+28,24);}
  else {setup_arrow(pixels,x+16,8,0);setup_arrow(pixels,x+16,40,1);port_front_icon(pixels,setup_cpu[p]?208:204+p,x+16,24);}
  setup_arrow(pixels,x+4,64,0);setup_arrow(pixels,x+28,64,0);
  setup_arrow(pixels,x+4,128,1);setup_arrow(pixels,x+28,128,1);
  setup_frame(pixels,x,80);
  setup_medium(pixels,setup_co[p],x,80);setup_medium(pixels,setup_partner[p],x+24,80);
  if(setup_row/3==p && setup_row<setup_players()*3){int left=x+(setup_row%3==1?24:0),top=setup_row%3==2?24:80,w=setup_row%3==2?16:24,h=setup_row%3==2?16:48;
   if(setup_row%3==2)left=x+(versus_ds?4:16);
   corner(pixels,left-3,top-3,0,0);corner(pixels,left+w-5,top-3,1,0);corner(pixels,left-3,top+h-5,0,1);corner(pixels,left+w-5,top+h-5,1,1);
  }
 }
 if(skills){
  setup_draw_skills(pixels,80,152,co,selected);
  for(unsigned i=0;i<4;++i)port_front_icon(pixels,(setup_row%3<2 && selected==i?ICON_TEAM_LETTERS:ICON_TEAM_LETTERS_GREY)+i,88+i*16,144);
  sprite(pixels,56,152,32,32,tp_icons+3*512,common_palette);sprite(pixels,152,152,32,32,tp_icons+4*512,common_palette);
  sprite(pixels,224,96,32,32,tp_icons+512,common_palette);
 }
 sprite(pixels,224,128,32,32,common_controls+1024,common_palette);back_button(pixels);return draw_failed?-1:0;
}
static const u8 *const setting_x = art_gVsSetupSettingRowX_u8;
static const u8 *const setting_y = art_gVsSetupSettingRowY_u8;
void port_front_settings_arrow(u32 *pixels,int x,int y,int down)
{
 sprite(pixels,x,y,16,16,tp_icons2+(down?52:48)*32,common_palette);
}

typedef struct SetupSettingsView {
 unsigned fog,weather,land,funds,days,goal,powers,visual,ai;
} SetupSettingsView;

static void setup_draw_setting(u32 *pixels,unsigned row,SetupSettingsView view,int arrows)
{
 const int x=setting_x[row];
 const int y=setting_y[row]+(dual_layout?0:8);
 static const unsigned weather_icons[]={305,307,306,308,304};
 const unsigned icons[]={
  view.fog?289:290,weather_icons[view.weather],309+view.land,290,290,290,
  view.powers?289:290,290+view.visual,313+view.ai
 };
 port_front_icon(pixels,295+row,x,y);
 port_front_icon(pixels,280+row,x,y);
 unsigned value=row==3?view.funds:row==4?view.days:row==5?view.goal:0;
 if(value){
  char digits[12];
  int count=snprintf(digits,sizeof(digits),"%u",value);
  int left=x+8*((row==3?4:3)-count);
  for(int digit=0;digit<count;++digit)
   port_front_icon(pixels,317+(unsigned)(digits[digit]-'0'),left+digit*8,y+16);
 }else{
  int inset=row==1 || row==2 || row==8;
  port_front_icon(pixels,icons[row],x+inset*8,y+(inset?14:16));
 }
 if(arrows){
  port_front_settings_arrow(pixels,x+8,y-16,0);
  port_front_settings_arrow(pixels,x+8,y+32,1);
 }
}

void port_front_roster_arrow(u32 *pixels,int x,int y,int down)
{
 if(!loaded && extra_resources())return;
 sprite(pixels,x,y,32,32,tp_icons2+(down?16:0)*32,common_palette);
}

int port_front_battle_rules(u32 *pixels,int upper,unsigned selected)
{
 if(!loaded && extra_resources())return -1;
 if(map_background(pixels,upper))return -1;
 const Unk_02080440_48 *battle=MAP_STATE;
 const SetupSettingsView view={
  battle->unk_1c4->fog,battle->unk_1c4->randomWeather?4:battle->unk_1c4->defaultWeather&3,
  battle->unk_1c4->tileset&3,(unsigned)battle->fundsPerProperty%10000,
  battle->dayLimit,battle->propertyGoal,battle->coEffectsOn,battle->visualMode%5,battle->unk_8c&3
 };
 if(upper){
  mode_heading(pixels,battle->secondMapId?0x7d000018:0x7d000017);
  if(setup_panels_load())return -1;
  unsigned count=battle->unk_1c4->playerCount;
  for(unsigned p=0;p<count && p<4;++p){
   const Player *player=&battle->players[p+1];
   unsigned army=player->armyColour;
   if(!army || army>5)army=p+1;
   int x=(int)(8*p+16-4*count)*8;
   setup_panel_at(pixels,army-1,x,1);
   if((player->front.id&CO_ID_MASK)<CO_COUNT)setup_medium(pixels,player->front.id&CO_ID_MASK,x+8,80);
   if((player->back.id&CO_ID_MASK)<CO_COUNT)setup_medium(pixels,player->back.id&CO_ID_MASK,x+32,80);
   setup_frame(pixels,x+8,80);
   port_front_icon(pixels,player->controller==PLAYER_CONTROLLER_AI?208:204+p,x+24,56);
  }
  static const unsigned weather_help[]={28,30,29,31,27};
  const unsigned help[]={26,weather_help[view.weather],32+view.land,36,37,38,39,40+view.visual,45+view.ai};
  for(unsigned y=174;y<192;++y)
   for(unsigned x=0;x<256;++x)pixels[y*256+x]=0xff000000;
  clipped_name(pixels,4,175,248,Text_Get(0x7f000000+help[selected]),0xffffffff);
 }else{
  for(unsigned row=0;row<ARRAY_COUNT(art_gVsSetupSettingRowX_u8);++row)setup_draw_setting(pixels,row,view,0);
  int x=setting_x[selected],y=setting_y[selected]+(dual_layout?0:8);
  corner(pixels,x-2,y-2,0,0);
  corner(pixels,x+26,y-2,1,0);
  back_button(pixels);
 }
 return 0;
}

static int setup_draw(u32 *pixels,int upper){
 unsigned p,y;char line[64];
 if(setup_skill_picker)return force_rank_draw(pixels,upper);
 if(map_background(pixels,upper))return -1;
 if(dual_layout && screen==PORT_FRONT_CO_SETUP)return setup_dual_cos(pixels,upper);
 if(upper){mode_heading(pixels,versus_ds?0x7d000018:0x7d000017);
  if(setup_panels_load())return -1;
  for(p=0;p<setup_players();++p){
   int x=(int)(8*p+17-4*setup_players())*8;
   setup_panel(pixels,p,1);
   setup_medium(pixels,setup_co[p],x,80);
   setup_medium(pixels,setup_partner[p],x+24,80);
   setup_frame(pixels,x,80);
   port_front_icon(pixels,setup_cpu[p]?208:204+p,x+16,56);
  }
  for(y=174;y<192;++y)memset(pixels+y*256,0,256*sizeof(u32));
  if(screen==PORT_FRONT_CO_SETUP)port_ui_text(pixels,4,175,setup_players()>2?"Q/E: Armies  C: Team  Z: CO/control":"Choose CO/control. C: Change team",0xffffffff);
  else {unsigned ref=setup_row==0?0:setup_row==1?(setup_weather==4?1:setup_weather==0?2:setup_weather==1?3:setup_weather==2?4:5):setup_row==2?6+setup_land:setup_row==3?10:setup_row==4?11:setup_row==5?12:setup_row==6?13:setup_row==7?14+setup_visual:19+setup_ai;clipped_name(pixels,4,175,248,setup_blocked?"DS Battle requires dual display and retail CPU.":setup_row==9?(versus_ds?"Start this DS Battle":"Start this Normal Battle"):(const char *)Text_Get(0x7f000000+ref),0xffffffff);}return 0;}
 if(!dual_layout)port_ui_text(pixels,4,0,"NORMAL BATTLE",0xff152415);
 if(screen==PORT_FRONT_CO_SETUP){
  for(p=setup_pair_start();p<setup_players() && p<setup_pair_start()+2;++p){unsigned row=p*3;int x=8+(int)(p%2)*112;
   snprintf(line,sizeof(line),"Team %u [C]",setup_team[p]+1);port_ui_text(pixels,x+4,4,line,0xff152415);
   selector_window(pixels,x,48,12,14);port_front_icon(pixels,setup_cpu[p]?208:204+p,x+32,24);
   port_ui_text(pixels,x+4,52,"Front",0xff152415);port_ui_text(pixels,x+52,52,"Tag",0xff152415);
   setup_portrait(pixels,setup_co[p],x+4,76);setup_portrait(pixels,setup_partner[p],x+48,76);
   clipped_name(pixels,x+2,130,44,setup_co[p]?(const char *)Text_Get(gCoTable[setup_co[p]].name.id):"No CO",0xff152415);
   clipped_name(pixels,x+48,130,44,setup_partner[p]?(const char *)Text_Get(gCoTable[setup_partner[p]].name.id):"None",0xff152415);
   if(setup_row>=row && setup_row<row+3){int left=x+(setup_row==row+1?46:0),top=setup_row==row+2?22:70;
    corner(pixels,left,top,0,0);corner(pixels,left+(setup_row==row+2?94:46),top,1,0);}
  }
  if(setup_skill_available())port_ui_text(pixels,12,148,"P: Skills",0xff162221);
  port_ui_text(pixels,48,166,"Next: Match Options",setup_row==setup_players()*3?0xffd62828:0xff152415);
 }else{
  SetupSettingsView view={setup_fog,setup_weather,setup_land,setup_funds,
                          setup_days,setup_goal,setup_powers,setup_visual,setup_ai};
  for(p=0;p<ARRAY_COUNT(art_gVsSetupSettingRowX_u8);++p)setup_draw_setting(pixels,p,view,1);
  if (setup_row<ARRAY_COUNT(art_gVsSetupSettingRowX_u8)) {
   int x=setting_x[setup_row],y=setting_y[setup_row]+(dual_layout?0:8);
   corner(pixels,x-2,y-2,0,0);
   corner(pixels,x+26,y-2,1,0);
  }
  sprite(pixels,224,128,32,32,common_controls+1024,common_palette);
 }

 back_button(pixels);return 0;
}
unsigned port_front_setup_cpu(unsigned p){return p>=1 && p<=4?setup_cpu[p-1]:0;}
static void setup_commit_skill_sets(void){
 /* Commit only when starting the match; cancelling setup leaves saved indexes intact. */
 for(unsigned p=0;p<setup_players();++p)for(unsigned slot=0;slot<2;++slot){
  unsigned co=setup_co_at(p,slot);if(co && co<CO_COUNT){unsigned shift=p*2;gPlayRecords.coRecords[co].forceRankSetByPlayer=(gPlayRecords.coRecords[co].forceRankSetByPlayer&~(3u<<shift))|(setup_sets[p][slot]<<shift);}
 }
 if(!port_versus_progress_save_set_indices())port_diagnostic("Versus: could not persist selected skill sets");
}
static void setup_apply_current(unsigned front){
 unsigned p;void Map_CountPlayerProperties(void);int old_income=MAP_STATE->players[1].unk_08;
 for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p){port_co_set_pair(p,versus_ds && front?setup_partner[p-1]:setup_co[p-1],versus_ds?0:setup_partner[p-1]);MAP_STATE->players[p].controller=(versus_ds && front) || setup_cpu[p-1]?PLAYER_CONTROLLER_AI:PLAYER_CONTROLLER_HUMAN;MAP_STATE->slotControllers[p]=MAP_STATE->players[p].controller;MAP_STATE->players[p].aiBehaviour=setup_ai;MAP_STATE->players[p].team=MAP_STATE->team[p]=setup_team[p-1];}
 for(p=MAP_STATE->unk_1c4->playerCount+1;p<ARMY_SLOT_COUNT;++p)MAP_STATE->players[p].controller=MAP_STATE->slotControllers[p]=PLAYER_CONTROLLER_NONE;
 MAP_STATE->unk_8c=setup_ai;
 MAP_STATE->coEffectsOn=setup_powers;MAP_STATE->unk_5c=setup_powers;
 MAP_STATE->unk_1c4->tileset=setup_land;MAP_STATE->dayLimit=setup_days;MAP_STATE->propertyGoal=setup_goal;
 MAP_STATE->unk_1c4->fog=setup_fog;port_weather_configure(setup_weather);
 for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p){
  port_versus_skill_apply(p,0);
  if(!versus_ds)port_versus_skill_apply(p,1);
 }
 port_co_refresh();
 MAP_STATE->fundsPerProperty=setup_funds;Map_CountPlayerProperties();if(!versus_ds)MAP_STATE->players[1].funds+=MAP_STATE->players[1].unk_08-old_income;
 {void Map_RebuildUnitTiles(void);Map_RebuildUnitTiles();}
 MAP_STATE->visualMode=setup_visual;gPlayRecords.visualMode=setup_visual;
 port_cutscene_enable(setup_visual!=VISUAL_NONE);
 if(!versus_ds && port_map_view_init())port_task_fault("selected land graphics could not be loaded");
}

unsigned port_front_setup_co(unsigned p,unsigned slot){return p>=1 && p<=4 && slot<2?(slot?setup_partner[p-1]:setup_co[p-1]):0;}

unsigned port_front_setup_skill_set(unsigned p,unsigned slot){return p>=1 && p<=4 && slot<2?setup_sets[p-1][slot]:0;}

unsigned port_front_setup_weather(void){return setup_weather;}

unsigned port_front_setup_ai(void){return setup_ai;}

unsigned port_front_map_players(void){return setup_players();}
unsigned port_front_setup_option(unsigned row){unsigned values[]={setup_fog,setup_weather,setup_land,setup_funds,setup_days,setup_goal,setup_powers,setup_visual,setup_ai};return row<9?values[row]:0;}

static int setup_click(int x,int y){
 if(setup_skill_picker){
  if(force_rank_pointer(x,y))setup_skill_picker=0;
  return 0;
 }
 if(dual_layout && screen==PORT_FRONT_CO_SETUP){
  if(x>=224 && y>=160){screen=PORT_FRONT_MAPS;setup_row=0;return 0;}
  if(x>=224 && y>=128)return setup_next();
  if(GameFlag_IsSet(39)){
   if(x>=224 && y>=96 && y<128){if(setup_skill_available())setup_skill_picker=force_rank_open_for(setup_skill_co(),setup_sets[setup_row/3][setup_row%3]);return 0;}
   if(y>=152 && y<184 && x>=56 && x<88){setup_step_set(-1);return 0;}
   if(y>=152 && y<184 && x>=152 && x<184){setup_step_set(1);return 0;}
  }
  for(unsigned p=0;p<setup_players();++p){int left=setup_panel_x(p);if(x>=left && x<left+48){
   if(y>=8 && y<56){setup_row=p*3+2;if(y<24 || y>=40)setup_change(1);return 0;}
   if(y>=64 && y<144){setup_row=p*3+(x>=left+24);if(y<80 || y>=128)setup_change(y<80?-1:1);return 0;}
  }}return 0;
 }
 if(x>=8 && x<104 && y>=144 && y<160 && setup_skill_available()){
  setup_skill_picker=force_rank_open_for(setup_skill_co(),setup_sets[setup_row/3][setup_row%3]);return 0;
 }
 if(x>=224 && y>=160){screen=screen==PORT_FRONT_RULES?PORT_FRONT_CO_SETUP:PORT_FRONT_MAPS;setup_row=0;return 0;}
 if(x>=224 && y>=128)return setup_next();
 if(screen==PORT_FRONT_CO_SETUP){unsigned p=setup_pair_start()+(x>=112);if(y<20 && p<setup_players()){setup_cycle_team(p);return 0;}if(y>=160)setup_row=setup_players()*3;else if(p<setup_players())setup_row=p*3+(y<44?2:((x-(p%2?120:8))>=48?1:0));}
 else {
  for(unsigned row=0;row<ARRAY_COUNT(art_gVsSetupSettingRowX_u8);++row){
   int left=setting_x[row],top=setting_y[row]+(dual_layout?0:8);
   if(x>=left+8 && x<left+24 && y>=top-16 && y<top+48 &&
       (y<top || y>=top+32)){
    setup_row=row;
    setup_change(y<top?1:-1);
    return 0;
   }
   if(x>=left && x<left+32 && y>=top && y<top+32){
    setup_row=row;
    setup_change(x<left+16?-1:1);
    return 0;
   }
  }
  return 0;
 }
 if((screen==PORT_FRONT_CO_SETUP && setup_row==setup_players()*3) || (screen==PORT_FRONT_RULES && setup_row==9))return setup_next();
 setup_change(x%72<36?-1:1);return 0;
}

void port_front_apply_setup(void){setup_commit_skill_sets();setup_apply_current(0);}
int port_front_prepare_two_maps(void){
 if(!versus_ds || !ds_first_map || !port_battle_versus_ds_map(ds_first_map) || !port_battle_versus_ds_map(port_front_second_map()))return 0;
 if(port_battle_prepare_two_maps(ds_first_map,port_front_second_map()))return 0;
 setup_commit_skill_sets();
 /* Setting a CO pair clears both shared lent-skill slots. Preserve the
  * first battlefield's slot while initialising the second battlefield. */
 extern BattleSaveSkillSet data_022a72c8[ARMY_SLOT_COUNT][PLAYER_CO_COUNT];
 BattleSaveSkillSet first[ARMY_SLOT_COUNT];
 data_027c0284=0;setup_apply_current(0);
 for(unsigned p=1;p<ARMY_SLOT_COUNT;++p)first[p]=data_022a72c8[p][0];
 data_027c0284=1;setup_apply_current(1);
 for(unsigned p=1;p<ARMY_SLOT_COUNT;++p)data_022a72c8[p][0]=first[p];
 data_027c0284=0;
 if(port_map_view_init_pair())port_task_fault("selected DS map graphics could not be loaded");
 return PortTask_IsHalted()?0:1;
}

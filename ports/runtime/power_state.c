/* Native lifecycle around original CO tables and charge/cost/stat helpers. */
#include "task_runtime.h"
#include "power_state.h"
#include "weather_state.h"
#include "game/weather.h"
#include "co_state.h"
#include "battle_actions.h"
#include "cutscene.h"
#include "match_state.h"
#include "battle_menu.h"
#include "unit_audio.h"
#include "game/co_data.h"
#include "game/unit_stats.h"
#include "game/play_records.h"
#include "game/skills.h"
#include <stdio.h>
#include <string.h>
#ifdef AWDS_NATIVE
extern s8 Ov000_gUrbanTerrain[32];
#else
s8 Ov000_gUrbanTerrain[]={
#include "data/ov000/Ov000_gUrbanTerrain.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern s8 Ov000_gGroundDeployTerrain[32];
#else
s8 Ov000_gGroundDeployTerrain[]={
#include "data/ov000/Ov000_gGroundDeployTerrain.inc.c"
};
#endif
void port_power_reset(void){
 MAP_STATE->sidePanelX=0;
 MAP_STATE->sidePanelRight=0;
 port_power_present_reset();
}
void CoNoPower(void){}
void HachiFlash(void){port_unit_audio_effect(222);}
void SonjaFlash(void){}
void WarBonds(void){}
void Player_EndPower(int);
int PowerStarCharge(int,int),CoPowerCost(int,int),SuperPowerCost(int,int);
void CountPowerUse(int),SpendPowerCharge(int,int);
BOOL CanUseCoPowerStrict(int,int),CanUseSuperPower(int,int);
void Map_RebuildUnitTiles(void);
void Unit_DamageAtTile(int,int,int);
void port_co_unavailable(void);
u32 MainLoop_GetFrameCount(void);
enum PowerFieldEffect { FIELD_HIGHLIGHT, FIELD_MISSILE, FIELD_BOLT };
static void power_field_begin(unsigned co,unsigned block);
static void power_field_add(unsigned x,unsigned y,enum PowerFieldEffect kind);
static void power_field_end(void);

static void global_damage(int damage,int heal,int halve){
 unsigned p,i,player=MAP_STATE->currentPlayer;
 for(p=1;p<=MAP_STATE->unk_1c4->playerCount;++p)for(i=(p-1)*64+1;i<(p-1)*64+51;++i){
  MapUnit *u=&MAP_STATE->units[i];if(!u->type || (u->flags&MAP_UNIT_CARRIED) || Ov000_gUnitStats[u->type].unitClass==UNIT_CLASS_ALL)continue;
  if(p==player){
   if(heal) {
    u->hp=u->hp+heal>100?100:u->hp+heal;
    power_field_add(u->x,u->y,FIELD_HIGHLIGHT);
   }
  } else if(MAP_STATE->players[p].team!=MAP_STATE->players[player].team) {
   Unit_DamageAtTile(u->x,u->y,damage);
   if(halve)u->fuel/=2;
   power_field_add(u->x,u->y,FIELD_HIGHLIGHT);
  }
 }
}
/* Original damage/heal rules; the retail task/camera effects are separate. */
void BlackWave(void){global_damage(10,10,0);}
void BlackStorm(void){global_damage(20,20,0);}
/* Apply weather for each army using the original one/two-day countdown rule. */
void Blizzard(void){port_weather_power(WEATHER_POWER_SNOW);}
void WinterFury(void){global_damage(20,0,0);port_weather_power(WEATHER_POWER_SNOW);}
void Tsunami(void){global_damage(10,0,1);}
void Typhoon(void){global_damage(20,0,1);port_weather_power(WEATHER_RAIN);}
void GoldRush(void){Player *p=&MAP_STATE->players[MAP_STATE->currentPlayer];p->funds+=p->funds/2;if(p->funds>999999)p->funds=999999;}
#include "power_effects.inc.c"
int port_power_supported(unsigned co,unsigned power){
 CoPowerFunc f;
 if(!co || co>=CO_COUNT || power<POWER_CO || power>POWER_SUPER || (power==POWER_CO && !gCoTable[co].powerStars))return 0;
 f=gCoTable[co].blocks[power].activate;
 return f && f!=port_co_unavailable;
}
int port_power_can_activate(unsigned power){
 unsigned p=MAP_STATE->currentPlayer,co=MAP_STATE->players[p].front.id&CO_ID_MASK;
 if(!MAP_STATE->coEffectsOn || !MAP_STATE->unk_5c || port_match_finished() || port_cutscene_active() || port_power_present_active() || port_battle_selection_active() || !port_power_supported(co,power))return 0;
 return power==POWER_CO?CanUseCoPowerStrict(p,0):CanUseSuperPower(p,0);
}
int port_power_can_tag(void){
 unsigned player=MAP_STATE->currentPlayer;Player *p=&MAP_STATE->players[player];
 return p->back.id && port_power_can_activate(POWER_SUPER) && CanUseSuperPower(player,1) && port_power_supported(p->back.id&CO_ID_MASK,POWER_SUPER);
}
int port_power_activate(unsigned power){
 unsigned player=MAP_STATE->currentPlayer,i;Player *p=&MAP_STATE->players[player];CoPowerBlock *block;
 if(power==3){if(!port_power_can_tag())return 0;p->tagPowerHalf=TAG_POWER_FRONT;if(p->controller==PLAYER_CONTROLLER_HUMAN && gPlayRecords.tagPowersActivated<999999)++gPlayRecords.tagPowersActivated;return port_power_activate(POWER_SUPER);}
 if(!port_power_can_activate(power))return 0;
 /* Original ActivatePower counts the use before SpendPowerCharge. */
 CountPowerUse(player);SpendPowerCharge(player,power);p->front.powerReady=0;
 p->front.unk_12=power;block=&gCoTable[p->front.id&CO_ID_MASK].blocks[power];
 power_field_begin(p->front.id&CO_ID_MASK,power);
 block->activate();if(block->calcBonus)block->calcBonus();
 for (i=(player-1)*64+1;i<(player-1)*64+51;++i) {
  MapUnit *unit=&MAP_STATE->units[i];
  if (!unit->type || !block->affectsUnit || !block->unitBonus || !block->affectsUnit(unit))
   continue;
  block->unitBonus(unit);
  if (!(unit->flags&MAP_UNIT_CARRIED)) power_field_add(unit->x,unit->y,FIELD_HIGHLIGHT);
 }
 power_field_end();
 p->front.powerState=power;port_co_refresh();Map_RebuildUnitTiles();
 if(p->controller==PLAYER_CONTROLLER_HUMAN && !p->tagPowerHalf){u32 *count=power==POWER_CO?&gPlayRecords.coPowersActivated:&gPlayRecords.superPowersActivated;if(*count<999999)++*count;}
 port_power_present_start();
 port_unit_audio_effect(p->tagPowerHalf?189:power==POWER_CO?186:187);return !PortTask_IsHalted();
}
static void add_charge(unsigned player,unsigned slot,unsigned amount){
 Player *p=&MAP_STATE->players[player];PlayerCo *co=slot?&p->back:&p->front;unsigned limit;
 if(!co->id || p->front.powerState || !MAP_STATE->coEffectsOn || !MAP_STATE->unk_5c)return;
 if(CheckSkillsEquipped(p->skills[slot],SKILL_RANK_STAR_POWER))amount=amount*110/100;
 limit=SuperPowerCost(player,slot);co->charge=co->charge+amount>limit?limit:co->charge+amount;
 if(!slot){unsigned ready=CanUseSuperPower(player,0)?2:CanUseCoPowerStrict(player,0)?1:0;if(ready>co->powerReady){co->powerReady=ready;port_unit_audio_effect(ready==2?185:184);}}
}
void port_power_charge_battle(MapUnit *a,MapUnit *b,Combatant *ca,Combatant *cb){
 unsigned pa=(a-MAP_STATE->units)/64+1,pb=(b-MAP_STATE->units)/64+1;
 unsigned la=((a->hp+9)/10-(ca->hp+9)/10)*Ov000_gUnitStats[a->type].chargePerHp;
 unsigned lb=((b->hp+9)/10-(cb->hp+9)/10)*Ov000_gUnitStats[b->type].chargePerHp;
 add_charge(pa,0,la+(lb>>1));add_charge(pb,0,lb+(la>>1));
 add_charge(pa,1,(la+(lb>>1))>>1);add_charge(pb,1,(lb+(la>>1))>>1);
}
void port_power_refresh_units(void){
 void Player_RefreshUnits(void);unsigned i,base=MAP_STATE->currentUnitBase;u8 paralysed[51];
 for(i=1;i<=50;++i)paralysed[i]=(MAP_STATE->units[base+i].flags&MAP_UNIT_PARALYSED)!=0;
 Player_RefreshUnits();
 for(i=1;i<=50;++i)if(paralysed[i] && MAP_STATE->units[base+i].type && !(MAP_STATE->units[base+i].flags&MAP_UNIT_CARRIED))MAP_STATE->units[base+i].flags|=MAP_UNIT_PARALYSED|MAP_UNIT_WAITED;
}
void port_power_start_turn(void){Player_EndPower(MAP_STATE->currentPlayer); }
#include "native_presentation.h"
extern u8 port_co_faces[CO_COUNT-1][256],port_co_palettes[CO_COUNT][32];
static u32 colour(const u8 *p,unsigned n){unsigned c=p[n*2]|p[n*2+1]<<8;return 0xff000000|((c&31)*255/31<<16)|((c>>5&31)*255/31<<8)|((c>>10&31)*255/31);}
static void piece(u32 *pixels,const u8 *tiles,unsigned size,const u8 *pal,const u8 *oam,unsigned base,int x,int y){
 static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 unsigned i,count=oam[0]|oam[1]<<8;
 for(i=0;i<count;++i){unsigned a=oam[2+i*6]|oam[3+i*6]<<8,b=oam[4+i*6]|oam[5+i*6]<<8,c=oam[6+i*6]|oam[7+i*6]<<8,shape=a>>14,sz=b>>14,dx,dy,w,h;int ox=(b&511),oy=a&255;
  if(shape>2)continue;
  if(ox>=256)ox-=512;
  if(oy>=128)oy-=256;
  w=widths[shape][sz];h=heights[shape][sz];
  for(dy=0;dy<h;++dy)for(dx=0;dx<w;++dx){unsigned sx=b&0x1000?w-1-dx:dx,sy=b&0x2000?h-1-dy:dy,at=(base+(c&1023)+(sy/8)*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2,ink;int px=x+ox+dx,py=y+oy+dy;
   if(at>=size || px<0||px>=256||py<0||py>=192)continue;
   ink=tiles[at]>>((sx&1)*4)&15;if(ink)pixels[py*256+px]=colour(pal,ink);
  }
 }
}
#include "power_presentation.inc.c"
static void bottom_funds(u32 *,unsigned,int,int,int);
static void draw_power_panel(u32 *pixels,unsigned player,int x,int y,int funds,int right){
 const u8 *frame=right?power_frame_right:power_frame;
 const u8 *portrait=right?power_face_right_oam:power_face_oam;
 const int portrait_x=x+(right?32:0);
 unsigned slot;u8 pal[32];Player *p=&MAP_STATE->players[player];
 /* Funds are list-0 OAM in retail and must remain above the panel's
  * lower frame. Portraits/meters draw last to preserve the slight overlap. */
 memcpy(pal,power_palettes+((p->armyColour?p->armyColour:player)-1)%5*32,32);
 for(slot=0;slot<2;++slot){PlayerCo *c=slot?&p->back:&p->front;
  if(c->id&CO_ID_MASK)piece(pixels,power_tiles,sizeof(power_tiles),pal,frame,0,x,y+slot*20);
 }
 if(funds)bottom_funds(pixels,player,x,y,right);
 memcpy(pal,power_palettes+((p->armyColour?p->armyColour:player)-1)%5*32,32);
 {const u8 *cycle=(CanUseCoPowerStrict(player,0)?power_ready_colours:power_idle_colours)+((MainLoop_GetFrameCount()>>2)&15)*2;pal[30]=cycle[0];pal[31]=cycle[1];}
 for(slot=0;slot<2;++slot){PlayerCo *c=slot?&p->back:&p->front;unsigned co=c->id&CO_ID_MASK,i,charge=c->charge,star=PowerStarCharge(player,slot),cop,super;int yy=y+slot*20;
  if(!co)continue;
  piece(pixels,port_co_faces[co-1],256,port_co_palettes[co],portrait,0,portrait_x,yy);
  /* The original PowerPanelLeft/Right_Draw checks PowerMeter_IsShown
   * after the portrait. Tutorial scripts clear unk_5c on Normal M1–4. */
  if(!MAP_STATE->unk_5c || !star)continue;
  if(slot && p->tagPowerHalf==TAG_POWER_BACK)continue;
  if(!slot && c->powerState){if(p->tagPowerHalf){piece(pixels,power_tiles,sizeof(power_tiles),pal,power_tag_oam,56,x+(right?-32:32),yy);continue;}piece(pixels,power_tiles,sizeof(power_tiles),pal,c->powerState==POWER_CO?power_active_oam:power_super_active_oam,c->powerState==POWER_CO?32:42,x+(right?(c->powerState==POWER_CO?-8:-24):32),yy);continue;}
  cop=gCoTable[co].powerStars;super=gCoTable[co].superStars;
  for(i=0;i<super;++i){unsigned fill=charge>=star?3:(charge/(star/4)>=3?2:charge/(star/4));int bob=c->charge>=super*star?power_bounce[(MainLoop_GetFrameCount()+32-i)%32]:0;
   piece(pixels,power_tiles,sizeof(power_tiles),pal,i<cop?power_star_oam:power_super_oam,(i<cop?8:12)+fill*(i<cop?1:2),x+(right?24-(int)i*6:32+(int)i*6),yy+6-bob);charge=charge>star?charge-star:0;
  }
 }
}
void port_power_draw_banner(u32 *pixels,unsigned player,int x,int y){
 draw_power_panel(pixels,player,x,y,x==0 && y==0,0);
}

void SidePanel_SlideLeft(void);
void SidePanel_SlideRight(void);

void port_power_draw_hud(u32 *pixels){
 Unk_02080440_48 *state=MAP_STATE;
 const int cursor_x=state->cursorX*16-state->unk_1c4->scrollX;
 const int cursor_y=state->cursorY*16-state->unk_1c4->scrollY;

 /* SidePanel_SlideAwayFromCursor uses viewport coordinates and keeps
  * the previous side once the cursor leaves the top of the map. */
 const int move_right=cursor_y<80 ? cursor_x<128 : state->sidePanelRight;
 if(move_right)SidePanel_SlideRight();
 else SidePanel_SlideLeft();

 const int panel_x=state->sidePanelX;
 draw_power_panel(pixels,state->currentPlayer,panel_x,0,1,panel_x>=120);
}

#include "upper_hud_view.inc.c"

/* Keep the funds aligned with the active bottom-screen panel design. */
static void bottom_funds(u32 *pixels,unsigned player,int x,int y,int right){
 const int amount_x=x+(right?56:52);
 Player *p=&MAP_STATE->players[player];u8 pal[32];const u8 digit[]={1,0,0,0,0,0,0,0};
 unsigned army=p->armyColour?p->armyColour:player;
 memcpy(pal,power_palettes+((army-1)%5)*32,32);
 piece(pixels,power_tiles,sizeof(power_tiles),pal,power_money_oam,20,x+(right?4:0),y+14);
 if((MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN) && !(p->visionGrids&2))port_ui_text(pixels,amount_x,y+14,"?",0xffffffff);
 else {unsigned value=p->funds<0?0:(unsigned)p->funds;int px=amount_x;do{piece(pixels,power_tiles,sizeof(power_tiles),pal,digit,22+value%10,px,y+14);value/=10;px-=7;}while(value);}
}

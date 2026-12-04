#include "native_battle_art.h"
/* Native presentation adapter using the original popup keyboard navigation,
 * menu-button selection and glyph renderer. Full original popup task/HUD
 * lifecycle remains a separate integration step. */
#include "task_runtime.h"
#include "battle_menu.h"
#include "frontend.h"
#include "campaign_battle.h"
#include "battle_actions.h"
#include "combat_state.h"
#include "battle_save.h"
#include "battle_state.h"
#include "match_state.h"
void Map_RebuildUnitTiles(void);
#include "move_route.h"
#include "turn_state.h"
#include "two_front.h"
#include "game/menu_button.h"
#include "game/icon.h"
#include "game/popup_menu.h"
#include "font.h"
#include "host_input.h"
#include <string.h>
#include <stdio.h>
#include "production.h"
#include "co_state.h"
#include "power_state.h"
#include "cutscene.h"
#include "game/co_data.h"
#include "game/build_menu.h"
#include "game/unit_stats.h"
#include "map_animation.h"
#include "map_view.h"
#include "game/terrain.h"
#include "host_files.h"
#include "video.h"
#include "game/play_records.h"
#include "game/Unk_02290118.h"
#include "game/visual_mode.h"
#include "game/force_rank_screen.h"
#include "unit_audio.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/tile_effects.h"
#endif
#include <stdlib.h>
static PopupMenuTask popup;
static int active,battle,return_to_main;
MenuButton gMenuButtons[MENU_BUTTON_COUNT];
MenuCursor data_0229b38c;
void PopupMenu_HandleKeys(PopupMenuTask *,MenuButton *);
const void *Text_Get(u32);
static const char *labels[11];
static int destination_actions[12];
static u32 row_refs[11];
static int main_actions[11];
static int delete_pick;
static unsigned war_save_delay;
static int war_save_prompt(void){return battle==9 && MAP_STATE->gameMode==GAME_MODE_WAR_ROOM;}
static int war_saved_notice(void){return battle==14 && MAP_STATE->gameMode==GAME_MODE_WAR_ROOM && war_save_delay;}
static unsigned main_return_row,option_return_row,rules_row;
static unsigned co_info_epoch;
#include "co_portrait_slide.h"
static PlayerInfoSpriteTask co_slide;
enum { MENU_INTEL=7, MENU_INTEL_UNIT=15, MENU_INTEL_STATUS=18, MENU_INTEL_RULES=19, MENU_WAR_DEPLOY=20 };
enum { INTEL_STATUS, INTEL_UNIT, INTEL_RULES, INTEL_TERMS, INTEL_HINT };
static unsigned intel_actions[11],option_actions[5];
enum { OPTION_DELETE, OPTION_YIELD, OPTION_MUSIC, OPTION_VISUAL, OPTION_EXIT };
static void menu_help_draw(u32 *,u32);
int port_front_battle_rules(u32 *,int,unsigned);
void port_front_draw_dialogue_frame(u32 *,int);
int port_front_draw_dialogue_portrait(u32 *,unsigned,int,int);
enum { INTEL_CANCEL_X=112, INTEL_CANCEL_WIDTH=32, INTEL_CANCEL_HEIGHT=16 };
enum { ROSTER_VISIBLE=6, ROSTER_LIMIT=MAP_UNITS_PER_PLAYER-1 };
enum { ROSTER_BACK=32, ROSTER_UP, ROSTER_DOWN, ROSTER_SORT };
static unsigned roster_top,roster_count,roster_rows,roster_sort,roster_reverse;
static unsigned roster_slots[ROSTER_LIMIT],roster_depth[ROSTER_LIMIT];
static void roster_rebuild(void);
static void roster_scroll(int);
static void roster_draw(u32 *);
void port_front_roster_arrow(u32 *,int,int,int);
static void popup_draw(uint32_t *);
static void options_help(uint32_t *);
static void intel_help(uint32_t *);
static void co_info_lower(uint32_t *);
static void co_info_select(int);
static unsigned co_page,co_rows,info_page,info_co_slot,info_scroll;
static void open_menu(int);
int Unit_GetValuePerHp(int,int);
static void menu_selected(MenuButton *button){(void)button;port_unit_audio_effect(0x10002);}
static void intel_return(unsigned row)
{
 open_menu(MENU_INTEL);
 for(int i=0;i<popup.count;++i)if(intel_actions[i]==row){MenuButton_Select(i);break;}
}

static void cancel(MenuButton *button)
{
 (void)button;
 port_unit_audio_effect(0x10009);
 switch(battle){
 case MENU_INTEL_UNIT: intel_return(INTEL_UNIT); return;
 case MENU_INTEL_STATUS: intel_return(INTEL_STATUS); return;
 case MENU_INTEL_RULES: intel_return(INTEL_RULES); return;
 default: break;
 }
 if(battle==12 || battle==17){open_menu(8);MenuButton_Select(option_return_row);return;}
 if(battle>=6){open_menu(1);MenuButton_Select(main_return_row);return;}
 active=0;
 if(battle==2 || battle==5)port_battle_preview_cancel();
 else port_battle_cancel();
}
static void confirm(MenuButton *button) {
 unsigned id=button->id;
 if(battle==2){static const unsigned ids[]={0x21,0x19,0x1c,0x20,0x1b,0x1b,0x1d,0x1e,0x18,0x1f,0x20,0,0x22};int action=destination_actions[id];if(action>=0 && port_campaign_menu(ids[action],MAP_STATE->actingUnit))return;}
 if(battle==1 && main_actions[id]==5 && port_campaign_menu(0x29,NULL))return;

 if(battle==3){if(port_production_buy(id)){port_unit_audio_effect(0x1000a);active=0;}else{port_unit_audio_effect(0x10008);active=1;}return;}
 if((battle==2 || battle==MENU_INTEL) && (popup.flags[id]&2)){port_unit_audio_effect(0x10008);return;}
 port_unit_audio_effect(battle==13 && (((id==1 || id==2) && !port_power_can_activate(id)) || (id==3 && !port_power_can_tag()))?0x10008:0x1000a);
 active=0;
 if(battle==4) {
  if(id<co_rows){port_co_select(MAP_STATE->currentPlayer,co_page*6+id);}
  else if(id==co_rows){co_page=(co_page+1)%((CO_COUNT+5)/6);open_menu(4);}
  return;
 }
 if(battle==1) {main_return_row=id;int action=main_actions[id];info_page=info_co_slot=info_scroll=0;
  if(action==6){if(port_war_setup_active())port_front_war_picker_open();else port_front_hard_picker_open();return;}
  if(action==7){if(port_war_setup_active())open_menu(MENU_WAR_DEPLOY);else port_campaign_deploy();return;}
   if(action>=20){if(!port_power_activate(action-19))open_menu(1);return;}
  if(action==0){int MainLoop_GetFrameCount(void);co_info_epoch=(unsigned)MainLoop_GetFrameCount();info_co_slot=MAP_STATE->currentPlayer*2-2;port_co_slide_init(&co_slide,info_co_slot);open_menu(6);return;}
  open_menu(6+action);return;}
 if(battle>=6){
  if(battle==MENU_INTEL_UNIT && id<roster_rows){MapUnit *u=&MAP_STATE->units[roster_slots[roster_top+id]];MAP_STATE->cursorX=u->x;MAP_STATE->cursorY=u->y;port_map_camera_follow(0);return;}
  if(battle==MENU_INTEL_UNIT){intel_return(INTEL_UNIT);return;}
  if(battle==MENU_INTEL_STATUS){intel_return(INTEL_STATUS);return;}
  if(battle==MENU_INTEL_RULES){intel_return(INTEL_RULES);return;}
  if(battle==MENU_INTEL){
   unsigned action=intel_actions[id];
   if(action==INTEL_TERMS){port_campaign_terms();return;}
   if(action==INTEL_HINT){port_campaign_hint();return;}
   if(action==INTEL_STATUS)open_menu(MENU_INTEL_STATUS);
   if(action==INTEL_UNIT){roster_top=roster_sort=roster_reverse=0;open_menu(MENU_INTEL_UNIT);}
   if(action==INTEL_RULES){
    rules_row=0;
    if (port_two_front_toggle_auto_co()) intel_return(INTEL_RULES);
    else open_menu(MENU_INTEL_RULES);
   }
   return;
  }
  if(battle==13){if(id==0){open_menu(6);return;}if(id==1 || id==2 || id==3){if(!port_power_activate(id)){open_menu(13);}return;}open_menu(1);return;}
  if(battle==10 && id==1 && port_co_can_swap()){port_co_swap();return;}
  if(battle==11 && id==1){port_battle_cancel();port_turn_end();return;}
  if(battle==12 && id==1){port_battle_cancel();return_to_main=1;return;}
  if(battle==MENU_WAR_DEPLOY){if(id==1 && port_war_deploy())return;open_menu(1);return;}
  if(battle==9 && id==1){int ok=port_battle_save_write();open_menu(14);war_save_delay=ok && MAP_STATE->gameMode==GAME_MODE_WAR_ROOM?60:0;return;}
  if(battle==17 && id==1){if(!port_match_yield()){open_menu(8);MenuButton_Select(option_return_row);}return;}
  if(battle==8){
   option_return_row=id;
   switch(option_actions[id]){
   case OPTION_DELETE:port_battle_cancel();delete_pick=1;return;
   case OPTION_YIELD:open_menu(17);return;
   case OPTION_MUSIC:
    MAP_STATE->musicReady^=1;
    gPlayRecords.unk_0e=MAP_STATE->musicReady;
    break;
   case OPTION_VISUAL:
    MAP_STATE->visualMode=(MAP_STATE->visualMode+1)%5;
    gPlayRecords.visualMode=MAP_STATE->visualMode;
    port_cutscene_enable(MAP_STATE->visualMode!=VISUAL_NONE);
    break;
   case OPTION_EXIT:open_menu(12);return;
   }
   open_menu(8);MenuButton_Select(id);return;
  }
  if(battle==12 || battle==17){open_menu(8);MenuButton_Select(option_return_row);return;}
  open_menu(1);MenuButton_Select(main_return_row);return;
 }

 if(battle==2 || battle==5){
  if(battle==5){if(id==0)port_battle_queue_action(1);else port_battle_preview_cancel();}
  else {int action=destination_actions[id];if(action<0)port_battle_preview_cancel();else if(action==1)port_battle_target_fire();else if(action==0)port_battle_queue_action(0);else port_battle_support_action(action);}
  return;
 }
 if(id==0 || id==1) { port_battle_choose_action(id==1);return; }
 if(id==2) { port_battle_confirm_wait(); }
 else port_battle_cancel();
}
static int save_overwrite;

static void open_menu(int is_battle) {
 unsigned i;
 battle=is_battle;active=1;war_save_delay=0;
 memset(&popup,0,sizeof(popup));memset(gMenuButtons,0,sizeof(gMenuButtons));memset(row_refs,0,sizeof(row_refs));
 popup.count=battle==1?4:(battle==2?3:4);
 labels[0]=battle==1?"End Turn":(battle==2?(const char *)Text_Get(0xc0000048):"Move");
 labels[1]=battle==1?"Cancel":(const char *)Text_Get(battle==2?0xc0000051:0xc0000048);
 labels[2]=battle==2?"Cancel":(const char *)Text_Get(0xc0000051);labels[3]="Cancel";
 if(battle==5){popup.count=2;labels[0]="Fire";labels[1]="Cancel";}
 if(battle==2){
  static const char *names[]={"Wait","Fire","Load","Supply","Dive","Surface","Drop 1","Drop 2","Capture","Join","Repair","Send","Launch"};
  int action;popup.count=0;
  if(port_battle_support_available(9)){labels[0]="Join";destination_actions[popup.count++]=9;}
  else if(port_battle_support_available(2)){labels[0]="Load";destination_actions[popup.count++]=2;}
  else {static const int order[]={1,8,12,6,7,3,10,0,11,4,5};unsigned index;
   /* gUnitMenuItems order: Fire, Capture, drops, Supply/Repair, Wait,
    * then Dive/Emerge (or Hide/Appear). */
   for(index=0;index<sizeof(order)/sizeof(order[0]);++index){action=order[index];
    if((action==0 && !port_battle_drop_only()) || (action==1?(port_battle_destination_can_fire() || port_battle_destination_fire_blocked()):port_battle_support_available(action))){labels[popup.count]=names[action];destination_actions[popup.count++]=action;}
   }}
  if(MAP_STATE->actingUnit->type==UNIT_STEALTH){unsigned row;for(row=0;row<(unsigned)popup.count;++row){if(destination_actions[row]==4)labels[row]="Hide";if(destination_actions[row]==5)labels[row]="Appear";}}
  /* Retail uses B to cancel, not an additional action row. */
 }

 if(battle==3)popup.count=(s8)gBuildMenuCount;
 if(battle==1){
  static const char *const items[]={"CO","Intel","Options","Save","Change","End"};
  static const u32 refs[]={0xc000003a,0xc0000033,0xc0000036,0xc0000035,0xc000005f,0xc0000037};
  popup.count=0;
  if(port_campaign_setup_active() || port_war_setup_active()){
   if(MAP_STATE->gameMode!=GAME_MODE_SURVIVAL || !port_survival_map_index()){main_actions[0]=6;row_refs[0]=0xc0000057;popup.count=1;}
  }
  for(i=0;i<6;++i){unsigned r;if(i==4 && !port_co_can_swap())continue;
   if(i==5 && MAP_STATE->players[MAP_STATE->currentPlayer].tagPowerHalf==TAG_POWER_FRONT)continue;
   if((port_campaign_setup_active() || port_war_setup_active()) && i>=4){
    if(i==5){r=popup.count++;main_actions[r]=7;row_refs[r]=0xc0000056;}
    continue;
   }
   r=(unsigned)popup.count++;labels[r]=items[i];row_refs[r]=i==4 && MAP_STATE->players[MAP_STATE->currentPlayer].tagPowerHalf==TAG_POWER_FRONT?0xc0000060:refs[i];main_actions[r]=(int)i;

   if(i==1 && !port_campaign_setup_active() && !port_war_setup_active()){unsigned power;for(power=1;power<=3;++power)if(power==3?port_power_can_tag():port_power_can_activate(power)){
    r=(unsigned)popup.count++;labels[r]=power==1?"CO Power":power==2?"Super Power":"Tag Power";
    row_refs[r]=power==1?0xc0000034:power==2?0xc0000055:0xc000005e;main_actions[r]=19+(int)power;
   }}
  }
 }
 if(battle>=6){popup.count=1;labels[0]="Back";
  if(battle==8){
   static const u32 visual[]={0xc0000042,0xc000003e,0xc000003f,0xc0000040,0xc0000041};
   const u32 refs[]={0xc0000043,0xc0000044,MAP_STATE->musicReady?0xc000003c:0xc000003d,
                    visual[MAP_STATE->visualMode%5],0xc0000045};
   popup.count=0;
   for(unsigned action=0;action<ARRAY_COUNT(refs);++action){
    if((port_campaign_setup_active() || port_war_setup_active()) && (action==OPTION_DELETE || action==OPTION_YIELD))continue;
    /* func_020c01c0 hides Delete through Normal Campaign mission 9. */
    if(action==OPTION_DELETE && MAP_STATE->gameMode==GAME_MODE_CAMPAIGN &&
       !data_02290118.hardMode && MAP_STATE->unk_1c4->mapId<233)continue;
    option_actions[popup.count]=action;
    row_refs[popup.count++]=refs[action];
   }
  }
  if(battle==MENU_WAR_DEPLOY){popup.count=2;labels[0]="No";labels[1]="Yes";}
  if(battle==17){popup.count=2;labels[0]="Cancel";labels[1]="Yield";}
  if(battle==MENU_INTEL){
   popup.count=0;
   intel_actions[popup.count]=INTEL_STATUS;row_refs[popup.count++]=0xc0000039;
   if(port_campaign_has_intel_script(0)){
    intel_actions[popup.count]=INTEL_TERMS;row_refs[popup.count++]=0xc0000038;
   }
   if(port_campaign_has_intel_script(1)){
    intel_actions[popup.count]=INTEL_HINT;row_refs[popup.count++]=0xc0000058;
   }
   unsigned unit_row=popup.count;
   intel_actions[popup.count]=INTEL_UNIT;row_refs[popup.count++]=0xc0000032;
   int automatic=port_two_front_auto_co();
   if(MAP_STATE->gameMode==GAME_MODE_VERSUS || automatic>=0){
    intel_actions[popup.count]=INTEL_RULES;
    row_refs[popup.count++]=automatic<0?0xc000003b:automatic?0xc0000066:0xc0000067;
   }
   unsigned slot=MAP_STATE->currentUnitBase+1,end=slot+MAP_UNITS_MAX;
   while(slot<end && !MAP_STATE->units[slot].type)++slot;
   if(slot==end)popup.flags[unit_row]=2;
  }
  if(battle==MENU_INTEL_UNIT){
   roster_rebuild();
   popup.count=(s8)roster_rows;
  }
  if(battle==9){
   save_overwrite=MAP_STATE->gameMode==GAME_MODE_SURVIVAL?port_survival_can_resume()!=0:port_battle_save_map_for(MAP_STATE->gameMode==GAME_MODE_WAR_ROOM?PORT_SUSPEND_WAR_ROOM:MAP_STATE->gameMode==GAME_MODE_CAMPAIGN)!=0;
   popup.count=2;labels[0]="Cancel";labels[1]="Save Battle";
  }
  if(battle==13){unsigned co=MAP_STATE->players[MAP_STATE->currentPlayer].front.id&CO_ID_MASK;popup.count=5;labels[0]="CO Info";labels[1]=co?(const char *)Text_Get(gCoTable[co].blocks[1].name.id):"CO Power";labels[2]=co?(const char *)Text_Get(gCoTable[co].blocks[2].name.id):"Super Power";labels[3]=port_power_can_tag()?"Tag Power - Ready":"Tag Power";labels[4]="Back";}
  if(battle==10 && port_co_can_swap()){popup.count=2;labels[0]="Cancel";labels[1]="Change CO";}
  if(battle==11 || battle==12){popup.count=2;labels[0]="Cancel";labels[1]=battle==11?"End Turn":"Leave Battle";}
 }
 if(battle==4){
  co_rows=CO_COUNT-co_page*6;if(co_rows>6)co_rows=6;
  for(i=0;i<co_rows;++i){unsigned co=co_page*6+i;labels[i]=co?(const char *)Text_Get(gCoTable[co].name.id):"No CO";}
  labels[co_rows]="More";labels[co_rows+1]="Cancel";popup.count=(s8)(co_rows+2);
 }
 if(battle==2){
  /* gUnitMenuItems text ids, indexed by the adapter's action id. */
  static const u32 refs[]={0xc0000051,0xc0000048,0xc000004c,0xc0000050,0xc0000052,0xc0000053,0xc000004d,0xc000004e,0xc000004a,0xc000004f,0xc0000061,0xc0000059,0xc0000054};
  for(i=0;i<(unsigned)popup.count;++i){row_refs[i]=refs[destination_actions[i]];if(destination_actions[i]==1 && port_battle_destination_fire_blocked()){row_refs[i]=0xc0000049;popup.flags[i]=2;}if(MAP_STATE->actingUnit->type==UNIT_STEALTH && (destination_actions[i]==4 || destination_actions[i]==5))row_refs[i]=destination_actions[i]==4?0xc000005b:0xc000005c;}
 }
 if(battle==5){row_refs[0]=0xc0000048;}
 for(i=0;i<(unsigned)popup.count;++i) {
  gMenuButtons[i].id=(u8)i;gMenuButtons[i].active=1;
  gMenuButtons[i].onConfirm=confirm;gMenuButtons[i].onCancel=cancel;
 }
 if(war_save_prompt()){
  for(i=0;i<2;++i){gMenuButtons[i].x=i?64:96;gMenuButtons[i].y=168;gMenuButtons[i].width=32;gMenuButtons[i].height=16;}
 }
 if(battle==MENU_INTEL_UNIT){
  for(i=0;i<roster_rows;++i){
   gMenuButtons[i].x=0;gMenuButtons[i].y=64+i*16;
   gMenuButtons[i].width=256;gMenuButtons[i].height=16;
  }
 }
 if (battle==MENU_INTEL_STATUS || battle==MENU_INTEL_RULES) {
  gMenuButtons[0].x=224;
  gMenuButtons[0].y=160;
  gMenuButtons[0].width=gMenuButtons[0].height=32;
 }
 MenuButton_Select(0);
 for(i=0;i<(unsigned)popup.count;++i)gMenuButtons[i].onSelect=menu_selected;
}
void port_menu_open_factory(void) { port_unit_audio_effect(0x1000a);open_menu(3); }
void port_menu_open_destination(void) { if(port_battle_selection_active() && !port_battle_forced_wait()){port_unit_audio_effect(0x1000a);open_menu(2);} }
void port_menu_open_attack(void) { if(port_battle_selection_active() && !port_battle_forced_wait())open_menu(5); }
void port_menu_open_unit(void) { open_menu(0); }
void port_menu_open_battle(void) { port_unit_audio_effect(0x1000a);open_menu(1); }
int port_menu_active(void) { return active; }
int port_menu_pointer_row(int x,int y)
{
 if(!active || war_saved_notice())return -1;
 if(battle==MENU_INTEL_UNIT){
  if(x>=224 && y>=160)return ROSTER_BACK;
  if(x>=112 && x<144 && y>=16 && y<48 && roster_top)return ROSTER_UP;
  if(x>=112 && x<144 && y>=160 && y<192 &&
     roster_top+ROSTER_VISIBLE<roster_count)return ROSTER_DOWN;
  if(x>=56 && y>=48 && y<64)return ROSTER_SORT+(x>=208?3:x>=160?2:x>=136?1:0);
 }
 if(battle==MENU_INTEL && x>=INTEL_CANCEL_X && x<INTEL_CANCEL_X+INTEL_CANCEL_WIDTH &&
    y>=0 && y<INTEL_CANCEL_HEIGHT)return popup.count;
 for(int row=0;row<popup.count;++row){
  MenuButton *button=&gMenuButtons[row];
  if(button->active && x>=button->x && x<button->x+button->width &&
     y>=button->y && y<button->y+button->height)return row;
 }
 return -1;
}

void port_menu_choose_row(int row,int activate)
{
 if(!active || row<0)return;
 if(battle==MENU_INTEL_UNIT && row>=ROSTER_BACK && row<=ROSTER_SORT+3){
  if(!activate)return;
  if(row==ROSTER_BACK)cancel(gMenuCursor->selected);
  else if(row==ROSTER_UP)roster_scroll(-1);
  else if(row==ROSTER_DOWN)roster_scroll(1);
  else{
   unsigned sort=row-ROSTER_SORT;
   roster_reverse=sort==roster_sort?!roster_reverse:0;
   roster_sort=sort;
   open_menu(MENU_INTEL_UNIT);
  }
  return;
 }
 if(battle==MENU_INTEL && row==popup.count){
  if(activate)cancel(gMenuCursor->selected);
  return;
 }
 if(row>=popup.count || !gMenuButtons[row].active)return;
 MenuButton *button=MenuButton_Select(row);
 if(activate && button->onConfirm)button->onConfirm(button);
}

void port_menu_input(void) {
 if(!active || !gMenuCursor->selected)return;
 if(war_saved_notice()){
  if((gKeypad->pressed&(PAD_BUTTON_A|PAD_BUTTON_B)) || !--war_save_delay){war_save_delay=0;active=0;}
  return;
 }
 if(war_save_prompt()){
  if(gKeypad->repeat&PAD_KEY_LEFT){MenuButton_Select(1);return;}
  if(gKeypad->repeat&PAD_KEY_RIGHT){MenuButton_Select(0);return;}
  if(gKeypad->pressed&PAD_BUTTON_B){cancel(gMenuCursor->selected);return;}
  if(gKeypad->pressed&PAD_BUTTON_A)confirm(gMenuCursor->selected);
  return;
 }
 if(battle==MENU_INTEL_UNIT){
  unsigned pressed=gKeypad->pressed,repeat=gKeypad->repeat,row=gMenuCursor->selectedId;
  if(pressed&PAD_BUTTON_B){cancel(gMenuCursor->selected);return;}
  if(pressed&PAD_BUTTON_A){confirm(gMenuCursor->selected);return;}
  if((repeat&(PAD_KEY_LEFT|PAD_KEY_RIGHT)) || (pressed&(PAD_BUTTON_SELECT|PAD_BUTTON_START))){
   if(repeat&PAD_KEY_LEFT)roster_sort=(roster_sort+3)%4;
   else if(repeat&PAD_KEY_RIGHT)roster_sort=(roster_sort+1)%4;
   else roster_reverse^=1;
   roster_rebuild();
   port_unit_audio_effect(0x10002);
  }
  if(repeat&PAD_KEY_UP){
   if(row<2 && roster_top)roster_scroll(-1);
   else if(row)MenuButton_Select(row-1);
  }else if(repeat&PAD_KEY_DOWN){
   if(row>=4 && roster_top+ROSTER_VISIBLE<roster_count)roster_scroll(1);
   else if(row+1<roster_rows)MenuButton_Select(row+1);
  }
  return;
 }
 if(battle==MENU_INTEL_RULES){
  if(gKeypad->pressed&PAD_BUTTON_B){cancel(gMenuCursor->selected);return;}
  if(gKeypad->repeat&(PAD_KEY_LEFT|PAD_KEY_RIGHT)){
   rules_row=(rules_row+((gKeypad->repeat&PAD_KEY_LEFT)?8:1))%9;
   port_unit_audio_effect(0x10002);
  }
  return;
 }
 if(battle==6){
  if(gKeypad->repeat&PAD_KEY_LEFT)co_info_select(-1);
  else if(gKeypad->repeat&PAD_KEY_RIGHT)co_info_select(1);
  if((gKeypad->repeat&PAD_KEY_UP) && info_page){--info_page;port_unit_audio_effect(0x10002);}
  if((gKeypad->repeat&PAD_KEY_DOWN) && info_page<3){++info_page;port_unit_audio_effect(0x10002);}
  port_co_slide_tick(&co_slide,info_co_slot);
  if(gKeypad->pressed&PAD_BUTTON_B)cancel(gMenuCursor->selected);
  return;
 }
 if(battle==3){void BuildMenu_OnKeys(MenuButton *);BuildMenu_OnKeys(gMenuCursor->selected);}
 else PopupMenu_HandleKeys(&popup,gMenuCursor->selected);
}
void port_ui_text(uint32_t *pixels,int x,int y,const char *string,uint32_t color) {
 const unsigned char *p=(const unsigned char *)string;
 unsigned guard=0;
 while(*p && guard++<80) {
  u16 glyph[64]={0};
  int width=Font_DrawGlyph(*p++,glyph,0,0),gx,gy;
  for(gy=0;gy<16;++gy) for(gx=0;gx<width;++gx) {
   u8 value=((u8 *)glyph)[(gx/8)*64+gy*4+(gx%8)/2]>>((gx&1)*4)&15;
   if(value && x+gx>=0 && x+gx<256 && y+gy>=0 && y+gy<192)
    pixels[(y+gy)*256+x+gx]=value==10?color:0xff000000;
  }
  x+=width+1;
 }
}
static void clipped_text(uint32_t *pixels,int x,int y,int width,const char *text,uint32_t colour){
 char copy[80];unsigned i=0,used=0;extern u8 Ov000_gGlyphWidths[];
 while(text[i] && i<79){unsigned w=Ov000_gGlyphWidths[(u8)text[i]]+1;if(used+w>(unsigned)width)break;used+=w;copy[i]=text[i];++i;}
 copy[i]=0;port_ui_text(pixels,x,y,copy,colour);
}
static uint32_t unit_colour(unsigned colour){
 unsigned r=colour&31,g=(colour>>5)&31,b=(colour>>10)&31;
 return 0xff000000|((r*255/31)<<16)|((g*255/31)<<8)|(b*255/31);
}
static void player_icon(uint32_t *pixels,unsigned player,unsigned type,int x,int y,int size){
 extern u16 gArmyPalettes[][16];int Unit3d_GetTextureOffset(int,int);
 unsigned army=MAP_STATE->players[player].armyColour,dx,dy;
 int offset=Unit3d_GetTextureOffset(player,type);const u8 *image=port_map_animation_units();
 if(offset<0 || offset>0x4400-512 || army<1 || army>5)return;
 for(dy=0;dy<(unsigned)size;++dy)for(dx=0;dx<(unsigned)size;++dx){
  unsigned sx=dx*32/size,sy=dy*32/size,index;
  if(player==1 || player==3)sx=31-sx;
  index=(image[offset+sy*16+sx/2]>>((sx&1)*4))&15;
  if(index && x+(int)dx>=0 && x+(int)dx<256 && y+(int)dy>=0 && y+(int)dy<192)
   pixels[(y+dy)*256+x+dx]=unit_colour(gArmyPalettes[army-1][index]);
 }
}
static u8 factory_picture_tiles[4096],factory_picture_palette[64];
static unsigned picture_key;
static int factory_picture(uint32_t *pixels,unsigned type,unsigned player){
 static const unsigned sizes[3][4][2]={{{8,8},{16,16},{32,32},{64,64}},{{16,8},{32,8},{32,16},{64,32}},{{8,16},{8,32},{16,32},{32,64}}};
 unsigned style=MAP_STATE->players[player].armyStyle,army=MAP_STATE->players[player].armyColour;
 const FactoryPicture *picture;unsigned key,i;
 if(style<1 || style>5 || army<1 || army>5 || type>=UNIT_TYPE_COUNT)return -1;
 picture=&factory_pictures[type][style-1];key=type*100+style*10+army;
 if(!picture->image[0])return -1;
 if(picture_key!=key){
  char path[1024];FILE *file;const char *root=getenv("AWDS_FILES");u32 File_UnpackTo(void *,const char *);
  if(!root)root="extract/files";
  if(snprintf(path,sizeof(path),"/xinfo/%s",picture->image)>=(int)sizeof(path))return -1;
  port_file_register(factory_picture_tiles,sizeof(factory_picture_tiles));File_UnpackTo(factory_picture_tiles,path);
  if(snprintf(path,sizeof(path),"%s/battle/%s",root,factory_pictures[type][army-1].palette)>=(int)sizeof(path))return -1;
  file=fopen(path,"rb");if(!file)return -1;
  if(fread(factory_picture_palette,1,64,file)!=64){fclose(file);return -1;}fclose(file);picture_key=key;
 }
 /* Earlier OAM entries win overlaps, so paint the list back to front. */
 for(i=picture->cells[0];i-- >0;){
  unsigned a=picture->cells[1+i*3],b=picture->cells[2+i*3],c=picture->cells[3+i*3],shape=a>>14,size=b>>14;
  if(shape>=3)return -1;
  unsigned w=sizes[shape][size][0],h=sizes[shape][size][1],dx,dy;
  int x=(int)(b&511),y=(int)(a&255);if(x>=256)x-=512;if(y>=128)y-=256;
  for(dy=0;dy<h;++dy)for(dx=0;dx<w;++dx){
   unsigned sx=(b&0x1000)?w-1-dx:dx,sy=(b&0x2000)?h-1-dy:dy;
   unsigned offset=(c&1023)*32+((sy/8)*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2,index;
   int px=168+x+(int)dx,py=87+y+(int)dy;
   if(offset>=sizeof(factory_picture_tiles))return -1;
   index=(factory_picture_tiles[offset]>>((sx&1)*4))&15;
   if(index && px>=120 && px<256 && py>=0 && py<192){
    unsigned bank=(c>>12)&1,col=bank*32+index*2;
    pixels[py*256+px]=unit_colour(factory_picture_palette[col]|factory_picture_palette[col+1]<<8);
   }
  }
 }
 return 0;
}
static void intel_icon(uint32_t *pixels,unsigned id,int x,int y,unsigned scale){
 const FactoryIcon *icon;unsigned dx,dy;
 if(id>=336)return;
 icon=&factory_icons[id];if(!icon->tiles)return;
 for(dy=0;dy<icon->height*scale;++dy)for(dx=0;dx<icon->width*scale;++dx){
  unsigned sx=dx/scale,sy=dy/scale,offset=((sy/8)*(icon->width/8)+sx/8)*32+(sy&7)*4+(sx&7)/2;
  unsigned index=(icon->tiles[offset]>>((sx&1)*4))&15;int px=x+(int)dx,py=y+(int)dy;
  const u8 *pal=factory_icon_palettes[icon->bank];
  if(index && px>=0 && px<256 && py>=0 && py<192)pixels[py*256+px]=unit_colour(pal[index*2]|pal[index*2+1]<<8);
 }
}
void port_front_icon(uint32_t *pixels,unsigned id,int x,int y){intel_icon(pixels,id,x,y,1);}
const u8 *port_front_co_frame_tiles(const u8 **palette)
{
 *palette=factory_icon_palettes[factory_icons[335].bank];
 return factory_icons[335].tiles;
}
static void factory_draw(uint32_t *pixels);
static int factory_upper(uint32_t *pixels);
static void battle_panel_draw(uint32_t *pixels);
void port_menu_draw(uint32_t *pixels) {
 if(delete_pick)return;
 if(!active)return;
 if(battle==6){co_info_lower(pixels);return;}
 if(battle==8){popup_draw(pixels);options_help(pixels);return;}
 if(battle==MENU_INTEL){popup_draw(pixels);intel_help(pixels);return;}
 if(battle==3){factory_draw(pixels);return;}
 if(battle==1 || battle>=6){battle_panel_draw(pixels);return;}
 popup_draw(pixels);
}

int port_menu_take_return(void){int value=return_to_main;return_to_main=0;return value;}


/* Both normal field information and forecasts use the original corner panel. */
#include "corner_panel.h"
void port_battle_forecast_draw(uint32_t *pixels){(void)port_corner_panel_draw(pixels);}

int port_menu_attack_confirmation_active(void)
{
 return active && battle==5;
}

void port_battle_draw_field_hud(uint32_t *pixels,int dual_screen)
{
 if (dual_screen && port_battle_selected_unit_slot() &&
     !port_battle_targeting_active() && !port_menu_attack_confirmation_active()) {
  PortCombatForecast forecast;
  if (!port_battle_forecast(&forecast)) return;
 }
 if (!active || (battle!=1 && battle<6)) port_power_draw_hud(pixels);
 port_battle_forecast_draw(pixels);
}


int port_menu_delete_active(void){return delete_pick;}
void port_menu_close(void){active=delete_pick=0;war_save_delay=0;}

/* Retail icon indirection and font, with a native popup frame. */
static void battle_box(uint32_t *pixels,int l,int t,int r,int b){
 int x,y;for(y=t;y<b;++y)for(x=l;x<r;++x)pixels[y*256+x]=y<t+2?0xffff3038:y>=b-2?0xff5555ff:(x==l || x==r-1)?0xff24302c:0xfffbfdfb;
}
/* Window_DrawFrameStriped, PopupMenu_Create and MenuCursor_Update translated
 * to the host framebuffer. Tiles/palettes and text control 9 remain original. */
static const u8 *const popup_controls_packed = art_data_ov000_022cf9b0_u8;
static const u8 *const popup_cursor_palette = art_data_02138c68_u8;
static u8 popup_frame[1728],popup_palette[32],popup_controls[2560];
static int popup_assets;
static void popup_sprite_cell(u32 *pixels,const u8 *tiles,const u8 *pal,int x,int y,unsigned entry)
{
 for(unsigned dy=0;dy<8;++dy)for(unsigned dx=0;dx<8;++dx){
  unsigned sx=(entry&0x400)?7-dx:dx,sy=(entry&0x800)?7-dy:dy;
  unsigned ink=tiles[sy*4+sx/2]>>((sx&1)*4)&15;
  int px=x+(int)dx,py=y+(int)dy;
  if(ink && px>=0 && px<256 && py>=0 && py<192)
   pixels[py*256+px]=unit_colour(pal[ink*2]|pal[ink*2+1]<<8);
 }
}

static void popup_sprite(u32 *pixels,const u8 *tiles,const u8 *pal,int x,int y)
{
 popup_sprite_cell(pixels,tiles,pal,x,y,0);
}
/* SecondScreen_DrawTerrainDetails places these six tiles as a 2x2
 * block followed by a 1x2 column. This applies to the label and pictograms. */
void port_front_terrain_repair_icon(u32 *pixels,unsigned id,int x,int y)
{
 const FactoryIcon *icon=&factory_icons[id];
 const u8 *palette=factory_icon_palettes[icon->bank];
 static const unsigned tile_at[2][3]={{0,1,4},{2,3,5}};
 for(unsigned row=0;row<2;++row)
  for(unsigned column=0;column<3;++column)
   popup_sprite(pixels,icon->tiles+tile_at[row][column]*32,palette,
                x+(int)column*8,y+(int)row*8);
}

static int popup_load(void){
 size_t written,used;u32 File_UnpackTo(void *,const char *);const char *root=getenv("AWDS_FILES");char path[1024];FILE *f;
 if(popup_assets)return 1;
 if(!root)root="extract/files";
 port_file_register(popup_frame,sizeof(popup_frame));if(File_UnpackTo(popup_frame,"/bmap/09f")!=sizeof(popup_frame))return 0;
 if(snprintf(path,sizeof(path),"%s/bmap/0a0",root)>=(int)sizeof(path))return 0;
 f=fopen(path,"rb");if(!f)return 0;written=fread(popup_palette,1,sizeof(popup_palette),f);fclose(f);if(written!=sizeof(popup_palette))return 0;
 if(port_lz77(popup_controls_packed,sizeof(art_data_ov000_022cf9b0_u8),popup_controls,sizeof(popup_controls),&written,&used) || written!=sizeof(popup_controls))return 0;
 popup_assets=1;return 1;
}
static void popup_cargo_icon(u32 *pixels,unsigned which,int x,int y){
 extern u16 gArmyPalettes[][16];u8 *UnitIcons_GetTiles(void);u8 *UnitBadges_GetTiles(void);
 void UnitIcon_DrawEntries(u16 *,int,int,int,u8,u16,u16,u8,u8,u8,u8);
 u16 cells[64]={0};MapUnit *unit;unsigned cx,cy,dx,dy,army=MAP_STATE->players[MAP_STATE->currentPlayer].armyColour;
 if(!MAP_STATE->actingUnit || which>1 || !MAP_STATE->actingUnit->cargo[which] || army<1 || army>5)return;
 unit=&MAP_STATE->units[MAP_STATE->actingUnit->cargo[which]];
 UnitIcon_DrawEntries(cells,unit->type,MAP_STATE->currentUnitBase,unit->cargo[0],0,(unit->hp+9)/10,0,0,0,0,0);
 for(cy=0;cy<2;++cy)for(cx=0;cx<2;++cx){unsigned entry=cells[cy*32+cx],tile=entry&1023;const u8 *data;
  if(tile>=0x1e1 && tile<0x269)data=UnitIcons_GetTiles()+(tile-0x1e1)*32;
  else if(tile>=0x26a && tile<0x288)data=UnitBadges_GetTiles()+(tile-0x26a)*32;
  else continue;
  for(dy=0;dy<8;++dy)for(dx=0;dx<8;++dx){unsigned sx=(entry&0x400)?7-dx:dx,sy=(entry&0x800)?7-dy:dy,ink=data[sy*4+sx/2]>>((sx&1)*4)&15;int px=x+(int)(cx*8+dx),py=y+(int)(cy*8+dy);
   if(ink && px>=0 && px<256 && py>=0 && py<192)pixels[py*256+px]=unit_colour(gArmyPalettes[army-1][ink]);
  }
 }
}
static void popup_draw(uint32_t *pixels){
 const u8 *const icon_map = art_data_0215875c_u8;
 extern u8 Ov000_gGlyphWidths[];unsigned row,w=0,dx,dy;int x,y,h=popup.count*2+2;
 if(!popup_load()){port_task_fault("popup frame asset missing or invalid");return;}
 for(row=0;row<(unsigned)popup.count;++row){unsigned width=0,n=0,started=0;const u8 *s=row_refs[row]?Text_Get(row_refs[row]):(const u8 *)labels[row];
  while(s[n] && n<128){unsigned ch=s[n++];if(ch==9 || ch==10){width+=16;if(s[n])++n;}else if(ch>=24){if(started)++width;width+=Ov000_gGlyphWidths[ch];started=1;}}
  width=(width+6)/8;if(width>w)w=width;
 }
 if(w>30)w=30;
 x=(battle==1 || battle==8 || battle==MENU_INTEL)?11:(MAP_STATE->cursorX-MAP_STATE->unk_1c4->scrollX/16)*2;
 y=(battle==1 || battle==8 || battle==MENU_INTEL)?2:(MAP_STATE->cursorY-MAP_STATE->unk_1c4->scrollY/16)*2;
 if(battle!=1 && battle!=8 && battle!=MENU_INTEL){if(y>=6)--y;if(y>=19)--y;if(y<2)y=2;}
 if(battle==9 || battle==10 || battle==11 || battle==12 || battle==14 || battle==17 || battle==MENU_WAR_DEPLOY){
  x=30-(int)w;y=18-h;
 }
 if(x+(int)w+2>=32)x=30-(int)w;
 if(x<0)x=0;
 if(y+h>=24)y=24-h;
 if(y<0)y=0;
 popup.x=(s16)x;popup.y=(s16)y;popup.width=(u8)w;
 for(dy=0;dy<(unsigned)h;++dy)for(dx=0;dx<w+2;++dx){unsigned tile;
  if(dy==0)tile=dx==0?1:dx==w+1?3:2;
  else if(dy==(unsigned)h-1)tile=dx==0?7:dx==w+1?9:8;
  else tile=dx==0?4:dx==w+1?6:(dy&1)?5:10;
  popup_sprite(pixels,popup_frame+tile*32,popup_palette,(x+(int)dx)*8,(y+(int)dy)*8);
 }
 for(row=0;row<(unsigned)popup.count;++row){const u8 *s=row_refs[row]?Text_Get(row_refs[row]):(const u8 *)labels[row];unsigned n=0;int px=(x+1)*8,py=(y+1+(int)row*2)*8;
  while(s[n] && n<128){unsigned ch=s[n++];if(ch==10){unsigned cargo=s[n++];popup_cargo_icon(pixels,cargo==17?0:1,px,py);px+=16;}
   else if(ch==9){unsigned icon=s[n++];if(icon>=128 && icon-128<sizeof(art_data_0215875c_u8))intel_icon(pixels,icon_map[icon-128],px,py,1);px+=16;}
   else if(ch>=24){u16 glyph[64]={0};int gx,gy,width=Font_DrawGlyph(ch,glyph,0,popup.flags[row]&2);
    for(gy=0;gy<16;++gy)for(gx=0;gx<width;++gx){unsigned ink=((u8*)glyph)[gx/8*64+gy*4+(gx&7)/2]>>((gx&1)*4)&15;int sx=px+gx,sy=py+gy;
     if(ink && sx>=0 && sx<256 && sy>=0 && sy<192)pixels[sy*256+sx]=unit_colour(popup_palette[ink*2]|popup_palette[ink*2+1]<<8);
    }px+=width+1;
   }
  }
  gMenuButtons[row].x=(s16)((x+1)*8);gMenuButtons[row].y=(s16)py;gMenuButtons[row].width=(s16)(w*8);gMenuButtons[row].height=16;
 }
 /* The OAM shape has (-4,-4) origin; its 8x8 cells straddle the row. */
 {unsigned c;int left=(x+1)*8,top=(y+1+gMenuCursor->selectedId*2)*8;
  for(c=0;c<4;++c)popup_sprite(pixels,popup_controls+256+c*64,popup_cursor_palette,left+((c&1)?(int)w*8:0)-4,top+((c&2)?16:0)-4);
 }
}

void port_battle_co_portrait(u32 *pixels,unsigned co,int px,int py){
 extern char port_co_battle_names[CO_COUNT][4];extern u8 port_co_palettes[CO_COUNT][32];
 static u8 tiles[960];static unsigned loaded;unsigned x,y;u32 File_UnpackTo(void *,const char *);
 if(!co || co>=CO_COUNT)return;
 if(loaded!=co){char path[64];snprintf(path,sizeof(path),"/syogun/%s",port_co_battle_names[co]);port_file_register(tiles,sizeof(tiles));if(File_UnpackTo(tiles,path)!=sizeof(tiles))return;loaded=co;}
 for(y=0;y<48;++y)for(x=0;x<40;++x){unsigned at=((y/8)*5+x/8)*32+(y&7)*4+(x&7)/2,ink=tiles[at]>>((x&1)*4)&15;if(ink)pixels[(py+y)*256+px+x]=unit_colour(port_co_palettes[co][ink*2]|port_co_palettes[co][ink*2+1]<<8);}
}
#include "co_info_view.inc.c"
#include "factory_view.inc.c"
#include "battle_intel_view.inc.c"
#include "battle_roster.inc.c"
static void battle_panel_row(unsigned row,int x,int y,int width)
{
 gMenuButtons[row].x=x;
 gMenuButtons[row].y=y;
 gMenuButtons[row].width=width;
 gMenuButtons[row].height=16;
}

static void battle_panel_draw(uint32_t *pixels){
 unsigned row,player=MAP_STATE->currentPlayer;
 if(battle==1){
  popup_draw(pixels);
  static const u32 help[]={0xc00002ee,0xc00002e7,0xc00002ea,0xc00002e9,0xc00002f4,0xc00002eb};
  int action=main_actions[gMenuCursor->selectedId];
  u32 id=action<6?help[action]:action==20?0xc00002e8:action==21?0xc00002f0:0xc00002f3;
  if(action==4 && MAP_STATE->players[player].tagPowerHalf==TAG_POWER_FRONT)id=0xc00002f5;
  if(action==6)id=0xc00002f6;
  if(action==7)id=0xc00002f1;
  menu_help_draw(pixels,id);
  return;
 }
 if(battle==MENU_INTEL_STATUS){intel_status_draw(pixels);return;}
 if(battle==MENU_INTEL_UNIT){roster_draw(pixels);return;}
 if(battle==MENU_INTEL_RULES){intel_rules_draw(pixels);return;}
 if(battle!=13){
  if(!popup_load())return;
  const char *text;
  /* The Save, Yield and Quit event scripts show picture 21 on the left. */
  unsigned picture=CO_RACHEL;
  switch(battle){
  case 9:
   text=Text_Get(save_overwrite?0xc00002b0:0xc00002af);
   break;
  case MENU_WAR_DEPLOY:text=MAP_STATE->players[1].front.id && (MAP_STATE->unk_59<2 || MAP_STATE->players[1].back.id)?"Are you ready?":"Select the required COs first.";break;
  case 14:text=war_saved_notice()?Text_Get(0xc00002b2):port_battle_save_message();picture=CO_RACHEL|(1u<<8);break;
  case 17:text=Text_Get(MAP_STATE->gameMode==GAME_MODE_SURVIVAL?0xc00002b7:0xc00002b6);break;
  case 12:text=Text_Get(0xc00002b8);break;
  case 10:text="Change the active CO?";picture=0;break;
  default:text="End this player's turn?";picture=0;break;
  }
  port_front_draw_dialogue_frame(pixels,144);
  if(port_front_draw_dialogue_portrait(pixels,picture,144,0))
   port_task_fault("battle dialogue portrait unavailable");
  co_block(pixels,text,picture?56:8,152,picture?192:240,192);
  if(war_save_prompt())port_front_war_save_choice(pixels,gMenuCursor->selectedId==0);
  else if(!war_saved_notice())popup_draw(pixels);
  return;
 }
 battle_box(pixels,8,12,248,184);
 if(battle==13){unsigned co=MAP_STATE->players[player].front.id&CO_ID_MASK;
  port_ui_text(pixels,16,22,co?(const char *)Text_Get(gCoTable[co].name.id):"No CO",0xff17241c);
  port_power_draw_banner(pixels,player,144,18);
  for(row=0;row<5;++row){battle_panel_row(row,24,52+row*24,208);port_ui_text(pixels,24,52+row*24,labels[row],((row==1 || row==2) && !port_power_can_activate(row)) || (row==3 && !port_power_can_tag())?0xff909990:row==gMenuCursor->selectedId?0xffd03030:0xff17241c);}
  return;

 }
}

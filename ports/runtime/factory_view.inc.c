#include "native_battle_art.h"
/* BuildMenu_Setup/DrawColumn and UnitInfoPanel: original dual-screen geometry.
 * Original BuildMenu_OnKeys is compiled unchanged; original purchase path retained. */
#include "top_screen.h"
static void factory_frame(u32 *pixels,int x,int y){
 unsigned r,c;for(r=0;r<16;++r)for(c=0;c<16;++c){unsigned tile=r==0?(c==0?1:c==15?3:2):r==15?(c==0?7:c==15?9:8):c==0?4:c==15?6:(r&1)?5:10;popup_sprite(pixels,popup_frame+tile*32,popup_palette,x+(int)c*8,y+(int)r*8);}
}
static void production_icon(u32 *pixels,unsigned type,int x,int y,int dim){
 extern u16 gArmyPalettes[][16];u8 *UnitIcons_GetTiles(void);
 void UnitIcon_DrawEntries(u16 *,int,int,int,u8,u16,u16,u8,u8,u8,u8);
 u16 entries[64]={0};unsigned cx,cy,dx,dy,army=MAP_STATE->players[MAP_STATE->currentPlayer].armyColour;
 UnitIcon_DrawEntries(entries,type,MAP_STATE->currentUnitBase|(dim?0x100:0),0,0,0,0,0,0,0,0);
 for(cy=0;cy<2;++cy)for(cx=0;cx<2;++cx){unsigned entry=entries[cy*32+cx],tile=entry&1023;const u8 *data;if(tile<0x1e1 || tile>=0x269)continue;data=UnitIcons_GetTiles()+(tile-0x1e1)*32;
  for(dy=0;dy<8;++dy)for(dx=0;dx<8;++dx){unsigned sx=entry&0x400?7-dx:dx,sy=entry&0x800?7-dy:dy,ink=data[sy*4+sx/2]>>((sx&1)*4)&15;if(ink)pixels[(y+cy*8+dy)*256+x+cx*8+dx]=unit_colour(gArmyPalettes[army+(dim?4:-1)][ink]);}
 }
}
static void factory_draw(u32 *pixels){
 unsigned i,selected=gMenuCursor->selectedId,columns=gBuildMenuCount>BUILD_MENU_ROWS?2:1;
 if(!popup_load())return;
 for(i=0;i<columns;++i)factory_frame(pixels,columns==1?56:(int)i*128,48);
 for(i=0;i<(unsigned)gBuildMenuCount;++i){unsigned type=gBuildMenuEntries[i].unitType;int x=columns==1?56:(int)(i/BUILD_MENU_ROWS)*128,y=56+(int)(i%BUILD_MENU_ROWS)*16;char cost[16];
  u32 tint=gBuildMenuEntries[i].state==BUILD_ENTRY_AFFORDABLE?0xff141b16:0xff92958e;
  production_icon(pixels,type,x+8,y,gBuildMenuEntries[i].state!=BUILD_ENTRY_AFFORDABLE);clipped_text(pixels,x+24,y,96,(const char *)Text_Get(Ov000_gUnitStats[type].text[0].id),tint);
  snprintf(cost,sizeof(cost),"%d",Unit_GetValuePerHp(MAP_STATE->currentPlayer,type)*10);
  /* Number_Draw's x+14 right anchor, original low digit spacing. */
  port_ui_text(pixels,x+112-(int)strlen(cost)*6,y,cost,tint);
  gMenuButtons[i].x=x+8;gMenuButtons[i].y=y;gMenuButtons[i].width=112;gMenuButtons[i].height=16;
 }
 if(selected<(unsigned)gBuildMenuCount){MenuButton *b=&gMenuButtons[selected];unsigned c;for(c=0;c<4;++c)popup_sprite(pixels,popup_controls+256+c*64,popup_cursor_palette,b->x+((c&1)?b->width:0)-4,b->y+((c&2)?16:0)-4);}
}
static void draw_info_frame(u32 *pixels,const u8 *block,int origin_x)
{
 unsigned width=block[0]+1,height=block[1]+1,at=2;
 for(int row=(int)height-1;row>=0;--row){
  for(unsigned column=0;column<width;++column){
   unsigned entry=block[at]|block[at+1]<<8;
   unsigned tile=entry&1023;
   at+=2;
   if(tile<sizeof(popup_frame)/32)
    popup_sprite_cell(pixels,popup_frame+tile*32,popup_palette,origin_x+(int)column*8,row*8,entry);
  }
 }
}

void port_battle_draw_terrain_frame(u32 *pixels)
{
 const u8 *const frame = art_data_ov000_022da5f4_u8;
 if(popup_load())draw_info_frame(pixels,frame,0);
}

void port_battle_draw_terrain_description(u32 *pixels,const char *description)
{
 if(popup_load())co_block(pixels,description,8,136,96,184);
}

static const u8 *const unit_number_palette = art_data_02138c68_u8;

static void draw_unit_small_number(u32 *pixels,unsigned value,int x,int y)
{
 /* Oam_PutSmallNumberFromTile0 places the last digit at x. */
 do{
  popup_sprite(pixels,info_small_font+(value%10)*32,unit_number_palette,x,y);
  value/=10;
  x-=7;
 }while(value);
}

static void unit_card(u32 *pixels,unsigned type,unsigned player,const MapUnit *unit)
{
 const u16 *const target_positions = art_data_ov000_0234f004_u16;
 int GetUnitMovement(int,int),Player_GetUnitVision(int,int),GetUnitMaxRange(int,int);
 if(!popup_load())return;
 draw_info_frame(pixels,info_production_frame,112);
 UnitStats *stats=&Ov000_gUnitStats[type];
 const char *name=Text_Get(stats->text[0].id);
 unsigned width=0;
 for(unsigned i=0;name[i];++i)width+=Ov000_gGlyphWidths[(u8)name[i]]+1;
 co_text(pixels,116+(64-(int)width)/2,8,name);
 if(factory_picture(pixels,type,player))player_icon(pixels,player,type,144,40,32);

 intel_icon(pixels,factory_move_icons[type],194,40,1);
 intel_icon(pixels,37,194,56,1);
 intel_icon(pixels,6,204,72,1);
 port_power_draw_upper_number(pixels,GetUnitMovement(player,type),232,40);
 port_power_draw_upper_number(pixels,Player_GetUnitVision(player,type),232,56);
 if(stats->unitClass!=UNIT_CLASS_ALL){
  unsigned fuel=unit?unit->fuel:stats->fuel;
  draw_unit_small_number(pixels,fuel,224-(fuel<10?4:0),72);
  popup_sprite(pixels,info_small_font+10*32,unit_number_palette,227,76);
  draw_unit_small_number(pixels,stats->fuel,236-(stats->fuel<10?4:0),80);
 }

 if(stats->text[1].id)co_text(pixels,128,88,Text_Get(stats->text[1].id));
 if(stats->text[2].id)co_text(pixels,128,136,Text_Get(stats->text[2].id));
 const u8 *targets=factory_targets[type];
 for(unsigned at=0,slot=0;at<64 && targets[at]!=7;){
  unsigned code=targets[at++];
  if(code==6){slot=4;continue;}
  if(at>=64 || code>5 || slot>=8)break;
  unsigned arg=targets[at++];
  if(arg>1)break;
  int x=121+target_positions[slot*2],y=target_positions[slot*2+1];
  intel_icon(pixels,(code&~1u)+90+arg,x,y,1);
  intel_icon(pixels,code+96,x,y,1);
  ++slot;
 }
 if(stats->ammo){
  char number[24];
  snprintf(number,sizeof(number),"%u/%u",unit?unit->ammo:stats->ammo,stats->ammo);
  co_text(pixels,196,88,number);
  int max=GetUnitMaxRange(player,type);
  if(max>1){
   snprintf(number,sizeof(number),"%u-%d",stats->minRange,max);
   co_text(pixels,220,96,number);
  }
 }
}

void port_battle_unit_intel(u32 *pixels,MapUnit *unit,unsigned player)
{
 unit_card(pixels,unit->type,player,unit);
}

static int factory_upper(u32 *pixels)
{
 if(gMenuCursor->selectedId>=(unsigned)gBuildMenuCount)return 0;
 unsigned type=gBuildMenuEntries[gMenuCursor->selectedId].unitType;
 port_battle_draw_top(pixels);
 static u32 wallpaper[256*192];
 int MainLoop_GetFrameCount(void);
 if(!port_front_battle_background(wallpaper,(unsigned)MainLoop_GetFrameCount())){
  for(unsigned y=0;y<192;++y)
   for(unsigned x=112;x<256;++x)
    pixels[y*256+x]=wallpaper[y*256+x];
 }
 unit_card(pixels,type,MAP_STATE->currentPlayer,NULL);
 port_battle_draw_day_counter(pixels);
 return 1;
}

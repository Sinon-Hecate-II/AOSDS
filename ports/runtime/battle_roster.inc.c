#include "native_battle_art.h"
/* UnitList_Build ordering and UnitList_AddButtons viewport. */
static unsigned roster_sort_value(const MapUnit *unit)
{
 const UnitStats *stats=&Ov000_gUnitStats[unit->type];
 switch(roster_sort){
 case 1:return 10-(unit->hp+9)/10;
 case 2:return 255-unit->fuel;
 case 3:return stats->ammo?255-unit->ammo:stats->unk_17?0:256;
 default:return 0;
 }
}

static void roster_add(unsigned slot,unsigned depth)
{
 unsigned base=MAP_STATE->currentUnitBase;
 if(slot<=base || slot>base+ROSTER_LIMIT || roster_count>=ROSTER_LIMIT ||
    !MAP_STATE->units[slot].type)return;
 for(unsigned i=0;i<roster_count;++i)if(roster_slots[i]==slot)return;
 roster_slots[roster_count]=slot;
 roster_depth[roster_count++]=depth;
 if(depth==2 || !(MAP_STATE->units[slot].flags&MAP_UNIT_CARRYING))return;
 for(unsigned cargo=0;cargo<2;++cargo)
  roster_add(MAP_STATE->units[slot].cargo[cargo],depth+1);
}

static void roster_rebuild(void)
{
 const s8 *const order = art_data_ov000_022b3850_s8;
 unsigned base=MAP_STATE->currentUnitBase,sortable[ROSTER_LIMIT],count=0;
 roster_count=0;
 for(unsigned type=1;type<ARRAY_COUNT(art_data_ov000_022b3850_s8);++type){
  for(unsigned slot=base+1;slot<=base+ROSTER_LIMIT;++slot){
   const MapUnit *unit=&MAP_STATE->units[slot];
   if(unit->type!=order[type] || !unit->type || unit->flags&MAP_UNIT_CARRIED)continue;
   unsigned at=count++;
   unsigned value=roster_sort_value(unit);
   while(at && roster_sort_value(&MAP_STATE->units[sortable[at-1]])>value){
    sortable[at]=sortable[at-1];
    --at;
   }
   sortable[at]=slot;
  }
 }
 for(unsigned i=0;i<count;++i)roster_add(sortable[roster_reverse?count-1-i:i],0);
 unsigned limit=roster_count>ROSTER_VISIBLE?roster_count-ROSTER_VISIBLE:0;
 if(roster_top>limit)roster_top=limit;
 roster_rows=roster_count-roster_top;
 if(roster_rows>ROSTER_VISIBLE)roster_rows=ROSTER_VISIBLE;
}

static void roster_scroll(int delta)
{
 if(delta<0 && roster_top)--roster_top;
 else if(delta>0 && roster_top+ROSTER_VISIBLE<roster_count)++roster_top;
}

static void roster_cargo_branch(u32 *pixels,unsigned slot,int y)
{
 int UnitList_GetCargoBranch(int);
 const u8 *const first = art_data_02167c74_u8;
 const u8 *const last = art_data_02167c78_u8;
 const u8 *const nested_first = art_data_02167c84_u8;
 const u8 *const nested_last = art_data_02167c7c_u8;
 const u8 *const branches[]={NULL,first,last,nested_first,nested_last,first,last};
 unsigned branch=UnitList_GetCargoBranch(slot-MAP_STATE->currentUnitBase);
 if(branch && branch<ARRAY_COUNT(branches))
  port_ui_text(pixels,branch>=5?48:40,y,(const char *)branches[branch],0xff687682);
}

static void roster_draw(u32 *pixels)
{
 static const u32 columns[]={0xc00000b5,0xc00000b6,0xc00000b7,0xc00000b8};
 static const int x[]={72,136,160,208};
 static u8 map[32*24*2];
 static int loaded;
 unsigned army=MAP_STATE->players[MAP_STATE->currentPlayer].armyColour;
 if(!popup_load())return;
 if(!loaded){
  u32 File_UnpackTo(void *,const char *);
  port_file_register(map,sizeof(map));
  if(File_UnpackTo(map,"/ohashi/res_unitlist_sc")!=sizeof(map))return;
  loaded=1;
 }
 for(unsigned i=0;i<32*24;++i){
  unsigned entry=map[i*2]|map[i*2+1]<<8,tile=entry&1023;
  if(tile<sizeof(popup_frame)/32)
   popup_sprite_cell(pixels,popup_frame+tile*32,popup_palette,(i%32)*8,(i/32)*8,entry);
 }
 if(army>5)army=0;
 if(army)intel_icon(pixels,ICON_ARMY_BANNERS+army-1,8,8,1);
 intel_icon(pixels,1,208,8,1);
 co_text(pixels,40,8,Text_Get(0xc000002c+army));
 port_power_draw_upper_number(pixels,roster_count,240,8);
 for(unsigned i=0;i<ARRAY_COUNT(columns);++i)co_text(pixels,x[i],48,Text_Get(columns[i]));
 static const int underline_width[]={68,16,40,32};
 for(int i=0;i<underline_width[roster_sort];++i)pixels[58*256+x[roster_sort]+i]=0xff46648a;
 for(unsigned row=0;row<roster_rows;++row){
  unsigned index=roster_top+row;
  const MapUnit *unit=&MAP_STATE->units[roster_slots[index]];
  const UnitStats *stats=&Ov000_gUnitStats[unit->type];
  int y=64+(int)row*16;
  u32 colour=unit->flags&MAP_UNIT_CARRIED?0xff687682:0xff17241c;
  char value[20];
  port_power_draw_upper_number(pixels,index+1,24,y);
  if(roster_depth[index])roster_cargo_branch(pixels,roster_slots[index],y);
  co_unit_icon(pixels,MAP_STATE->currentPlayer,unit->type,40+8*roster_depth[index],y);
  clipped_text(pixels,72,y,63,Text_Get(stats->text[0].id),colour);
  port_power_draw_upper_number(pixels,(unit->hp+9)/10,144,y);
  snprintf(value,sizeof(value),"%u/%u",unit->fuel,stats->fuel);
  co_text(pixels,160,y,value);
  if(stats->ammo){
   snprintf(value,sizeof(value),"%u/%u",unit->ammo,stats->ammo);
   co_text(pixels,208,y,value);
  }else co_text(pixels,208,y,Text_Get(stats->unk_17?0xc00000a8:0xc00000ac));
 }
 if(roster_rows){
  int y=64+16*gMenuCursor->selectedId;
  for(unsigned corner=0;corner<4;++corner)
   popup_sprite(pixels,popup_controls+256+corner*64,popup_cursor_palette,
                corner&1?248:0,y+(corner&2?12:-4));
 }
 for(unsigned tile=0;tile<16;++tile)
  popup_sprite(pixels,popup_controls+512+tile*32,popup_cursor_palette,
               224+(tile%4)*8,160+(tile/4)*8);
 if(roster_top)port_front_roster_arrow(pixels,112,16,0);
 if(roster_top+ROSTER_VISIBLE<roster_count)port_front_roster_arrow(pixels,112,160,1);
}

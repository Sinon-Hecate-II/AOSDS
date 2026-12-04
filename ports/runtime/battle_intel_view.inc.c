/* Intel uses the original menu strings and status table columns. The
 * native rule and roster screens read the running battle state. */
static void menu_help_draw(u32 *pixels,u32 id)
{
 const char *text=Text_Get(id);
 if(!text || !*text || !popup_load())return;
 /* BattleMenu_DrawHelpText starts at (19,18) in BG tiles. Its
  * fourteenth frame column lies just off the right edge of the screen. */
 const int left=19*8,top=18*8;
 for(int row=0;row<6;++row)
  for(int column=0;column<13;++column){
   unsigned tile=row==0?(column?2:1):row==5?(column?8:7):column?(row&1?5:10):4;
   popup_sprite(pixels,popup_frame+tile*32,popup_palette,left+column*8,top+row*8);
  }
 co_block(pixels,text,left+8,top+8,256-left-8,192);
}

static void intel_help(u32 *pixels)
{
 static const u32 help[]={0xc00002ed,0xc00002e6,0xc00002ef,0xc00002ec,0xc00002f2};
 unsigned action=intel_actions[gMenuCursor->selectedId];
 if(action>=ARRAY_COUNT(help) || !popup_load())return;
 for(unsigned tile=0;tile<8;++tile)
  popup_sprite(pixels,popup_controls+(56+tile)*32,popup_cursor_palette,
               INTEL_CANCEL_X+(int)(tile%4)*8,(int)(tile/4)*8);
 u32 id=help[action];
 int automatic=port_two_front_auto_co();
 if(action==INTEL_RULES && automatic>=0)id=automatic?0xc00002e4:0xc00002e5;
 menu_help_draw(pixels,id);
}

static void intel_status_value(u32 *pixels,int right,int y,unsigned value,int hidden)
{
 if(hidden)co_text(pixels,right,y,"?");
 else port_power_draw_upper_number(pixels,value,right,y);
}

static void intel_status_background(u32 *pixels)
{
 static u8 map[32*24*2];
 static int ready;
 u32 File_UnpackTo(void *,const char *);
 if(!popup_load())return;
 if(!ready){
  port_file_register(map,sizeof(map));
  if(File_UnpackTo(map,"/ohashi/res_situation_sc")!=sizeof(map))return;
  ready=1;
 }
 for(unsigned row=0;row<24;++row){
  for(unsigned column=0;column<32;++column){
   unsigned at=(row*32+column)*2,entry=map[at]|map[at+1]<<8;
   unsigned tile=entry&1023;
   if(tile<sizeof(popup_frame)/32)
    popup_sprite_cell(pixels,popup_frame+tile*32,popup_palette,(int)column*8,(int)row*8,entry);
  }
 }
}

static void intel_status_count_properties(unsigned counts[ARMY_SLOT_COUNT])
{
 extern s8 Ov000_gUrbanTerrain[];
 const MapTiles *map=MAP_STATE->mapTiles;
 for (unsigned y=0;y<MAP_STATE->unk_1c4->mapHeight;++y) {
  for (unsigned x=0;x<MAP_STATE->unk_1c4->mapWidth;++x) {
   unsigned tile=map->tiles[map->rowStart[y]+x];
   unsigned owner=MAP_TILE_OWNER(tile);
   if (owner<ARMY_SLOT_COUNT && Ov000_gUrbanTerrain[MAP_TILE_TERRAIN(tile)])
    ++counts[owner];
  }
 }
}

static void intel_status_draw(u32 *pixels)
{
 static const u32 headers[]={0xc00000a3,0xc00000a4,0xc00000b3,0xc00000ae,0xc00000b4};
 static const int column[]={48,80,112,144,200};
 if (!popup_load()) return;
 intel_status_background(pixels);
 intel_icon(pixels,2,8,32,1);
 const char *name=(const char *)MAP_STATE->unk_1c4;
 unsigned day = MAP_STATE->day;
 int day_x = (day >= 100 ? 25 : day >= 10 ? 26 : 27) * 8;
 clipped_text(pixels,24,32,day_x-32,name,0xff17241c);
 co_text(pixels,day_x,32,Text_Get(0xc00000ad));
 port_power_draw_upper_number(pixels,MAP_STATE->day,240,32);
 for(unsigned i=0;i<ARRAY_COUNT(headers);++i)co_text(pixels,column[i],64,Text_Get(headers[i]));

 unsigned properties[ARMY_SLOT_COUNT]={0};
 intel_status_count_properties(properties);
 int fog=MAP_STATE->unk_1c4->fog || MAP_STATE->unk_1c4->weather==WEATHER_RAIN;
 for(unsigned slot=1;slot<=MAP_STATE->unk_1c4->playerCount && slot<ARMY_SLOT_COUNT;++slot){
  const Player *player=&MAP_STATE->players[slot];
  unsigned built=0,lost=0;
  for(unsigned type=1;type<UNIT_TYPE_COUNT;++type){
   built+=player->unitsBuilt[type];
   lost+=player->unitsLost[type];
  }
  int y=80+(int)(slot-1)*16;
  int concealed=fog && player->team!=MAP_STATE->players[MAP_STATE->currentPlayer].team;
  int hide_properties=concealed && !MAP_STATE->propertyGoal;
  if(player->defeated)co_text(pixels,16,y,Text_Get(0xc00000a4));
  else if (player->armyColour>=1 && player->armyColour<=5)
   intel_icon(pixels,ICON_ARMY_BANNERS-1+player->armyColour,8,y,1);
  intel_status_value(pixels,64,y,built,0);
  intel_status_value(pixels,96,y,lost,0);
  if(player->defeated){
   co_text(pixels,128,y,"-");
   co_text(pixels,184,y,"-");
   co_text(pixels,240,y,"-");
  }else{
   intel_status_value(pixels,128,y,properties[slot],hide_properties);
   intel_status_value(pixels,184,y,(unsigned)player->unk_08,hide_properties);
   intel_status_value(pixels,240,y,(unsigned)player->funds,concealed);
  }
 }
 co_text(pixels,8,144,Text_Get(0xc00000a9));
 intel_status_value(pixels,128,144,properties[0],
                    fog && !MAP_STATE->propertyGoal);
 /* StatusScreen_AddButton uses the original 32x32 Back control. */
 for (int tile=0;tile<16;++tile)
  popup_sprite(pixels,popup_controls+512+tile*32,popup_cursor_palette,
               224+(tile%4)*8,160+(tile/4)*8);
}

static void intel_rules_draw(u32 *pixels)
{
 if(port_front_battle_rules(pixels,0,rules_row))
  port_task_fault("battle rules assets unavailable");
}

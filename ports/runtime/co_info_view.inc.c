/* PlayerInfo_Init/Draw* resources on the native dual framebuffer. */
#include "game/force_rank_screen.h"
#include "game/skills.h"
#include "native_presentation.h"
#include "campaign_skills.h"
/* Read-only deployment preview context, active only during a draw call. */
static unsigned preview_co,preview_army,preview_slot,preview_count;
static u8 preview_cos[8],preview_armies[4];
static ForceRankSet preview_skills;
int port_front_battle_background(u32 *,unsigned);
static u8 co_body[16384];
static unsigned co_body_key,co_body_size;
static u32 co_layer[256*192];
static unsigned info_player(void){return info_co_slot/2+1;}
static unsigned info_slot(void){return info_co_slot&1;}
static unsigned info_id(void){if(preview_co)return preview_co;Player *p=&MAP_STATE->players[info_player()];return info_slot()?p->back.id:p->front.id;}
static unsigned info_army(void){return preview_co?preview_army:MAP_STATE->players[info_player()].armyColour;}
static int preview_has_skill(unsigned skill){for(unsigned i=0;i<4;++i)if(preview_skills[i]==skill)return 1;return 0;}
static void co_info_select(int direction){
 unsigned i,total=MAP_STATE->unk_1c4->playerCount*2;if(!total)return;
 for(i=0;i<total;++i){info_co_slot=(info_co_slot+(direction>0?1:total-1))%total;if(info_id()){port_unit_audio_effect(0x10002);return;}}
}
static void co_piece(u32 *pixels,const u8 *tiles,unsigned length,const u8 *pal,const u8 *oam,int x,int y,int flip){
 static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};
 unsigned i,count=oam[0]|oam[1]<<8;
 for(i=count;i-- >0;){unsigned a=oam[2+i*6]|oam[3+i*6]<<8,b=oam[4+i*6]|oam[5+i*6]<<8,c=oam[6+i*6]|oam[7+i*6]<<8,shape=a>>14,sz=b>>14,dx,dy,w,h;int ox=b&511,oy=a&255;
  if(shape>2)continue;
  if(ox>=256)ox-=512;
  if(oy>=128)oy-=256;
  w=widths[shape][sz];h=heights[shape][sz];
  for(dy=0;dy<h;++dy)for(dx=0;dx<w;++dx){unsigned sx=b&0x1000?w-1-dx:dx,sy=b&0x2000?h-1-dy:dy,at=((c&1023)+(sy/8)*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2;int px=flip?x-ox-1-(int)dx:x+ox+(int)dx,py=y+oy+(int)dy;
   if(at<length && px>=0 && px<256 && py>=0 && py<192){unsigned ink=tiles[at]>>((sx&1)*4)&15;if(ink)pixels[py*256+px]=unit_colour(pal[ink*2]|pal[ink*2+1]<<8);}
  }
 }
}
static void co_text(u32 *pixels,int x,int y,const char *s){
 while(*s && x<256){u16 glyph[64]={0};unsigned ch=(u8)*s++;int gx,gy,w;if(ch<32)continue;w=Font_DrawGlyph(ch,glyph,0,0);
  for(gy=0;gy<16;++gy)for(gx=0;gx<w;++gx){unsigned ink=((u8*)glyph)[gx/8*64+gy*4+(gx&7)/2]>>((gx&1)*4)&15;int px=x+gx,py=y+gy;
   if(ink && px>=0 && px<256 && py>=0 && py<192)pixels[py*256+px]=unit_colour(popup_palette[ink*2]|popup_palette[ink*2+1]<<8);
  }x+=w+1;
 }
}
static void co_block(u32 *pixels,const char *text,int x,int y,unsigned width,int bottom){
 extern u8 Ov000_gGlyphWidths[];char line[128];unsigned n=0,w=0,last=0,guard=0;
 while(*text && guard++<4096 && y<bottom){unsigned ch=(u8)*text++;
  if(ch==9 || ch==10){if(*text)++text;continue;}
  if(ch==13 || ch==14 || ch==15){line[n]=0;co_text(pixels,x,y,line);n=w=last=0;y+=16;continue;}
  if(ch<32)continue;
  if(w+Ov000_gGlyphWidths[ch]+1>width || n==126){
   if(last){unsigned j,cut=last;line[cut]=0;co_text(pixels,x,y,line);for(j=cut+1;j<n;++j)line[j-cut-1]=line[j];n-=cut+1;w=0;for(j=0;j<n;++j)w+=Ov000_gGlyphWidths[(u8)line[j]]+1;last=0;}
   else{line[n]=0;co_text(pixels,x,y,line);n=w=last=0;}
   y+=16;if(y>=bottom)break;
  }
  if(ch==' ')last=n;
  line[n++]=(char)ch;w+=Ov000_gGlyphWidths[ch]+1;
 }
 if(n && y<bottom){line[n]=0;co_text(pixels,x,y,line);}
}
static void co_number(u32 *p,unsigned value,int x,int y,unsigned first){char s[12];unsigned i;snprintf(s,sizeof(s),"%u",value);for(i=0;s[i];++i)intel_icon(p,first+s[i]-'0',x+(int)i*8,y,1);}
static void co_unit_icon(u32 *p,unsigned owner,unsigned type,int x,int y){
 extern u16 gArmyPalettes[][16];u8 *UnitIcons_GetTiles(void);int Player_GetUnitIconTile(int,int);unsigned dx,dy,base,army=preview_co?preview_army:MAP_STATE->players[owner].armyColour;
 if(preview_co){extern u16 data_ov000_022f5d88[][27];if(army<1 || army>5 || type>=27)return;base=data_ov000_022f5d88[army-1][type]*128;}else base=Player_GetUnitIconTile(owner,type)*32;
 if(army<1 || army>5)return;
 for(dy=0;dy<16;++dy)for(dx=0;dx<16;++dx){unsigned sx=owner==1 || owner==3?15-dx:dx,at=base+((dy/8)*2+sx/8)*32+(dy&7)*4+(sx&7)/2,ink;int px=x+(int)dx,py=y+(int)dy;
  if(at>=136*32 || px<0 || px>=256 || py<0 || py>=192)continue;
  ink=UnitIcons_GetTiles()[at]>>((sx&1)*4)&15;if(ink)p[py*256+px]=unit_colour(gArmyPalettes[army-1][ink]);
 }
}
static void co_info_lower(u32 *pixels){
 unsigned i,p,slot,co=info_id()&CO_ID_MASK,variant;int MainLoop_GetFrameCount(void);
 extern u8 port_co_mood_palettes[CO_COUNT][8][32];int Co_GetSavedPictureVariant(int);int Co_GetSavedPaletteVariant(int);
 if(!popup_load())return;
 if(port_front_battle_background(pixels,(unsigned)MainLoop_GetFrameCount()-co_info_epoch+384))return;
 /* Source layer 2 alpha: 12/16 foreground, 4/16 wallpaper. */
 {u8 map[2048]={0};for(i=0;i<sizeof(co_info_lower_map);i+=2){map[i]=co_info_lower_map[i];map[i+1]=co_info_lower_map[i+1]&15;}
  if(port_text_bg(co_info_lower_tiles,sizeof(co_info_lower_tiles),map,sizeof(map),co_info_lower_palette,sizeof(co_info_lower_palette),4,32,32,0,0,co_layer))return;
  for(i=0;i<256*192;++i)if(co_layer[i]){u32 a=co_layer[i],b=pixels[i];pixels[i]=0xff000000|((((a>>16&255)*12+(b>>16&255)*4)/16)<<16)|((((a>>8&255)*12+(b>>8&255)*4)/16)<<8)|(((a&255)*12+(b&255)*4)/16);}
 }
 /* Original Window_DrawFrame rectangle (2,0,28,4). */
 for(p=0;p<4;++p)for(i=0;i<28;++i){unsigned t=p==0?(i==0?1:i==27?3:2):p==3?(i==0?7:i==27?9:8):(i==0?4:i==27?6:5);popup_sprite(pixels,popup_frame+t*32,popup_palette,16+(int)i*8,(int)p*8);}
 for(p=1;p<=(preview_co?preview_count:MAP_STATE->unk_1c4->playerCount);++p)for(slot=0;slot<2;++slot){unsigned c=preview_co?preview_cos[(p-1)*2+slot]:(slot?MAP_STATE->players[p].back.id:MAP_STATE->players[p].front.id);unsigned army=preview_co?preview_armies[p-1]:MAP_STATE->players[p].armyColour;if(c && army>=1 && army<=5)intel_icon(pixels,80+army-1,24+(int)(p-1)*40+(int)slot*16,8,1);}
 variant=(info_id()&CO_CLONE)?0:(unsigned)Co_GetSavedPictureVariant(co);
 if(variant>1)variant=0;
 {unsigned palette=(info_id()&CO_CLONE)?CO_CLONE_PALETTE:(unsigned)Co_GetSavedPaletteVariant(co);if(palette>7)palette=0;co_piece(pixels,co_info_faces[co][variant],384,port_co_mood_palettes[co][palette],co_info_face_oam,208,8,1);}
 {unsigned c;int x=24+(int)(info_player()-1)*40+(int)info_slot()*16;for(c=0;c<4;++c)popup_sprite(pixels,popup_controls+256+c*64,popup_cursor_palette,x+((c&1)?16:0)-4,8+((c&2)?16:0)-4);}
 co_number(pixels,info_page+1,208,32,150);intel_icon(pixels,162,216,32,1);co_number(pixels,4,224,32,150);
 if(info_page==0){co_block(pixels,Text_Get(gCoTable[co].profiles[0].id),8,40,240,128);co_block(pixels,Text_Get(gCoTable[co].profiles[1].id),8,128,240,192);}
 else if(info_page==1){unsigned skill,row=0;intel_icon(pixels,66,80,40,1);co_text(pixels,96,40,Text_Get(0x80000038));
  {BOOL Skills_AreDisabled(void);if(preview_co || info_player()!=1 || !Skills_AreDisabled())
  for(skill=SKILL_RANK_BRUISER;skill<SKILL_ID_COUNT && row<4;++skill)if(preview_co?preview_has_skill(skill):CheckSkillsEquipped(MAP_STATE->players[info_player()].skills[info_slot()],skill)){
   unsigned t;int y=56+(int)row*16;for(t=0;t<4;++t)popup_sprite(pixels,co_info_skill_tiles+(skill-32)*128+t*32,co_info_skill_palette,8+(t&1)*8,y+(t/2)*8);
   co_text(pixels,24,y,Text_Get(Ov000_gForceRankTable[skill].name.id));co_block(pixels,Text_Get(Ov000_gForceRankTable[skill].description.id),96,y,152,y+16);++row;
  }}
 }
 else if(info_page==2){unsigned power;for(power=1;power<=2;++power){int y=(power==1 || co==CO_VON_BOLT)?40:112;if(co==CO_VON_BOLT && power==1)continue;
  intel_icon(pixels,18+power,80,y,1);co_text(pixels,96,y,Text_Get(gCoTable[co].blocks[power].name.id));co_block(pixels,Text_Get(gCoTable[co].profiles[power+1].id),8,y+16,240,y==40?112:192);
 }}else{int GetCoRangeBonus(int,int,int,int),GetCoMoveBonus(int,int,int,int),Player_GetFirepowerBonus(int,int,int,int),Player_GetSlotFirepower(int,int,int,int,int),GetUnitCombatClass(int);BOOL GameFlag_IsSet(int);
  for(i=0;i<30;++i){unsigned type=co_info_unit_rows[i];int x=8+(int)(i%5)*48,y=40+(int)(i/5)*24,state=(preview_co || info_slot())?0:MAP_STATE->players[info_player()].front.powerState,bonus,fp,step;
   if(!type || (type==UNIT_OOZIUM && !GameFlag_IsSet(43)))continue;
   co_unit_icon(pixels,info_player(),type,x,y);
   int move=0,range=0,fire=0;
   if(preview_co){unsigned cls=Ov000_gUnitStats[type].unitClass,combat=GetUnitCombatClass(type);if(cls!=UNIT_CLASS_ALL){const CoStatRow *a=gCoTable[co].blocks[0].statRows[cls],*b=gCoTable[co].blocks[0].statRows[combat];move=a->movement;range=a->range;fire=a->firepower;if(cls!=UNIT_CLASS_FOOT){move+=b->movement;range+=b->range;fire+=b->firepower;}if(combat==UNIT_CLASS_TRANSPORT && preview_has_skill(SKILL_RANK_APC_BOOST))++move;fire+=5*preview_has_skill(SKILL_PARTNER_TEAMWORK)+8*preview_has_skill(SKILL_PARTNER_SYNERGY);if(combat==UNIT_CLASS_DIRECT_COMBAT)fire+=5*preview_has_skill(SKILL_RANK_BRUISER)+8*preview_has_skill(SKILL_RANK_BRAWLER);if(combat==UNIT_CLASS_INDIRECT_COMBAT)fire+=5*preview_has_skill(SKILL_RANK_SHARPSHOOTER)+8*preview_has_skill(SKILL_RANK_SNIPER);}}
   else {range=GetCoRangeBonus(info_player(),info_slot(),state,type);move=GetCoMoveBonus(info_player(),info_slot(),state,type);}
   bonus=range;if(bonus)intel_icon(pixels,175,x+16,y+8,1);else{bonus=move;if(bonus)intel_icon(pixels,174,x+16,y+8,1);}
   if(bonus>=-2 && bonus<=3 && bonus)intel_icon(pixels,bonus<0?178+bonus:177+bonus,x+24,y+8,1);
   if(GetUnitCombatClass(type)==UNIT_CLASS_TRANSPORT || GetUnitCombatClass(type)==UNIT_CLASS_EXPLODES)continue;
   fp=preview_co?fire:info_slot()?Player_GetSlotFirepower(info_player(),info_slot(),0,type,0):Player_GetFirepowerBonus(info_player(),0,state,type);step=fp<0?-((-fp+4)/5):(fp+4)/5;if(step<-20)step=-20;if(step>20)step=20;intel_icon(pixels,245+step,x+16,y,1);
  }
 }
 {static const u8 back[]={1,0,0,0,0,128,0,0},arrow[]={1,0,0,0,0,64,0,0};
  co_piece(pixels,popup_controls+512,512,popup_cursor_palette,back,224,160,0);
  if(info_page<3)co_piece(pixels,co_info_arrows+1664,128,popup_cursor_palette,arrow,120,176,0);
  if(info_page>0)co_piece(pixels,co_info_arrows+1536,128,popup_cursor_palette,arrow,120,24,0);
 }
}
int port_menu_draw_upper(u32 *pixels){
 unsigned i,co,variant,palette,army,partner,row=0;u8 map[2048]={0};int MainLoop_GetFrameCount(void);int Co_GetSavedPictureVariant(int),Co_GetSavedPaletteVariant(int),Co_GetTagStars(int,int),ExperienceToRank(int);u32 File_UnpackTo(void *,const char *);
 extern u8 port_co_mood_palettes[CO_COUNT][8][32];
 if(!preview_co && active && battle==3)return factory_upper(pixels);
 if(!preview_co && active && battle==MENU_INTEL_RULES){
  if(port_front_battle_rules(pixels,1,rules_row))port_task_fault("battle rules assets unavailable");
  return 1;
 }
 if(!preview_co && (!active || battle!=6))return 0;
 co=info_id()&CO_ID_MASK;army=info_army();if(army<1 || army>5)army=1;
 variant=info_id()&CO_CLONE?0:(unsigned)Co_GetSavedPictureVariant(co);palette=info_id()&CO_CLONE?CO_CLONE_PALETTE:(unsigned)Co_GetSavedPaletteVariant(co);if(variant>1)variant=0;if(palette>7)palette=0;
 if(port_front_battle_background(pixels,(unsigned)MainLoop_GetFrameCount()-co_info_epoch))return 1;
 memcpy(map,co_info_upper_map,sizeof(co_info_upper_map));
 {const u8 *block=co_info_upper_frames+(army-1)*28;unsigned x,w=block[0]+1,h=block[1]+1,at=2;int y;
  for(y=(int)h-1;y>=0;--y)for(x=0;x<w;++x){unsigned target=((unsigned)y*32+4+x)*2;map[target]=block[at++];map[target+1]=block[at++];}
  for(i=1;i<sizeof(map);i+=2)map[i]=(map[i]&15)|((army-1)<<4);
 }
 if(!port_text_bg(co_info_upper_tiles,sizeof(co_info_upper_tiles),map,sizeof(map),co_info_upper_palette,sizeof(co_info_upper_palette),4,32,32,0,0,co_layer))for(i=0;i<256*192;++i)if(co_layer[i])pixels[i]=co_layer[i];
 co_piece(pixels,co_info_names[co],384,co_info_name_palette,co_info_name_oam,8,17,0);
 for(partner=1;partner<CO_COUNT && row<3;++partner){int stars=Co_GetTagStars(co,partner);if(!stars)continue;co_piece(pixels,co_info_names[partner],384,co_info_name_palette,co_info_name_oam,8,65+(int)row*16,0);for(i=0;i<(unsigned)stars;++i)intel_icon(pixels,197,56+(int)i*16,64+(int)row*16,1);++row;}
 intel_icon(pixels,139,56,16,1);
 {unsigned exp=info_id()&CO_CLONE?0:gPlayRecords.coRecords[co].experience,rank=(unsigned)ExperienceToRank((int)exp);if(rank==100)intel_icon(pixels,213,88,16,1);else co_number(pixels,rank,rank>=10?88:96,16,140);intel_icon(pixels,160,64,32,1);co_number(pixels,exp%1000,exp%1000>=100?72:exp%1000>=10?80:88,32,150);intel_icon(pixels,161,96,32,1);}
 if(!preview_co){Player *shown=&MAP_STATE->players[co_slide.prevCoButton/2+1];unsigned id=(co_slide.prevCoButton&1)?shown->back.id:shown->front.id;co=id&CO_ID_MASK;variant=id&CO_CLONE?0:(unsigned)Co_GetSavedPictureVariant(co);palette=id&CO_CLONE?CO_CLONE_PALETTE:(unsigned)Co_GetSavedPaletteVariant(co);if(variant>1)variant=0;if(palette>7)palette=0;}
 if(co && *co_info_body_files[co][variant]){unsigned key=co*2+variant+1;if(co_body_key!=key){char path[64];snprintf(path,sizeof(path),"/syogun/%s",co_info_body_files[co][variant]);port_file_register(co_body,sizeof(co_body));co_body_size=File_UnpackTo(co_body,path);co_body_key=key;}co_piece(pixels,co_body,co_body_size,port_co_mood_palettes[co][palette],co_info_body_oam,184+(preview_co?0:co_slide.slideX),128,0);}
 return 1;
}
int port_menu_co_preview_draw(u32 *pixels,int top,unsigned co,unsigned page,unsigned slot,unsigned count,const u8 *cos,const u8 *armies){
 if(!co || co>=CO_COUNT || slot>=count*2 || count>4 || !count)return -1;
 unsigned old_page=info_page,old_slot=info_co_slot,old_epoch=co_info_epoch;
 preview_co=co;preview_slot=slot;preview_count=count;memcpy(preview_cos,cos,count*2);memcpy(preview_armies,armies,count);preview_army=armies[slot/2];
 port_skill_read_for(co,PORT_CAMPAIGN_SKILL_SET,preview_skills);info_page=page>3?3:page;info_co_slot=slot;co_info_epoch=0;
 int result=0;if(top){if(!port_menu_draw_upper(pixels))result=-1;}else co_info_lower(pixels);
 preview_co=0;info_page=old_page;info_co_slot=old_slot;co_info_epoch=old_epoch;return result;
}
static void options_help(u32 *pixels)
{
 static const u32 visual[]={0xc00002c2,0xc00002be,0xc00002bf,0xc00002c0,0xc00002c1};
 unsigned action=delete_pick?OPTION_DELETE:option_actions[gMenuCursor->selectedId];
 const u32 help[]={0xc00002c7,0xc00002c8,MAP_STATE->musicReady?0xc00002f7:0xc00002f8,
                   visual[MAP_STATE->visualMode%5],0xc00002cb};
 u32 ref=help[action];
 if(action==OPTION_YIELD && MAP_STATE->gameMode==GAME_MODE_CAMPAIGN)ref=0xc00002c9;
 if(action==OPTION_YIELD && MAP_STATE->gameMode==GAME_MODE_SURVIVAL)ref=0xc00002ca;
 menu_help_draw(pixels,ref);
}
int port_menu_field_input(unsigned pressed){
 unsigned slot;if(!delete_pick)return 0;
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(PortRetailAi_CaptureViewPending())return 1;
#endif
 if(pressed&PAD_BUTTON_B){delete_pick=0;return 1;}
 if(!(pressed&PAD_BUTTON_A))return 1;
 if(MAP_STATE->cursorX<0 || MAP_STATE->cursorY<0 || MAP_STATE->cursorX>=MAP_STATE->unk_1c4->mapWidth || MAP_STATE->cursorY>=MAP_STATE->unk_1c4->mapHeight)return 1;
 slot=MAP_TILES->unitAt[MAP_TILE_INDEX(MAP_STATE->cursorX,MAP_STATE->cursorY)];
 if(!slot || (slot>>6)+1!=MAP_STATE->currentPlayer || (MAP_STATE->units[slot].flags&MAP_UNIT_WAITED)){
  delete_pick=0;return 1;
 }
#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(!PortTile_DeleteStart(slot))return 1;
#else
 {void Unit_Remove(int,int);Unit_Remove((int)slot,1);Map_RebuildUnitTiles();}
#endif
 if(MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN && gPlayRecords.unitsDeleted<999999)++gPlayRecords.unitsDeleted;
 /* Stay in delete mode. The effect scheduler blocks input and checks match end. */
#ifndef AWDS_RETAIL_AI_INTEGRATION
 port_match_check();
#endif
 return 1;
}

const u8 *port_co_small_face(unsigned co)
{
 int Co_GetSavedPictureVariant(int co);
 unsigned variant=Co_GetSavedPictureVariant(co);
 return co_info_faces[co][variant>1?0:variant];
}

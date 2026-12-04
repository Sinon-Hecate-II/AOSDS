/* SecondScreen_DrawPlayerRow and PlayerHud_DrawSlot: original upper HUD art. */
#include "native_presentation.h"
void port_power_draw_army_icon(u32 *pixels,unsigned player,unsigned kind,int x,int y){
 Player *p=&MAP_STATE->players[player];unsigned army=p->armyColour?p->armyColour:player,style=p->armyStyle?p->armyStyle:player,base,row;
 if(army>5 || style>5 || !army || !style)return;
 base=kind==0?(style-1)*2:kind==1?10+(army-1)*2:20;
 row=kind==0?army-1:kind==1?5:army+5;
 for(unsigned dy=0;dy<16;++dy)for(unsigned dx=0;dx<16;++dx){unsigned at=(base+(dy/8)*32+dx/8)*32+(dy&7)*4+(dx&7)/2,ink;int px=x+dx,py=y+dy;
  if(at>=sizeof(army_row_tiles)||row*32+32>sizeof(army_row_palettes)||px<0||px>=256||py<0||py>=192)continue;
  ink=army_row_tiles[at]>>((dx&1)*4)&15;if(ink)pixels[py*256+px]=colour(army_row_palettes+row*32,ink);
 }
}
void port_power_draw_upper_number(u32 *pixels,unsigned value,int right_x,int y){
 do {unsigned digit=value%10;for(unsigned dy=0;dy<16;++dy)for(unsigned dx=0;dx<8;++dx){unsigned at=(digit*2+dy/8)*32+(dy&7)*4+dx/2,ink=upper_digits[at]>>((dx&1)*4)&15;int px=right_x+dx,py=y+dy;if(ink&&px>=0&&px<256&&py>=0&&py<192)pixels[py*256+px]=colour(upper_digit_palette,ink);}right_x-=8;value/=10;}while(value);
}
void port_power_draw_upper_hud(u32 *pixels,unsigned player,int x,int y,int concealed){
 Player *p=&MAP_STATE->players[player];u8 pal[32];unsigned army=p->armyColour?p->armyColour:player;const u8 tiny[]={1,0,0,0,0,0,0,0};
 memcpy(pal,power_palettes+((army-1)%5)*32,32);
 {unsigned co=p->front.id&CO_ID_MASK;int ready=CanUseCoPowerStrict(player,0)||(!gCoTable[co].powerStars&&CanUseSuperPower(player,0));const u8 *cycle=(ready?power_ready_colours:power_idle_colours)+((MainLoop_GetFrameCount()>>2)&15)*2;pal[30]=cycle[0];pal[31]=cycle[1];}
 piece(pixels,upper_hud_frames,sizeof(upper_hud_frames),pal,p->front.id&&p->back.id?upper_pair_oam:upper_single_oam,p->front.id&&p->back.id?32:0,x,y);
 piece(pixels,power_tiles,sizeof(power_tiles),pal,upper_money_oam,20,x+4,y+14);
 if(concealed)port_ui_text(pixels,x+48,y+10,"?",0xffffffff);
 else {unsigned value=p->funds<0?0:(unsigned)p->funds;int px=x+56;do{piece(pixels,power_tiles,sizeof(power_tiles),pal,tiny,22+value%10,px,y+14);value/=10;px-=7;}while(value);}
 for(unsigned slot=0;slot<2;++slot){PlayerCo *c=slot?&p->back:&p->front;unsigned co=c->id&CO_ID_MASK,charge=c->charge,star=PowerStarCharge(player,slot),cop,super;int yy=y+slot*20;
  if(!co)continue;
  piece(pixels,port_co_faces[co-1],256,port_co_palettes[co],upper_face_oam,0,x+32,yy);
  /* CoPanel_Draw retains the portrait when the tutorial hides the meter. */
  if(!MAP_STATE->unk_5c)continue;
  if(slot && p->tagPowerHalf==TAG_POWER_BACK)continue;
  if(!slot && p->front.powerState){const u8 *shape=p->tagPowerHalf?upper_tag_oam:p->front.powerState==POWER_CO?upper_power_oam:upper_super_power_oam;unsigned base=p->tagPowerHalf?56:p->front.powerState==POWER_CO?32:42;int px=p->tagPowerHalf?x-32:p->front.powerState==POWER_CO?x-8:x-24;piece(pixels,power_tiles,sizeof(power_tiles),pal,shape,base,px,yy);continue;}
  cop=gCoTable[co].powerStars;super=gCoTable[co].superStars;if(!star)continue;
  for(unsigned i=0;i<super;++i){unsigned fill=charge>=star?3:charge/(star/4)>=3?2:charge/(star/4);int bob=c->charge>=(i<cop?cop:super)*star?power_bounce[(MainLoop_GetFrameCount()+32-i)%32]:0;
   piece(pixels,power_tiles,sizeof(power_tiles),pal,i<cop?upper_star_oam:upper_super_oam,(i<cop?8:12)+fill*(i<cop?1:2),x+24-(int)i*6,yy+6-bob);charge=charge>star?charge-star:0;
  }
 }
}

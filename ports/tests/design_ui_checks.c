#include <stdio.h>
#include <stdlib.h>
#include "../runtime/design_ui_layout.h"
#include "../runtime/design_cursor_cells.h"
#include "../runtime/design_name_entry.h"
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%s:%d: %s\n",__FILE__,__LINE__,#x);return 1;} }while(0)
static int palette(int units,unsigned count)
{
 for(unsigned i=0;i<count;i++){
  PortDesignRect r=port_design_palette_rect(i,units,count);
  CHECK(r.x>=0 && r.y>=0 && r.x+r.w<=256 && r.y+r.h<=192);
  CHECK(port_design_palette_hit(r.x+r.w/2,r.y+r.h/2,units,count)==i);
  for(unsigned j=0;j<i;j++){
   PortDesignRect q=port_design_palette_rect(j,units,count);
   CHECK(r.x>=q.x+q.w || q.x>=r.x+r.w || r.y>=q.y+q.h || q.y>=r.y+r.h);
  }
  CHECK(port_design_palette_move(i,count,units,-1,0)==(i+count-1)%count);
  CHECK(port_design_palette_move(i,count,units,1,0)==(i+1)%count);
  CHECK(port_design_palette_move(i,count,units,0,1)<count);
  CHECK(port_design_palette_move(i,count,units,0,-1)<count);
 }
 return 0;
}
static int mock_width(const void *s){return (int)strlen(s)*5;}
static int name_entry(void)
{
 CHECK(port_design_name_char(0)=='A' && port_design_name_char(25)=='Z');
 CHECK(port_design_name_char(30)=='a' && port_design_name_char(60)=='0');
 CHECK(port_design_name_char(74)==' ' && !port_design_name_char(75));
 for(unsigned i=0;i<PORT_NAME_KEYS;i++){
  int x=14+(i%15)*16,y=48+(i/15)*16,last=-1;
  CHECK(port_design_name_hit(x,y)==(int)i);
  CHECK(port_design_name_move(i,&last,1,0)<PORT_NAME_KEYS);
  CHECK(port_design_name_move(i,&last,-1,0)<PORT_NAME_KEYS);
  unsigned next=port_design_name_move(i,&last,0,1);
  CHECK(next<PORT_NAME_COUNT);
  CHECK(port_design_name_move(next,&last,0,-1)==i);
 }
 CHECK(port_design_name_hit(44,132)==PORT_NAME_CANCEL);
 CHECK(port_design_name_hit(124,132)==PORT_NAME_OK);
 CHECK(port_design_name_hit(212,132)==PORT_NAME_DELETE);
 CHECK(port_design_name_hit(80,132)==-1);
 char name[PORT_NAME_CAPACITY]={0};
 CHECK(!port_design_name_nonblank("   "));
 for(unsigned i=0;i<12;i++)CHECK(port_design_name_append(name,'A',mock_width));
 CHECK(!port_design_name_append(name,'B',mock_width));
 CHECK(strlen(name)==12 && port_design_name_nonblank(name));
 const char imported[16]="ABCDEFGHIJKLMNOP";
 port_design_name_copy(name,imported);CHECK(strlen(name)==16 && name[16]==0);
 CHECK(!port_design_name_append(name,'X',mock_width));
 return 0;
}
int main(int argc,char **argv)
{
 CHECK(!name_entry());
 for(unsigned age=0;age<192;++age)for(unsigned row=0;row<20;++row){
  unsigned phase=age%64;
  CHECK(port_design_preview_unit_visible(age,row,20)==(phase>=22 || (age>=64 && phase==0 && row>=10)));
 }
 CHECK(!port_design_preview_unit_visible(64,10,21));
 CHECK(port_design_preview_unit_visible(64,11,21));
 CHECK(!port_design_retail_entry(0,1,26).w);
 CHECK(port_design_retail_move(5,0,18,1,0)==0);
 CHECK(port_design_retail_move(0,0,18,0,-1)==12);
 CHECK(port_design_retail_move(7,1,26,1,0)==1);
 CHECK(port_design_retail_move(7,1,26,0,1)==7);
 CHECK(port_design_retail_move(7,1,27,0,1)==14);
 for(unsigned count=26;count<=27;++count)for(unsigned i=1;i<count;++i){
  CHECK(port_design_retail_move(i,1,count,1,0)>=1 && port_design_retail_move(i,1,count,1,0)<count);
  CHECK(port_design_retail_move(i,1,count,-1,0)>=1 && port_design_retail_move(i,1,count,-1,0)<count);
  CHECK(port_design_retail_move(i,1,count,0,-1)>=1 && port_design_retail_move(i,1,count,0,-1)<count);
  CHECK(port_design_retail_move(i,1,count,0,1)>=1 && port_design_retail_move(i,1,count,0,1)<count);}

 for(unsigned i=0;i<18;++i){PortDesignRect r=port_design_retail_entry(i,0,18);
  CHECK(r.x==6+(int)(i%6)*32 && r.y==(i<6?28:i<12?70:118));CHECK(r.w==24 && r.h==31);}
 for(unsigned i=1;i<26;++i){PortDesignRect r=port_design_retail_entry(i,1,26);CHECK(r.x>=0 && r.x+r.w<=256 && r.y>=24 && r.y+r.h<=159);}
 for(unsigned i=0;i<5;++i){PortDesignRect r=port_design_retail_army(0,i);CHECK(r.x>=200 && r.y>=102 && r.x+r.w<=256 && r.y+r.h<=159);}
 for(unsigned i=0;i<4;++i){PortDesignRect r=port_design_retail_army(1,i);CHECK(r.x>=210 && r.y>=110 && r.x+r.w<=256 && r.y+r.h<=159);}

 for(int units=0;units<2;++units){
  PortDesignWindow w=port_design_palette_window(0,units,0);
  CHECK(w.left==(units?144:240) && w.top==16 && w.bottom==17);
  for(unsigned age=1;age<=64;++age){PortDesignWindow n=port_design_palette_window(age,units,0);
   CHECK(n.left<=w.left && n.right>=w.right && n.top>=w.top && n.bottom>=w.bottom);w=n;}
  CHECK(w.done && w.left==0 && w.right==255 && w.top==20 && w.bottom==159);
  w=port_design_palette_window(0,units,1);
  for(unsigned age=1;age<=64;++age){PortDesignWindow n=port_design_palette_window(age,units,1);
   CHECK(n.top>=w.top && n.bottom<=w.bottom);w=n;}
  CHECK(w.done && w.top==96 && w.bottom==97);
 }
 const unsigned scale[]={256,224,160,112,16,0,0,0,0,128,224,256};
 for(unsigned i=0;i<12;++i)CHECK(port_design_palette_scale(i)==scale[i]);
 CHECK(port_design_palette_scale(12)==256);
 CHECK(PORT_DESIGN_INTRO_DELAY==30 && PORT_DESIGN_SLOT_WAIT==2);
 CHECK(PORT_DESIGN_FILL_BEFORE==32 && PORT_DESIGN_FILL_AFTER==33);
 CHECK(PORT_DESIGN_SAVE_EMPTY_WAIT==2 && PORT_DESIGN_SAVE_OVERWRITE_WAIT==32);
 for(unsigned button=0;button<8;++button){
  int target=(int)button*32;
  CHECK(port_design_toolbar_x(button,0,0)==-32);
  CHECK(port_design_toolbar_x(button,0,1)==target);
  int prev=-32,out=target;
  for(unsigned age=1;age<=64;++age){int x=port_design_toolbar_x(button,age,0),y=port_design_toolbar_x(button,age,1);
   CHECK(x>=prev && x<=target && y<=out && y>=-32);prev=x;out=y;}
  CHECK(prev==target && out==-32);
 }
 for(unsigned slot=0;slot<3;++slot){PortDesignRect r=port_design_slot_row(slot);CHECK(r.x==24 && r.y==48+(int)slot*16 && r.w==80 && r.h==16);}
 CHECK(port_design_name_fade(0,0)==0 && port_design_name_fade(16,0)==16 && port_design_name_fade(32,0)==32);
 CHECK(port_design_name_fade(0,1)==32 && port_design_name_fade(32,1)==0);
 CHECK(!palette(0,12));CHECK(!palette(0,18));CHECK(!palette(1,26));CHECK(!palette(1,27));
 int scroll=0;
 for(int i=0;i<4;i++){scroll=port_design_scroll_axis(scroll,14,30,16);CHECK(scroll==(i+1)*4);}
 CHECK(port_design_scroll_axis(scroll,12,30,16)==16);
 for(int i=0;i<4;i++){scroll=port_design_scroll_axis(scroll,2,30,16);CHECK(scroll==12-i*4);}
 CHECK(port_design_scroll_axis(0,29,30,16)==224);
 CHECK(port_design_scroll_axis(32,0,8,16)==0);
 CHECK(port_design_cursor_axis(0,16)==4);CHECK(port_design_cursor_axis(16,0)==12);
 CHECK(port_design_cursor_axis(0,32)==32);CHECK(port_design_cursor_axis(2,0)==0);
 uint8_t bad[8]={0};size_t part=0;
 CHECK(!port_design_cursor_frame(bad,sizeof bad,0,0,&part));
 uint8_t attr[]={0xf8,0,0xf8,0x31,0x01,0};PortDesignCursorPart p;
 CHECK(port_design_cursor_part(attr,4096,&p));CHECK(p.x==-8 && p.y==-8 && p.flip==0x3000 && p.offset==32);
 CHECK(!port_design_cursor_part(attr,32,&p));
 if(argc==2){
  FILE *f=fopen(argv[1],"rb");CHECK(f);uint8_t data[8192];size_t n=fread(data,1,sizeof data,f);fclose(f);
  CHECK(n==0x100c);
  unsigned frames=0;
  for(unsigned style=0;style<12;style++)if(style<4 || style>=8){
   for(unsigned tick=0;tick<120;tick++){
    unsigned count=port_design_cursor_frame(data,n,style,tick,&part);CHECK(count>0);
    for(unsigned i=0;i<count;i++)CHECK(port_design_cursor_part(data+part+i*6,4096,&p));
    frames++;
   }
  }
  printf("Validated %u original cursor animation samples\n",frames);
 }
 puts("Design Room geometry, navigation, scroll and cursor tests passed");return 0;
}

#ifndef PORT_DESIGN_UI_LAYOUT_H
#define PORT_DESIGN_UI_LAYOUT_H

/* Screen geometry follows Ov006_AddEntryButtons and the two unit tables.
 * Native draft brushes retain their existing IDs and save format. */
typedef struct PortDesignRect { int x, y, w, h; } PortDesignRect;
static inline int port_design_contains(PortDesignRect r,int x,int y)
{
 return x>=r.x && y>=r.y && x<r.x+r.w && y<r.y+r.h;
}
static inline PortDesignRect port_design_palette_rect(unsigned item,int units,unsigned count)
{
 if(units){
  if(!item)return (PortDesignRect){8,164,48,24}; /* erase is a host shortcut */
  unsigned index=item-1, row=0;
  unsigned first=7, second=count==27?7:6;
  while(index>=(row==0?first:row==1?second:6)){
   index-=row==0?first:row==1?second:6;
   ++row;
  }
  return (PortDesignRect){2+(int)index*35,24+(int)row*33,34,33};
 }
 /* Terrain pictures are 16x32, with a separate 32x16 name below. */
 return (PortDesignRect){2+(int)(item%6)*32,14+(int)(item/6)*48,32,48};
}
static inline unsigned port_design_palette_hit(int x,int y,int units,unsigned count)
{
 for(unsigned i=0;i<count;++i)
  if(port_design_contains(port_design_palette_rect(i,units,count),x,y))return i;
 return count;
}
/* Original Overlay 6 entry positions and MenuButtonTemplate (24x31).
 * Brush zero is a host erase shortcut, not a retail palette cell. */
static inline PortDesignRect port_design_retail_entry(unsigned item,int units,unsigned count)
{
 if(units){
  if(!item || item>=count)return (PortDesignRect){0,0,0,0};
  unsigned index=item-1,row=0;
  while(index>=(row==0?7:row==1 && count==27?7:6)){
   index-=row==0?7:row==1 && count==27?7:6;++row;
  }
  return (PortDesignRect){5+(int)index*35,24+(int)row*33,24,31};
 }
 static const int y[]={28,70,118};
 if(item>=18 || item>=count)return (PortDesignRect){0,0,0,0};
 return (PortDesignRect){6+(int)(item%6)*32,y[item/6],24,31};
}
/* Ov006_AddToolButtons: pages 1,2,4,3,0; positions are in pixels. */
static inline PortDesignRect port_design_retail_army(int units,unsigned owner)
{
 static const PortDesignRect terrain[]={{216,118,16,16},{200,102,16,16},{232,102,16,16},{200,134,16,16},{232,134,16,16}};
 static const PortDesignRect unit[]={{210,110,16,16},{234,110,16,16},{210,134,16,16},{234,134,16,16}};
 if(units)return owner<4?unit[owner]:(PortDesignRect){0,0,0,0};
 return owner<5?terrain[owner]:(PortDesignRect){0,0,0,0};
}
/* Ov006_EntryButtonKeys wraps within a row; up/down follows the
 * overlay's per-entry cursor table (including the short Mega column).
 * In retail, the host erase brush is not part of this grid. */
static inline unsigned port_design_retail_move(unsigned item,int units,unsigned count,int dx,int dy)
{
 if(!count || (!dx && !dy))return item;
 if(!units){
  if(item>=18)return 0;
  if(dx)item=item/6*6+(item%6+6+dx)%6;
  if(dy)item=(item+18+6*dy)%18;
  return item;
 }
 if(!item || item>=count)return 1;
 unsigned index=item-1,row=0,first=0,rows[4]={7,count==27?7:6,6,6};
 while(row<3 && index>=first+rows[row])first+=rows[row++];
 unsigned column=index-first;
 if(dx){column=(column+rows[row]+dx)%rows[row];return first+column+1;}
 static const signed char up25[]={19,19,19,19,19,19,0,-7,-7,-7,-7,-7,-7,-6,-6,-6,-6,-6,-6,-6,-6,-6,-6,-6,-6};
 static const signed char down25[]={7,7,7,7,7,7,0,6,6,6,6,6,6,6,6,6,6,6,6,-19,-19,-19,-19,-19,-19};
 static const signed char up26[]={20,20,20,20,20,20,7,-7,-7,-7,-7,-7,-7,-7,-7,-7,-7,-7,-7,-7,-6,-6,-6,-6,-6,-6};
 static const signed char down26[]={7,7,7,7,7,7,7,7,7,7,7,7,7,-7,6,6,6,6,6,6,-20,-20,-20,-20,-20,-20};
 if(count!=26 && count!=27)return item;
 const signed char *steps=count==27?(dy>0?down26:up26):(dy>0?down25:up25);
 return (unsigned)((int)item+steps[index]);
}
/* The rows are ragged. Move to the nearest entry in the requested row,
 * rather than wrapping through an unsigned subtraction or an empty cell. */
static inline unsigned port_design_palette_move(unsigned selected,unsigned count,int units,int dx,int dy)
{
 if(!count)return 0;
 if(selected>=count)selected=0;
 if(dx)return (unsigned)(((int)selected+dx+(int)count)%(int)count);
 if(!dy)return selected;
 PortDesignRect from=port_design_palette_rect(selected,units,count);
 int best_row=0, best_distance=10000;
 unsigned best=selected;
 for(unsigned i=0;i<count;++i){
  if(i==selected)continue;
  PortDesignRect to=port_design_palette_rect(i,units,count);
  int row=(to.y-from.y)*dy;
  if(row<=0)continue;
  int distance=to.x-from.x;if(distance<0)distance=-distance;
  if(!best_row || row<best_row || (row==best_row && distance<best_distance)){
   best_row=row;best_distance=distance;best=i;
  }
 }
 return best;
}
/* Ov006_ScrollMapView: two-tile margins, 4 pixels per frame, persistent
 * position, clamped for maps smaller than the camera view. */
static inline int port_design_scroll_axis(int scroll,unsigned cursor,unsigned length,unsigned view)
{
 int max=length>view?(int)(length-view)*16:0;
 if(!max)return 0;
 int pos=(int)cursor*16;
 if(scroll<0)scroll=0;
 if(scroll>max)scroll=max;
 /* A pointer jump outside the current view must remain visible. Ordinary
  * movement scrolls one quarter tile per frame until the margin is restored. */
 int left=pos-2*16,right=pos-((int)view-3)*16;
 if(pos<scroll)scroll=left;
 else if(pos>=scroll+(int)view*16)scroll=right;
 else if(scroll>left && pos-scroll<2*16)scroll-=4;
 else if(scroll<right && pos-scroll>((int)view-3)*16)scroll+=4;
 return scroll<0?0:scroll>max?max:scroll;
}
static inline int port_design_cursor_axis(int current,int target)
{
 int delta=target-current;
 if(delta>16 || delta< -16)return target;
 if(delta>4)return current+4;
 if(delta< -4)return current-4;
 return target;
}
/* Ov006 toolbar fixed-point easing: slide from -32, then off towards -48. */
static inline int port_design_toolbar_x(unsigned button,unsigned age,int closing)
{
 int target=(int)button*32, x=(closing?target:-32)*4096;
 int goal=(closing?-48:target+16)*4096;
 for(unsigned i=0;i<age && i<64;++i){
  x+=(goal-x)/(closing?5:6);
  if(closing && x<=-32*4096)return -32;
  if(!closing && x>=target*4096)return target;
 }
 return x/4096;
}
static inline PortDesignRect port_design_slot_row(unsigned slot)
{
 return (PortDesignRect){24,48+(int)slot*16,80,16};
}
static inline unsigned port_design_name_fade(unsigned age,int leaving)
{
 unsigned level=age>=32?32:age;
 return leaving?32-level:level;
}
/* Ov006_UpdateArmyCoPanel states 0-4, 60-62 and 30-32. The
 * original window coordinates are inclusive on the animated axis; keep
 * the native rectangle half-open when compositing. The first two frames
 * load palettes/graphics, the third begins the actual expansion. */
typedef struct PortDesignWindow { int left,top,right,bottom,done; } PortDesignWindow;
static inline PortDesignWindow port_design_palette_window(unsigned age,int units,int closing)
{
 PortDesignWindow w=closing?(PortDesignWindow){0,20,255,159,0}:
  (PortDesignWindow){units?144:240,16,units?145:241,17,0};
 unsigned ticks=closing?age:(age>2?age-2:0);
 for(unsigned i=0;i<ticks && i<64 && !w.done;++i){
  if(closing){
   w.top+=(106-w.top)/3;if(w.top>=96)w.top=96;
   w.bottom+=(86-w.bottom)/3;if(w.bottom<=96)w.bottom=97;
   w.done=w.top==96 && w.bottom==97;
  }else{
   w.left+=(-10-w.left)/2;if(w.left<=0)w.left=0;
   w.right+=(263-w.right)/3;if(w.right>=255)w.right=255;
   w.top+=(28-w.top)/3;if(w.top>=20)w.top=20;
   w.bottom+=(167-w.bottom)/3;if(w.bottom>=159)w.bottom=159;
   w.done=w.left==0 && w.right==255 && w.top==20 && w.bottom==159;
  }
 }
 return w;
}
/* Ov006_gPanelScaleSteps, read from verified overlay 6. 30-32
 * change the page after the first zero and squash horizontally only. */
static inline unsigned port_design_palette_scale(unsigned age)
{
 static const unsigned steps[]={256,224,160,112,16,0,0,0,0,128,224,256};
 return age<sizeof steps/sizeof *steps?steps[age]:256;
}
/* Original event/script slot waits, not frame-rate independent wall time. */
enum {PORT_DESIGN_INTRO_DELAY=30,PORT_DESIGN_SLOT_WAIT=2,
 PORT_DESIGN_FILL_BEFORE=32,PORT_DESIGN_FILL_AFTER=33,
 /* data_ov006_0236b978: wait 1, push, wait 1, corner wipe 25,
  * wait until finished, load, hold 20, opposite wipe 25, wait 1. */
 PORT_DESIGN_WIPE_END=352,PORT_DESIGN_WIPE_SPEED=25,
 PORT_DESIGN_WIPE_FRAMES=(PORT_DESIGN_WIPE_END+PORT_DESIGN_WIPE_SPEED-1)/PORT_DESIGN_WIPE_SPEED,
 PORT_DESIGN_LOAD_PREWAIT=2,PORT_DESIGN_LOAD_HOLD=20,
 PORT_DESIGN_LOAD_WAIT=PORT_DESIGN_LOAD_PREWAIT+PORT_DESIGN_WIPE_FRAMES+1,
 PORT_DESIGN_LOAD_AFTER=PORT_DESIGN_LOAD_HOLD+PORT_DESIGN_WIPE_FRAMES+2,
 PORT_DESIGN_SAVE_EMPTY_WAIT=2,PORT_DESIGN_SAVE_OVERWRITE_WAIT=32,
 PORT_DESIGN_SAVE_AFTER=37};
/* MapPreviewTask_Update: frames 0/1 redraw the upper/lower terrain;
 * frame 22 restores unit dots. At rollover the lower half retains the
 * previous dots for one frame. The first cycle starts with no dots. */
static inline int port_design_preview_unit_visible(unsigned age,unsigned row,unsigned height)
{
 unsigned phase=age&63u;
 return phase>=22 || (age>=64 && phase==0 && row>=((height+1)&~1u)/2);
}

#endif

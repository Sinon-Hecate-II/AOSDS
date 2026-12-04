#ifndef PORT_DESIGN_CURSOR_CELLS_H
#define PORT_DESIGN_CURSOR_CELLS_H
#include <stddef.h>
#include <stdint.h>
/* Original SpriteCells animation layout: frame duration/cell index pairs,
 * then cell parts with the DS shape, size, coordinates and flip flags. */
typedef struct PortDesignCursorPart {
 int x,y;
 unsigned width,height,offset,flip;
} PortDesignCursorPart;
static inline unsigned port_design_cursor_half(const uint8_t *p)
{ return p[0]|(unsigned)p[1]<<8; }
static inline unsigned port_design_cursor_frame(const uint8_t *data,size_t len,unsigned style,unsigned tick,size_t *part)
{
 if(len<4 || style>11)return 0;
 size_t table=port_design_cursor_half(data+2), cells=port_design_cursor_half(data);
 if(table+style*2+2>len)return 0;
 size_t start=table+port_design_cursor_half(data+table+style*2),end=start;
 unsigned total=0;
 while(end+4<=len && port_design_cursor_half(data+end)){
  total+=port_design_cursor_half(data+end);end+=4;
 }
 if(!total || end+4>len)return 0;
 unsigned time=tick%total;
 while(start<end && time>port_design_cursor_half(data+start)){
  time-=port_design_cursor_half(data+start);start+=4;
 }
 if(start>=end)return 0;
 size_t index=cells+2*port_design_cursor_half(data+start+2);
 if(index+2>len)return 0;
 size_t cell=cells+port_design_cursor_half(data+index);
 if(cell+2>len)return 0;
 unsigned count=port_design_cursor_half(data+cell);
 if(count>(len-cell-2)/6)return 0;
 *part=cell+2;return count;
}
static inline int port_design_cursor_part(const uint8_t *p,size_t tiles,PortDesignCursorPart *out)
{
 static const unsigned sizes[3][4][2]={{{8,8},{16,16},{32,32},{64,64}},{{16,8},{32,8},{32,16},{64,32}},{{8,16},{8,32},{16,32},{32,64}}};
 unsigned a=port_design_cursor_half(p),b=port_design_cursor_half(p+2),c=port_design_cursor_half(p+4),shape=a>>14,size=b>>14;
 if(shape>=3)return 0;
 unsigned w=sizes[shape][size][0],h=sizes[shape][size][1],offset=(c&1023)*32;
 if(offset+w*h/2>tiles)return 0;
 *out=(PortDesignCursorPart){(int)(b&255)-(int)(b&256),(int)(a&127)-(int)(a&128),w,h,offset,b&0x3000};
 return 1;
}
#endif

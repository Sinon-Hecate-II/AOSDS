#ifndef PORT_DESIGN_NAME_ENTRY_H
#define PORT_DESIGN_NAME_ENTRY_H
#include <string.h>
/* From NameEntry_MoveFromKey / NameEntry_MoveFromControlKey, using the
 * US name entry's five rows of fifteen keys and three control buttons. */
enum { PORT_NAME_KEYS=75, PORT_NAME_CANCEL=75, PORT_NAME_OK=76, PORT_NAME_DELETE=77,
       PORT_NAME_COUNT=78, PORT_NAME_CAPACITY=17, PORT_NAME_PIXELS=64 };
static inline char port_design_name_char(unsigned i)
{
 static const char keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ!?,.abcdefghijklmnopqrstuvwxyz:/&-0123456789'    ";
 return i<PORT_NAME_KEYS?keys[i]:0;
}
static inline unsigned port_design_name_move(unsigned cursor,int *last,int dx,int dy)
{
 if(cursor>=PORT_NAME_COUNT)cursor=0;
 if(cursor<PORT_NAME_KEYS){
  int col=cursor%15,row=cursor/15;
  if(dy && (row+dy<0 || row+dy>=5)){*last=col;return PORT_NAME_CANCEL+(unsigned)col/5;}
  if(dy)row+=dy;
  col=(col+dx+15)%15;*last=col;return (unsigned)(row*15+col);
 }
 int control=(int)cursor-PORT_NAME_CANCEL;
 if(dy){int col=*last>=0 && *last<15?*last:control*5;return (unsigned)((dy<0?4:0)*15+col);}
 return PORT_NAME_CANCEL+(unsigned)((control+dx+3)%3);
}
/* Original NameEntry_AddKeyButtons positions, with hit regions kept inside
 * the visible lower-screen keyboard. */
static inline int port_design_name_hit(int x,int y)
{
 if(x>=6 && x<246 && y>=40 && y<120)return (y-40)/16*15+(x-6)/16;
 if(y>=120 && y<144){if(x>=12 && x<76)return PORT_NAME_CANCEL;
  if(x>=92 && x<156)return PORT_NAME_OK;if(x>=180 && x<244)return PORT_NAME_DELETE;}
 return -1;
}
static inline int port_design_name_nonblank(const char *s)
{for(;*s;++s)if(*s!=' ')return 1;return 0;}
/* The 8-tile field uses the original variable-width font, and the record
 * has 16 bytes for the name. The edit buffer has a spare terminator. */
static inline int port_design_name_append(char text[PORT_NAME_CAPACITY],char ch,int (*width)(const void *))
{
 size_t n=strlen(text);if(!ch || n>=PORT_NAME_CAPACITY-1)return 0;
 text[n]=ch;text[n+1]=0;
 if(width(text)>=PORT_NAME_PIXELS){text[n]=0;return 0;}
 return 1;
}
static inline void port_design_name_copy(char out[PORT_NAME_CAPACITY],const char in[16])
{
 unsigned i=0;for(;i<16 && in[i];++i){unsigned c=(unsigned char)in[i];out[i]=(c>=32 && c<127)?(char)c:'?';}
 memset(out+i,0,PORT_NAME_CAPACITY-i);
}
#endif

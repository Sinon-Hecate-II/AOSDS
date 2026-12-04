#ifndef PORT_SCREEN_LAYOUT_H
#define PORT_SCREEN_LAYOUT_H

#include <stdio.h>

enum {
 SCREEN_LAYOUT_WIDTH=768, SCREEN_LAYOUT_HEIGHT=576,
 SCREEN_LAYOUT_MIN_SCALE=16, SCREEN_LAYOUT_TEXT_SIZE=128
};
#define SCREEN_LAYOUT_ENV "AWDS_SCREEN_LAYOUT"

/* Each screen keeps the original 4:3 aspect ratio. */
typedef struct ScreenRect { int x,y,w,h; } ScreenRect;
typedef struct ScreenLayout { ScreenRect top,bottom; } ScreenLayout;

static inline ScreenLayout screen_layout_preset(unsigned preset)
{
 switch(preset){
 case 1: return (ScreenLayout){{112,184,256,192},{400,184,256,192}};
 case 2: return (ScreenLayout){{64,200,128,96},{224,96,480,360}};
 default: return (ScreenLayout){{256,80,256,192},{256,272,256,192}};
 }
}

static inline int screen_layout_valid(ScreenRect rect)
{
 return rect.x>=0 && rect.y>=0 && rect.w>=4*SCREEN_LAYOUT_MIN_SCALE &&
  rect.w<=SCREEN_LAYOUT_WIDTH && rect.w%4==0 && rect.h==rect.w/4*3 &&
  rect.x<=SCREEN_LAYOUT_WIDTH-rect.w && rect.y<=SCREEN_LAYOUT_HEIGHT-rect.h;
}

static inline int screen_layout_parse(const char *text,ScreenLayout *layout)
{
 ScreenLayout value;
 char extra;
 if(!text || sscanf(text,"%4d %4d %4d %4d %4d %4d %4d %4d %c",
    &value.top.x,&value.top.y,&value.top.w,&value.top.h,
    &value.bottom.x,&value.bottom.y,&value.bottom.w,&value.bottom.h,&extra)!=8 ||
    !screen_layout_valid(value.top) || !screen_layout_valid(value.bottom))return 0;
 *layout=value;
 return 1;
}

static inline void screen_layout_format(char *text,ScreenLayout layout)
{
 snprintf(text,SCREEN_LAYOUT_TEXT_SIZE,"%d %d %d %d %d %d %d %d",
  layout.top.x,layout.top.y,layout.top.w,layout.top.h,
  layout.bottom.x,layout.bottom.y,layout.bottom.w,layout.bottom.h);
}

/* Trim the editor's outer margins while preserving distances between screens. */
static inline ScreenRect screen_layout_bounds(ScreenLayout layout)
{
 ScreenRect a=layout.top,b=layout.bottom;
 int x=a.x<b.x?a.x:b.x, y=a.y<b.y?a.y:b.y;
 int right=a.x+a.w>b.x+b.w?a.x+a.w:b.x+b.w;
 int bottom=a.y+a.h>b.y+b.h?a.y+a.h:b.y+b.h;
 return (ScreenRect){x,y,right-x,bottom-y};
}

static inline int screen_layout_contains(ScreenRect rect,int x,int y)
{
 return x>=rect.x && y>=rect.y && x-rect.x<rect.w && y-rect.y<rect.h;
}

static inline int screen_layout_touch(ScreenRect rect,int *x,int *y)
{
 if(!screen_layout_contains(rect,*x,*y))return 0;
 *x=(*x-rect.x)*256/rect.w;
 *y=(*y-rect.y)*192/rect.h;
 return 1;
}
#endif

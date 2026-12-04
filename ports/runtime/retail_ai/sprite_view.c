/* Native 4bpp OBJ billboard transport; camera/GX pixel parity is unverified.
 * Cell timing is owned by the original SpriteAnim interpreter. */
#include "sprite_view.h"
#include "map_view.h"
static unsigned half(const u8 *file,unsigned length,unsigned at){return at+1<length?file[at]|file[at+1]<<8:0;}
/* SpriteCells_Draw3d uses TEXIMAGE_PARAM: each cell is a linear 4bpp
 * texture starting at attr2 tile*32. The matching 2D OBJ file is tiled,
 * but these providers deliberately load the original 3D file. */
int PortRetailAiSprite_TextureIndex(const u8 *texture,unsigned length,unsigned tile,unsigned width,unsigned height,unsigned x,unsigned y){
 unsigned at;
 if(!texture || !width || (width&1) || x>=width || y>=height || tile>1023)return -1;
 at=tile*32+y*(width/2)+x/2;
 if(at>=length)return -1;
 return (texture[at]>>((x&1)*4))&15;
}
int PortRetailAiSprite_Draw(u32 *pixels,const SpriteAnim *sprite,const u8 *file,unsigned file_size,const u8 *tiles,unsigned tiles_size,const u8 *palette,int world_x,int world_y,unsigned scale){
 if(!pixels || !file || !tiles || !palette || !scale)return -1;
 static const unsigned sizes[3][4][2]={{{8,8},{16,16},{32,32},{64,64}},{{16,8},{32,8},{32,16},{64,32}},{{8,16},{8,32},{16,32},{32,64}}};
 unsigned cell,count,i;int anchor_x,anchor_y;
 if(!sprite->data || !sprite->cells || sprite->affine)return -1;
 cell=(unsigned)((const u8*)sprite->cells-file);
 if(cell+2>file_size)return -1;
 count=half(file,file_size,cell);cell+=2;
 port_map_camera_point(world_x,world_y,&anchor_x,&anchor_y);
 for(i=0;i<count;++i,cell+=6){
  unsigned a,b,c,w,h,x,y;if(cell+5>=file_size)return -1;
  a=half(file,file_size,cell);b=half(file,file_size,cell+2);c=half(file,file_size,cell+4);if((a>>14)>=3)return -1;
  w=sizes[a>>14][b>>14][0];h=sizes[a>>14][b>>14][1];
  {int ox=b&511,oy=a&255;if(ox>=256)ox-=512;if(oy>=128)oy-=256;
   for(y=0;y<h*scale/256;++y)for(x=0;x<w*scale/256;++x){
    unsigned sx=x*256/scale,sy=y*256/scale,rgb;int ink;int px,py;
    if(b&0x1000)sx=w-1-sx;
    if(b&0x2000)sy=h-1-sy;
    if(c&0xf000)return -1; /* Loaded resources supply one 16-colour bank. */
    ink=PortRetailAiSprite_TextureIndex(tiles,tiles_size,c&1023,w,h,sx,sy);
    if(ink<0)return -1;
    if(!ink)continue;
    px=anchor_x+ox*(int)scale/256+(int)x;py=anchor_y+oy*(int)scale/256+(int)y;
    if(px<0 || py<0 || px>=256 || py>=192)continue;
    rgb=palette[ink*2]|palette[ink*2+1]<<8;
    pixels[py*256+px]=0xff000000|((rgb&31)*255/31<<16)|((rgb>>5&31)*255/31<<8)|((rgb>>10&31)*255/31);
   }
  }
 }
 return 0;
}

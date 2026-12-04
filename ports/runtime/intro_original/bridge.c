/* Native services for original OV004 callbacks. Keeps original script/task
 * state separate from the live map scheduler and never touches battle GFX. */
#include "bridge.h"
#include "boot_original.h"
#include "boot_assets.h"
#include "video.h"
#include "native_data.h"
#include "intro_data_reader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>
#define NODE_COUNT 160
#define BG_BYTES 0x80000
#define MAP_BYTES 0x3000
#define TEX_BYTES 0x20000
u32 gTaskSystemReady;
Unk_027c0280 *data_027c0280;
Unk_027c0288 data_027c0288;
Unk_02080440 *data_027c027c;
int data_027c0284;
static Unk_ov004_022bf158 state;
Unk_ov004_022bf158 *data_ov004_022bf158=&state;
static u8 bg3_buffer[0x10000],block_buffer[0x4800];
void *data_ov004_022bf150=bg3_buffer,*data_ov004_022bf154=block_buffer;
u16 B_data_02177b08[4096],B_data_02178b08[4096],B_data_02179b08[4096],B_data_0217ab08[4096];
u32 B_REG_DISP3DCNT,B_REG_SWAP_BUFFERS,B_REG_VIEWPORT,B_REG_MTX_STORE;
OamCellList1 B_data_027c0040, B_data_027c0028;
OamCellList4 B_data_027c01c0;
static u16 portrait_cells[38];
static int load_intro_cells(void){
 const PortIntroDataTarget targets[]={
  {0x02151dac, sizeof(portrait_cells), portrait_cells, 0},
  {0x027c0028, sizeof(B_data_027c0028), &B_data_027c0028, 0},
  {0x027c0040, sizeof(B_data_027c0040), &B_data_027c0040, 0},
  {0x027c01c0, sizeof(B_data_027c01c0), &B_data_027c01c0, 0}
 };
 FILE *file=port_native_data_open("intro_data_v2.bin");
 if(!file)return 0;
 int ok=port_intro_data_read(file,targets,sizeof(targets)/sizeof(targets[0]));
 fclose(file);
 return ok && portrait_cells[0]<=12 && B_data_027c0028.count==1 && B_data_027c0040.count==1 && B_data_027c01c0.count==4;
}
unsigned RES_WALL_RACHEL_MAP, RES_WALL_RACHEL_PALETTE;
unsigned RES_WALL_JOHN_MAP, RES_WALL_JOHN_PALETTE;
unsigned RES_WALL_SASHA_MAP, RES_WALL_SASHA_PALETTE;
unsigned RES_WALL_BITTMANN_MAP, RES_WALL_BITTMANN_PALETTE;
unsigned RES_WALL_KOUZOU_MAP, RES_WALL_KOUZOU_PALETTE;
unsigned RES_WALL_ZIPO_MAP, RES_WALL_ZIPO_PALETTE;
unsigned RES_WALL_CHAKKA_MAP, RES_WALL_CHAKKA_PALETTE;
unsigned RES_WALL_CANDLE_MAP, RES_WALL_CANDLE_PALETTE;
static Unk_027c0280 gfx[2];
static u8 bg[2][BG_BYTES],obj[2][0x20000],pal[2][0x400],extpal[4096];
static u16 maps[2][4][MAP_BYTES/2];
static u8 tex[TEX_BYTES],texpal[0x100];
static uint32_t canvas[256*192],cached[256*192];
static double depth[256*192];
static unsigned ticks,clock_start,scene_number,ready,main_done;
static char error_text[192];
static Ov004Task main_task;
typedef void (*Callback)(Ov004Task *);
typedef struct Node {Ov004Task task;const TaskScriptCmd *pc;Callback update,destroy;unsigned active,born,wait,list,serial;int fade,screen,from,to,frame,frames,first,count;u16 colors[512];} Node;
static Node nodes[NODE_COUNT];static unsigned node_serial;
typedef struct Resource {char name[80];u8 *bytes;size_t size;} Resource;
static Resource resources[128];static unsigned resource_count;
static void fail(const char *message){if(!*error_text)snprintf(error_text,sizeof(error_text),"%s",message);}
const char *port_boot_original_error(void){return error_text;}
static Node *node_for(void *p){unsigned i;for(i=0;i<NODE_COUNT;++i)if(p==&nodes[i].task)return &nodes[i];return NULL;}
static void run_script(Node *n);
static void co_copy(uintptr_t,void *);
void Task_ResumeScript(void *p){Node *n;if(p==&main_task){main_done=1;return;}n=node_for(p);if(n)n->update=NULL;else fail("Unknown intro task resume");}
void Task_Destroy(void *p){Node *n=node_for(p);if(!p)return;if(!n){fail("Unknown intro task destroy");return;}if(!n->active)return;n->active=0;if(n->destroy)n->destroy(&n->task);}
Task *Task_Create(const TaskScriptCmd *script,void *parent){unsigned i;(void)parent;for(i=0;i<NODE_COUNT;++i)if(!nodes[i].active){Node *n=&nodes[i];memset(n,0,sizeof(*n));n->active=1;n->born=ticks;n->list=(unsigned)(uintptr_t)parent;n->serial=++node_serial;n->pc=script;n->task.state=&state;if(script)run_script(n);return &n->task;}fail("Intro task pool exhausted");return &nodes[NODE_COUNT-1].task;}
static void run_script(Node *n){unsigned budget=64;while(n->active && !n->update && !n->wait && budget){--budget;const TaskScriptCmd *c=n->pc++;switch(c->type){case 0:Task_Destroy(&n->task);break;case 1:break;case 2:((Callback)c->value)(&n->task);break;case 3:n->update=(Callback)c->value;break;case 4:n->destroy=(Callback)c->value;break;case 14:n->wait=(unsigned)c->arg;break;case 16:n->wait=UINT32_MAX;break;default:fail("Unsupported original intro opcode");return;}}if(!budget && n->active && !n->update && !n->wait)fail("Intro script command budget exhausted");}
void Screen_SetCurrentGfx(void *p){data_027c0280=p;}
void Screen_SetCurrent(void *p){data_027c027c=p;data_027c0284=p==&gfx[1];}
void Screen_SetBgMode(int mode){GFX_BG_MODE(data_027c0280)=(unsigned)mode;}
BOOL Screen_IsTextBg(int layer){int mode=GFX_BG_MODE(data_027c0280);return !(mode==1 && layer==3) && !(mode==2 && layer>=2) && !(mode==4 && layer==2);}
BOOL Screen_IsAffineBg(int layer){return !Screen_IsTextBg(layer);}
void Screen_InitLayers(const GfxLayer *config){unsigned i;int screen=data_027c0280==&gfx[1];for(i=0;i<4;++i){GfxLayer *l=GFX_LAYER(data_027c0280,i);*l=config[i];l->map=maps[screen][i];data_027c0280->bgCnt[l->bg].charBase=(config[i].charBase&0x1ffff)>>14;data_027c0280->bgCnt[l->bg].screenSize=config[i].screenSize;data_027c0280->bgCnt[l->bg].priority=i;data_027c0280->bgCnt[l->bg].colorMode=l->mode==1 || Screen_IsAffineBg((int)i);memset(l->map,0,MAP_BYTES);}data_027c0280->dispCnt|=0x1f00;}
void Gfx_ClearLayerMap(int layer){memset(GFX_LAYER(data_027c0280,layer)->map,0,MAP_BYTES);}
void Gfx_RequestLayerCopy(int layer){(void)layer;}
void Palette_Flush(void){}
static size_t capacity(void *p){uintptr_t v=(uintptr_t)p;unsigned i,j;
#define REGION(base,size) if(v>=(uintptr_t)(base) && v<(uintptr_t)(base)+(size))return (uintptr_t)(base)+(size)-v
 REGION(&state,sizeof(state));REGION(bg3_buffer,sizeof(bg3_buffer));REGION(block_buffer,sizeof(block_buffer));
 for(i=0;i<2;++i){REGION(bg[i],BG_BYTES);REGION(obj[i],sizeof(obj[i]));REGION(pal[i],sizeof(pal[i]));for(j=0;j<4;++j){REGION(maps[i][j],MAP_BYTES);}}
 REGION(B_data_02177b08,sizeof(B_data_02177b08));REGION(B_data_02178b08,sizeof(B_data_02178b08));REGION(B_data_02179b08,sizeof(B_data_02179b08));REGION(B_data_0217ab08,sizeof(B_data_0217ab08));
#undef REGION
 return 0;}
void Mem_Copy32(const void *src,void *dst,u32 size){if(capacity(dst)<size){fail("Intro copy outside native buffer");return;}memmove(dst,src,size);}
void Mem_Zero32(u32 value,void *dst,u32 size){u32 *p=dst;unsigned i;if(capacity(dst)<size){fail("Intro clear outside native buffer");return;}for(i=0;i<size/4;++i)p[i]=value;}
void TileMap_AddToEntries(u16 *p,u16 size,int add){unsigned i;if(capacity(p)<size){fail("Intro map range");return;}for(i=0;i<size/2;++i)p[i]=(u16)(p[i]+add);}
void Bg_FillRect(u16 *p,int x,int y,int w,int h,int value){int a,b;for(b=0;b<h;++b)for(a=0;a<w;++a){u16 *v=p+(y+b)*32+x+a;if(capacity(v)<2){fail("Intro map rectangle range");return;}*v=(u16)value;}}
void *Ov004_GetResourceData(const char *name){unsigned i;char path[1024];const char *root=getenv("AWDS_FILES");FILE *f;long n;if((uintptr_t)name<4096){fail("Invalid intro resource key");return NULL;}for(i=0;i<resource_count;++i)if(!strcmp(resources[i].name,name))return resources[i].bytes;if(resource_count==128 || strlen(name)>=80){fail("Intro resource table capacity");return NULL;}if(!root)root="extract/files";if(snprintf(path,sizeof(path),"%s/%s/%s",root,!strncmp(name,"res_wall_",9)?"ohashi":"rikiishi",name)>=(int)sizeof(path)){fail("Intro resource path too long");return NULL;}f=fopen(path,"rb");if(!f){snprintf(error_text,sizeof(error_text),"Missing intro resource %.80s",name);return NULL;}if(fseek(f,0,SEEK_END) || (n=ftell(f))<=0 || n>2097152 || fseek(f,0,SEEK_SET)){fclose(f);fail("Invalid intro resource length");return NULL;}resources[resource_count].bytes=malloc((size_t)n);if(!resources[resource_count].bytes){fclose(f);fail("Intro resource allocation");return NULL;}if(fread(resources[resource_count].bytes,1,(size_t)n,f)!=(size_t)n){fclose(f);free(resources[resource_count].bytes);fail("Intro resource short read");return NULL;}fclose(f);strcpy(resources[resource_count].name,name);resources[resource_count].size=(size_t)n;return resources[resource_count++].bytes;}
void Ov004_CopyResource(const char *name,void *out){void *p;unsigned i;if((uintptr_t)name<0x10000){co_copy((uintptr_t)name,out);return;}p=Ov004_GetResourceData(name);if(!p)return;for(i=0;i<resource_count;++i)if(resources[i].bytes==p){Mem_Copy32(p,out,(u32)resources[i].size);return;}}
void Data_Unpack(const void *src,void *dst){unsigned i;size_t n=0,written,used,cap=capacity(dst);for(i=0;i<resource_count;++i)if((uintptr_t)src>=(uintptr_t)resources[i].bytes && (uintptr_t)src<(uintptr_t)resources[i].bytes+resources[i].size){n=resources[i].size-((uintptr_t)src-(uintptr_t)resources[i].bytes);break;}if(!n || !cap || port_lz77(src,n,dst,cap,&written,&used))fail("Invalid intro compressed resource or destination");}
void Ov004_UnpackResource(const char *name,void *out){void *p=Ov004_GetResourceData(name);if(p)Data_Unpack(p,out);}
void Ov004_StartClock(Unk_ov004_022bf158 *s){clock_start=ticks;s->elapsedFrames=0;}
void Ov004_ResetClock(Unk_ov004_022bf158 *s){unsigned i;Ov004_StartClock(s);for(i=0;i<OV004_TIMED_EVENT_COUNT;++i)s->timedEventFired[i]=0;}
void Ov004_UpdateElapsedFrames(Unk_ov004_022bf158 *s){s->elapsedFrames=(int)(ticks-clock_start);}
u64 OS_GetTick(void){return (u64)ticks*33513982/(64*60);}
void Ov004_ApplyBgCharBase(void){}
/* Fades are native task services. Original palette snapshots and RGB555
 * darkening are preserved; values are not compounded per render read. */
void Palette_Darken(u16 *,int,int,int);
static Task *fade_start(int kind,int screen,int frames,int from,int to,const void *colors,int first,int count){Task *t=Task_Create(NULL,TASK_LIST(5));Node *n=node_for(t);if(!n)return t;n->fade=kind;n->screen=screen;n->from=from;n->to=to;n->frames=frames;n->first=first;n->count=count;if(kind==2){if(first<0 || count<0 || first+count>32){fail("Intro palette fade range");return t;}memcpy(n->colors,colors,(size_t)count*32);}return t;}
Task *func_020fccd8(void *parent,int frames){(void)parent;return fade_start(1,0,frames,0,16,NULL,0,0);}
Task *BrightnessFade_StartOutBlackScreen0(void *parent,int frames){(void)parent;return fade_start(1,0,frames,0,-16,NULL,0,0);}
Task *PaletteFade_StartFromBlack(int parent,void *colors,int frames,int first,int count){(void)parent;return fade_start(2,0,frames,16,0,colors,first,count);}
typedef struct Vertex {double x,y,z,u,v;} Vertex;
static double model[4][4],matrix_stack[32][4][4];static unsigned stack_count,matrix_mode,stream_count,vertex_half,vertex_count;
static int32_t streamed[3];static u32 tex_param,pal_base,poly_attr,color;
static Vertex vertices[4];static double tex_u,tex_v;static s16 vertex_x,vertex_y;static int perspective=1;
static void identity(double m[4][4]){unsigned i;memset(m,0,16*sizeof(double));for(i=0;i<4;++i)m[i][i]=1;}
/* DS row-vector FIFO commands pre-multiply: current = command * current.
 * Coefficient rows are 20.12; translations/vertex coordinates are raw units. */
static void multiply(double m[4][4],double n[4][4]){double v[4][4]={0};unsigned i,j,k;for(i=0;i<4;++i)for(j=0;j<4;++j){for(k=0;k<4;++k)v[i][j]+=n[i][k]*m[k][j];v[i][j]=floor(v[i][j]*(i==3 && j<3?1:4096))/(i==3 && j<3?1:4096);}memcpy(m,v,sizeof(v));}
void G3X_Reset(void){identity(model);stack_count=stream_count=vertex_half=vertex_count=0;matrix_mode=2;}
void G3X_SetClearColor(int c,int a,int d,int p,BOOL f){(void)c;(void)a;(void)d;(void)p;(void)f;}
void G3i_LookAt_(const void *a,const void *b,void *c,int d,int e){(void)a;(void)b;(void)c;(void)d;(void)e;}
void G3i_PerspectiveW_(int a,int b,int c,int d,int e,int f,BOOL g,void *h){(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;perspective=1;}
void G3i_OrthoW_(int a,int b,int c,int d,int e,int f,int g,int h,int i){(void)a;(void)b;(void)c;(void)d;(void)e;(void)f;(void)g;(void)h;(void)i;perspective=0;}
void G3_RotY(int sine,int cosine){double m[4][4];identity(m);m[0][0]=m[2][2]=cosine/4096.0;m[0][2]=-sine/4096.0;m[2][0]=sine/4096.0;multiply(model,m);}
static uint32_t rgb5(unsigned c){unsigned r=c&31,g=c>>5&31,b=c>>10&31;return 0xff000000|((r<<3|r>>2)<<16)|((g<<3|g>>2)<<8)|(b<<3|b>>2);}
static double edge(double ax,double ay,double bx,double by,double x,double y){return (x-ax)*(by-ay)-(y-ay)*(bx-ax);}
static void triangle(Vertex a,Vertex b,Vertex c){
 double ax,ay,bx,by,cx,cy,az=a.z+166,bz=b.z+166,cz=c.z+166,f=96.0*0xddb/0x800,area;int x,y,x0,y0,x1,y1;unsigned width=8u<<((tex_param>>20)&7),height=8u<<((tex_param>>23)&7),base=(tex_param&0xffff)*8,pa=pal_base*16;
 if(perspective){if(az<1 || bz<1 || cz<1)return;ax=128+a.x*f/az;ay=96+a.y*f/az;bx=128+b.x*f/bz;by=96+b.y*f/bz;cx=128+c.x*f/cz;cy=96+c.y*f/cz;}
 else {ax=a.x;ay=a.y;bx=b.x;by=b.y;cx=c.x;cy=c.y;az=bz=cz=1;}
 area=edge(ax,ay,bx,by,cx,cy);if(fabs(area)<0.00001)return;
 if((poly_attr&0xc0)==0x80 && area<0)return;
 x0=(int)floor(fmin(ax,fmin(bx,cx)));x1=(int)ceil(fmax(ax,fmax(bx,cx)));y0=(int)floor(fmin(ay,fmin(by,cy)));y1=(int)ceil(fmax(ay,fmax(by,cy)));
 if(x0<0)x0=0;
 if(y0<0)y0=0;
 if(x1>255)x1=255;
 if(y1>191)y1=191;
 for(y=y0;y<=y1;++y)for(x=x0;x<=x1;++x){double w0=edge(bx,by,cx,cy,x+0.5,y+0.5)/area,w1=edge(cx,cy,ax,ay,x+0.5,y+0.5)/area,w2=1-w0-w1,z,den;int u,v;unsigned at,index,co,r,g,bv;
  if(w0<0 || w1<0 || w2<0)continue;
  den=w0/az+w1/bz+w2/cz;if(den<=0)continue;z=1/den;if(z>=depth[y*256+x])continue;
  u=(int)floor((w0*a.u/az+w1*b.u/bz+w2*c.u/cz)/den);v=(int)floor((w0*a.v/az+w1*b.v/bz+w2*c.v/cz)/den);
  if(u<0)u=0;
  if(v<0)v=0;
  if((unsigned)u>=width)u=(int)width-1;
  if((unsigned)v>=height)v=(int)height-1;
  at=base+(unsigned)v*(width/2)+(unsigned)u/2;if(at>=TEX_BYTES || pa+32>sizeof(texpal)){fail("Intro texture address range");return;}
  index=tex[at]>>((u&1)*4)&15;if(!index && (tex_param&0x20000000))continue;
  co=texpal[pa+index*2]|texpal[pa+index*2+1]<<8;r=(co&31)*(color&31)/31;g=(co>>5&31)*(color>>5&31)/31;bv=(co>>10&31)*(color>>10&31)/31;
  canvas[y*256+x]=rgb5(r|g<<5|bv<<10);depth[y*256+x]=z;
 }
}
static void emit_polygon(void){Vertex input[8],out[8];unsigned i,n=vertex_count,m=0;memcpy(input,vertices,n*sizeof(Vertex));if(perspective){Vertex prev=input[n-1];int pin=prev.z+166>=1;for(i=0;i<n;++i){Vertex cur=input[i];int cin=cur.z+166>=1;if(pin!=cin){double t=(-165-prev.z)/(cur.z-prev.z);Vertex v={prev.x+(cur.x-prev.x)*t,prev.y+(cur.y-prev.y)*t,-165,prev.u+(cur.u-prev.u)*t,prev.v+(cur.v-prev.v)*t};out[m++]=v;}if(cin)out[m++]=cur;prev=cur;pin=cin;}memcpy(input,out,m*sizeof(Vertex));n=m;}for(i=1;i+1<n;++i)triangle(input[0],input[i],input[i+1]);}
void B_GxWrite(int reg,u32 value){unsigned i;switch(reg){
 case B_GXFIFO_MTX_MODE:matrix_mode=value;break;
 case B_GXFIFO_MTX_PUSH:if(stack_count<32)memcpy(matrix_stack[stack_count++],model,sizeof(model));else fail("Intro matrix stack overflow");break;
 case B_GXFIFO_MTX_POP:if(value>stack_count){fail("Intro matrix stack underflow");break;}stack_count-=value;memcpy(model,matrix_stack[stack_count],sizeof(model));break;
 case B_GXFIFO_MTX_IDENTITY:if(matrix_mode!=3)identity(model);break;
 case B_GXFIFO_MTX_TRANS:case B_REG_MTX_SCALE:
  streamed[stream_count++]=(s32)value;if(stream_count==3){double m[4][4];identity(m);for(i=0;i<3;++i)if(reg==B_GXFIFO_MTX_TRANS)m[3][i]=streamed[i];else m[i][i]=streamed[i]/4096.0;multiply(model,m);stream_count=0;}break;
 case B_GXFIFO_TEXIMAGE_PARAM:tex_param=value;break;
 case B_GXFIFO_PLTT_BASE:pal_base=value;break;
 case B_GXFIFO_COLOR:color=value;break;
 case B_GXFIFO_POLYGON_ATTR:poly_attr=value;break;
 case B_GXFIFO_TEXCOORD:tex_u=(s16)value/16.0;tex_v=(s16)(value>>16)/16.0;break;
 case B_GXFIFO_BEGIN_VTXS:vertex_count=vertex_half=0;break;
 case B_GXFIFO_VTX_16:
  if(!vertex_half){vertex_x=(s16)value;vertex_y=(s16)(value>>16);vertex_half=1;}
  else {double p[4]={vertex_x,vertex_y,(s16)value,1};Vertex *v;if(vertex_count==4){fail("Intro quad vertex overflow");break;}v=&vertices[vertex_count++];v->x=v->y=v->z=0;for(i=0;i<4;++i){v->x+=p[i]*model[i][0];v->y+=p[i]*model[i][1];v->z+=p[i]*model[i][2];}v->x=floor(v->x);v->y=floor(v->y);v->z=floor(v->z);v->u=tex_u;v->v=tex_v;vertex_half=0;}break;
 case B_GXFIFO_END_VTXS:if(vertex_count==4)emit_polygon();vertex_count=0;break;
 default:break;
 }}
int func_ov004_022ada10(void){B_GxWrite(B_GXFIFO_MTX_POP,1);return 0x4000540;}
typedef struct QueuedSprite {int x,y,attr,tile,screen;const u16 *cells;} QueuedSprite;
static QueuedSprite sprites[256];static unsigned sprite_count;
void Sprite_Queue(int list,int x,int y,void *cells,int attr,int tile){(void)list;if(sprite_count==256){fail("Intro sprite queue overflow");return;}sprites[sprite_count++]=(QueuedSprite){x,y,attr,tile,data_027c0280==&gfx[1],cells};}
void func_0200270c(int x,int y,int attr,int list,int mirror){int xx=x&0xfe00,yy=y&0xff00;x&=0x1ff;y=(y-32)&255;if(mirror)x|=0x1000;Sprite_Queue(list,x|xx,y|yy,portrait_cells,attr,0);}
static uint32_t bg_layers[4][256*192];
static int render_bg(int layer,uint32_t *out){Unk_027c0280 *g=&gfx[0];GfxLayer *l=GFX_LAYER(g,layer);BgControl *c=&g->bgCnt[l->bg];size_t offset=(size_t)c->charBase*0x4000+(size_t)state.bgCharBase*0x10000;unsigned x,y,w,h;u8 *tiles;
 memset(out,0,256*192*sizeof(*out));if(!(g->dispCnt&(0x100u<<l->bg)))return 0;if(layer==0 && l->mode==2){memcpy(out,canvas,sizeof(canvas));return 0;}if(offset>=BG_BYTES){fail("Intro BG character base range");return -1;}tiles=g->bgVram+offset;
 if(Screen_IsAffineBg((int)l->bg)){
  BgAffine *a=&g->bg3Affine;w=128u<<c->screenSize;
  for(y=0;y<192;++y)for(x=0;x<256;++x){int sx=(a->x+a->pa*(int)x+a->pb*(int)y)>>8,sy=(a->y+a->pc*(int)x+a->pd*(int)y)>>8;unsigned tile,index,at;if(sx<0 || sy<0 || (unsigned)sx>=w || (unsigned)sy>=w)continue;at=(unsigned)sy/8*(w/8)+(unsigned)sx/8;if(at>=MAP_BYTES){fail("Intro affine map bounds");return -1;}tile=((u8 *)l->map)[at];at=tile*64+(sy&7)*8+(sx&7);if(offset+at>=BG_BYTES){fail("Intro affine tile bounds");return -1;}index=tiles[at];if(index)out[y*256+x]=rgb5(pal[0][index*2]|pal[0][index*2+1]<<8);}
 }else{
  w=(c->screenSize&1)?64:32;h=(c->screenSize&2)?64:32;
  /* Text BG3 can use extended palette banks for the CO wallpapers. */
  if(c->colorMode && layer==3){
   for(y=0;y<192;++y)for(x=0;x<256;++x){unsigned sx=(x+g->bgScrollX[l->bg])%(w*8),sy=(y+g->bgScrollY[l->bg])%(h*8),tx=sx/8,ty=sy/8,entry=l->map[(ty/32*(w/32)+tx/32)*1024+(ty%32)*32+tx%32],px=sx&7,py=sy&7,index,at;if(entry&0x400)px=7-px;if(entry&0x800)py=7-py;at=(entry&1023)*64+py*8+px;if(offset+at>=BG_BYTES){fail("Intro wallpaper tile range");return -1;}index=tiles[at];if(index){unsigned po=(entry>>12)*512+index*2;if(po+1>=sizeof(extpal)){fail("Intro wallpaper palette range");return -1;}out[y*256+x]=rgb5(extpal[po]|extpal[po+1]<<8);}}
  }else if(port_text_bg(tiles,BG_BYTES-offset,(u8 *)l->map,MAP_BYTES,pal[0],512,c->colorMode?8:4,(int)w,(int)h,g->bgScrollX[l->bg],g->bgScrollY[l->bg],out)){fail("Invalid intro text background");return -1;}
 }
 return 0;
}
static unsigned to555(uint32_t v){return (v>>19&31)|(v>>11&31)<<5|(v>>3&31)<<10;}
static uint32_t blend(uint32_t top,uint32_t bottom,unsigned eva,unsigned evb){unsigned a=to555(top),b=to555(bottom),out=0,s;for(s=0;s<15;s+=5){unsigned v=((a>>s&31)*eva+(b>>s&31)*evb)/16;if(v>31)v=31;out|=v<<s;}return rgb5(out);}
static void render_objects(uint32_t *out,int priority){static const u8 widths[3][4]={{8,16,32,64},{16,32,32,64},{8,8,16,32}},heights[3][4]={{8,16,32,64},{8,8,16,32},{16,32,32,64}};unsigned n;
 for(n=sprite_count;n>0;--n){QueuedSprite *q=&sprites[n-1];int k,count=(s16)q->cells[0];if(q->screen || count<0 || count>64)continue;for(k=0;k<count;++k){const u16 *c=q->cells+1+k*3;unsigned a0=c[0],a1=c[1],a2=(unsigned)(c[2]+q->attr+q->tile),shape=a0>>14,size=a1>>14,w,h,x,y;int cx,cy,base_x=q->x&511,base_y=q->y&255,hflip=(q->x&0x1000)!=0,vflip=(q->x&0x2000)!=0;if(shape==3 || (int)(a2>>10&3)!=priority)continue;w=widths[shape][size];h=heights[shape][size];cx=(int)(a1&511);if(cx>=256)cx-=512;cy=(int)(a0&255);if(cy>=128)cy-=256;if(base_x>=256)base_x-=512;if(base_y>=192)base_y-=256;if(hflip)cx=-cx-(int)w;if(vflip)cy=-cy-(int)h;hflip^=(a1&0x1000)!=0;vflip^=(a1&0x2000)!=0;
  for(y=0;y<h;++y)for(x=0;x<w;++x){int dx=base_x+cx+(int)x,dy=base_y+cy+(int)y;unsigned sx=hflip?w-1-x:x,sy=vflip?h-1-y:y,at=((a2&1023)+(sy/8)*(w/8)+sx/8)*32+(sy&7)*4+(sx&7)/2,index,po;if(dx<0 || dy<0 || dx>=256 || dy>=192 || at>=sizeof(obj[0]))continue;index=obj[0][at]>>((sx&1)*4)&15;if(!index)continue;po=512+(a2>>12&15)*32+index*2;out[dy*256+dx]=rgb5(pal[0][po]|pal[0][po+1]<<8);}
 }}
}
static void compose(void){Unk_027c0280 *g=&gfx[0];unsigned i;int priority,layer;u8 plane[256*192];uint32_t backdrop=rgb5(pal[0][0]|pal[0][1]<<8);for(i=0;i<256*192;++i){cached[i]=backdrop;plane[i]=4;}for(layer=0;layer<4;++layer)if(render_bg(layer,bg_layers[layer]))return;
 for(priority=3;priority>=0;--priority){for(layer=3;layer>=0;--layer)if(g->bgCnt[GFX_LAYER(g,layer)->bg].priority==priority){unsigned bgid=GFX_LAYER(g,layer)->bg;for(i=0;i<256*192;++i)if(bg_layers[layer][i]){uint32_t c=bg_layers[layer][i];if(g->blendMode==BLEND_MODE_ALPHA && g->blendTopBg[bgid] && (plane[i]<4?g->blendBottomBg[plane[i]]:g->blendBottomBackdrop))c=blend(c,cached[i],g->blendEva,g->blendEvb);cached[i]=c;plane[i]=(u8)bgid;}}if(g->dispCnt&0x1000)render_objects(cached,priority);}
 for(i=0;i<256*192;++i){unsigned c=to555(cached[i]),r=c&31,gg=c>>5&31,b=c>>10&31;int v=g->masterBrightness;if(v<0){r-=r*(unsigned)-v/16;gg-=gg*(unsigned)-v/16;b-=b*(unsigned)-v/16;}else if(v>0){r+=(31-r)*(unsigned)v/16;gg+=(31-gg)*(unsigned)v/16;b+=(31-b)*(unsigned)v/16;}cached[i]=rgb5(r|gg<<5|b<<10);}
}
extern char co_info_body_files[28][2][48];
int port_native_presentation_load(void);
extern u8 port_co_mood_palettes[28][8][32];
static void co_copy(uintptr_t id,void *out){unsigned co=id&0xfff;char path[1024];const char *root=getenv("AWDS_FILES");FILE *f;long n;u8 *bytes;size_t written,used;if(co>=28){fail("Intro CO resource id");return;}if((id&0xf000)==0x2000){Mem_Copy32(port_co_mood_palettes[co][0],out,32);return;}if((id&0xf000)!=0x1000 || !*co_info_body_files[co][0]){fail("Intro CO picture kind");return;}if(!root)root="extract/files";if(snprintf(path,sizeof(path),"%s/syogun/%s",root,co_info_body_files[co][0])>=(int)sizeof(path)){fail("Intro CO path");return;}f=fopen(path,"rb");if(!f){fail("Missing intro CO picture");return;}if(fseek(f,0,SEEK_END) || (n=ftell(f))<=0 || n>65536 || fseek(f,0,SEEK_SET)){fclose(f);fail("Intro CO picture size");return;}bytes=malloc((size_t)n);if(!bytes){fclose(f);fail("Intro CO allocation");return;}if(fread(bytes,1,(size_t)n,f)!=(size_t)n || capacity(out)<16384 || port_lz77(bytes,(size_t)n,out,16384,&written,&used)){fclose(f);free(bytes);fail("Intro CO compressed picture");return;}fclose(f);free(bytes);if(written<16384)memset((u8 *)out+written,0,16384-written);}
#define DECLARE_SCENE(init,update) void init(Ov004Task *);void update(Ov004Task *)
DECLARE_SCENE(Ov004Task_InitSpriteScene,Ov004Task_PlayTwoTurningQuadsScene);
DECLARE_SCENE(Ov004Task_InitPictureScene,Ov004Task_RunBannerTimeline);
DECLARE_SCENE(Ov004Task_SetupLayer3SceneWithLayers1And2,Ov004Task_PlayTurningQuadScene2);
DECLARE_SCENE(Ov004Task_SetupLayer2Scene,Ov004Task_RunSlidingQuadsTimeline);
DECLARE_SCENE(Ov004Task_SetupLayer3Scene,Ov004Task_PlayTurningQuadScene);
DECLARE_SCENE(Ov004Task_SetupEntryScene,Ov004Task_RunSceneTimeline);
static Callback init_callbacks[]={Ov004Task_InitSpriteScene,Ov004Task_InitPictureScene,Ov004Task_SetupLayer3SceneWithLayers1And2,Ov004Task_SetupLayer2Scene,Ov004Task_SetupLayer3Scene,Ov004Task_SetupEntryScene};
static Callback update_callbacks[]={Ov004Task_PlayTwoTurningQuadsScene,Ov004Task_RunBannerTimeline,Ov004Task_PlayTurningQuadScene2,Ov004Task_RunSlidingQuadsTimeline,Ov004Task_PlayTurningQuadScene,Ov004Task_RunSceneTimeline};
void port_boot_original_close(void){unsigned i;for(i=0;i<resource_count;++i)free(resources[i].bytes);memset(resources,0,sizeof(resources));resource_count=0;ready=scene_number=main_done=0;memset(nodes,0,sizeof(nodes));}
static void start_scene(unsigned number){unsigned i;for(i=0;i<32;++i){Task_Destroy(state.slotTasks[i]);state.slotTasks[i]=NULL;state.unk_998[i]=0;}memset(&main_task,0,sizeof(main_task));main_task.state=&state;state.unk_8f8=state.unk_8fc=state.unk_900=state.unk_904=state.unk_908=state.unk_90c=0;memset(state.pad_910,0,sizeof(state.pad_910));scene_number=number;main_done=0;data_027c0280=&gfx[0];data_027c027c=(void *)&gfx[0];data_027c0284=0;Ov004_ResetClock(&state);Ov004_StartClock(&state);init_callbacks[number-5](&main_task);}
int B_LoadIntroData(void);
int port_boot_original_begin(void){unsigned i;static const char *const names[]={"res_wall_rachel","res_wall_john","res_wall_sasha","res_wall_bittmann","res_wall_kouzou","res_wall_zipo","res_wall_chakka","res_wall_candle"};static unsigned *const map_offsets[]={&RES_WALL_RACHEL_MAP,&RES_WALL_JOHN_MAP,&RES_WALL_SASHA_MAP,&RES_WALL_BITTMANN_MAP,&RES_WALL_KOUZOU_MAP,&RES_WALL_ZIPO_MAP,&RES_WALL_CHAKKA_MAP,&RES_WALL_CANDLE_MAP};static unsigned *const palette_offsets[]={&RES_WALL_RACHEL_PALETTE,&RES_WALL_JOHN_PALETTE,&RES_WALL_SASHA_PALETTE,&RES_WALL_BITTMANN_PALETTE,&RES_WALL_KOUZOU_PALETTE,&RES_WALL_ZIPO_PALETTE,&RES_WALL_CHAKKA_PALETTE,&RES_WALL_CANDLE_PALETTE};
 *error_text=0;
 if(!B_LoadIntroData() || !load_intro_cells()){fail("Missing or invalid local intro overlay data");return -1;}
 if(!port_native_presentation_load()){fail("Missing local intro presentation data");return -1;}
 port_boot_original_close();memset(&state,0,sizeof(state));memset(gfx,0,sizeof(gfx));memset(bg,0,sizeof(bg));memset(obj,0,sizeof(obj));memset(pal,0,sizeof(pal));memset(maps,0,sizeof(maps));*error_text=0;ticks=clock_start=0;
 for(i=0;i<2;++i){gfx[i].bgVram=bg[i];gfx[i].objVram=obj[i];gfx[i].paletteBuffer=pal[i];}data_027c0288.unk_00=&gfx[0];data_027c0288.unk_04=&gfx[1];data_027c0280=&gfx[0];GFX_BG_MODE(&gfx[0])=1;
 if(port_boot_read_resource("0a4",tex,32768,1) || port_boot_read_resource("0a6",tex+0x8000,16384,1) || port_boot_read_resource("0a7",tex+0xc000,16384,1) || port_boot_read_resource("0a5",texpal,160,0) || port_boot_read_resource("0a8",texpal+160,32,0) || port_boot_read_resource("0b1",texpal+192,32,0)){fail("Missing original intro textures");return -1;}
 for(i=0;i<7;++i){char name[8];snprintf(name,sizeof(name),"%03x",0xaa+i);if(port_boot_read_resource(name,tex+0x10000+i*4096,4096,1)){fail("Missing intro entry texture");return -1;}}
 for(i=0;i<8;++i){u8 *p=Ov004_GetResourceData(names[i]);size_t map_offset,palette_offset;if(!p)return -1;if(port_wallpaper_offsets(p,resources[resource_count-1].size,bg3_buffer,sizeof(bg3_buffer),&map_offset,&palette_offset)){fail("Invalid intro wallpaper streams");return -1;}*map_offsets[i]=(unsigned)map_offset;*palette_offsets[i]=(unsigned)palette_offset;memcpy(extpal+i*512,p+palette_offset,512);}
 start_scene(5);if(*error_text)return -1;ready=1;return 0;
}
unsigned port_boot_original_scene(void){return scene_number;}
unsigned port_boot_original_frame(void){return (unsigned)state.elapsedFrames;}
static void run_nodes(unsigned list){
 Node *ordered[NODE_COUNT];unsigned serials[NODE_COUNT],count=0,i,j;
 /* Task_RunTree visits oldest tasks first. Snapshot a list when its phase
  * starts: list 5 sees tasks created by control list 4 in this same frame. */
 for(i=0;i<NODE_COUNT;++i)if(nodes[i].active && nodes[i].list==list){Node *n=&nodes[i];j=count;while(j && ordered[j-1]->serial>n->serial){ordered[j]=ordered[j-1];--j;}ordered[j]=n;++count;}
 for(i=0;i<count;++i)serials[i]=ordered[i]->serial;
 for(i=0;i<count;++i){Node *n=ordered[i];if(!n->active || n->serial!=serials[i])continue;if(n->fade){int level=Math_Ease(0,n->from,n->to,n->frame,n->frames);if(n->fade==1)gfx[n->screen].masterBrightness=(s8)level;else {memcpy(pal[n->screen]+n->first*32,n->colors,(size_t)n->count*32);Palette_Darken((u16 *)(pal[n->screen]+n->first*32),0,n->count,level);}if(n->frame<n->frames)++n->frame;else Task_Destroy(&n->task);continue;}if(n->wait){if(n->wait!=UINT32_MAX)--n->wait;continue;}if(!n->update)run_script(n);if(n->active && n->update)n->update(&n->task);}
}
int port_boot_original_tick(void){unsigned i;if(!ready || *error_text)return -1;if(main_done){if(scene_number==10)return 1;start_scene(scene_number+1);}memset(canvas,0,sizeof(canvas));sprite_count=0;for(i=0;i<256*192;++i)depth[i]=DBL_MAX;G3X_Reset();data_027c0280=&gfx[0];data_027c027c=(void *)&gfx[0];data_027c0284=0;
 run_nodes(0);
 update_callbacks[scene_number-5](&main_task);run_nodes(5);

 data_027c0280=&gfx[0];data_027c027c=(void *)&gfx[0];data_027c0284=0;BgAffine_FromParams(&state.bg3Params,&gfx[0].bg3Affine);compose();++ticks;if(*error_text)return -1;return 0;
}
int port_boot_original_draw(uint32_t *top){if(!ready || !top || *error_text)return -1;memcpy(top,cached,sizeof(cached));return 0;}

int port_boot_original_matrix_checks(void){
 G3X_Reset();G3_RotY(4096,0);B_GxWrite(B_GXFIFO_MTX_TRANS,10);B_GxWrite(B_GXFIFO_MTX_TRANS,0);B_GxWrite(B_GXFIFO_MTX_TRANS,0);
 if(model[3][0]!=0 || model[3][2]!=-10)return -1;
 G3X_Reset();G3_RotY(2896,2896);B_GxWrite(B_GXFIFO_MTX_TRANS,(u32)-120);B_GxWrite(B_GXFIFO_MTX_TRANS,0);B_GxWrite(B_GXFIFO_MTX_TRANS,0);
 /* Centre of a 240-wide card stays on its rotation axis, within raw-unit rounding. */
 if(fabs(120*model[0][0]+model[3][0])>1 || fabs(120*model[0][2]+model[3][2])>1)return -1;
 return 0;
}

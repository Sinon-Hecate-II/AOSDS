#include "design_terrain.h"
#include "game/Unk_02080440.h"
#include "game/terrain.h"
#include "game/design_map_edit.h"
#include "game/map_data.h"
extern s16 data_ov006_0236cadc[512],data_ov006_0236cedc[512];

/* Detached-map adaptations of the original Ov006 pipe helpers. The input
 * never aliases the battle map. Off-map reads return a non-pipe sentinel. */
typedef struct { const u16 *cells; unsigned w,h; } PipeDraft;
static const int pipe_dx[]={-1,1,0,0},pipe_dy[]={0,0,-1,1};
static int pipe_inside(const PipeDraft *d,int x,int y)
{return x>=0 && y>=0 && (unsigned)x<d->w && (unsigned)y<d->h;}
static unsigned pipe_cell(const PipeDraft *d,int x,int y)
{return pipe_inside(d,x,y)?d->cells[(unsigned)y*d->w+(unsigned)x]:0xffff;}
/* The original link tests treat end pieces as straight for connectivity. */
static unsigned pipe_sides(unsigned c)
{
 switch(c){
 case 0x142:case 0x162:case 0x120:case 0x121:case 0x122:return 3;
 case 0x143:case 0x163:case 0x102:case 0x103:case 0x123:return 12;
 case 0x140:return 2|8;case 0x141:return 1|8;
 case 0x160:return 2|4;case 0x161:return 1|4;default:return 0;
 }
}
static int pipe_link(const PipeDraft *d,int x,int y,int dir)
{
 unsigned c=pipe_cell(d,x+pipe_dx[dir],y+pipe_dy[dir]);
 if(!MAP_CELL_IS_PIPE(c))return PIPE_LINK_NONE;
 if(pipe_sides(c)&(1u<<(dir^1)))return PIPE_LINK_OPEN;
 switch(c){case 0x142:case 0x143:case 0x120:case 0x121:case 0x102:case 0x103:return PIPE_LINK_ACROSS;default:return PIPE_LINK_CLOSED;}
}
static int pipe_connected(const PipeDraft *d,int x,int y)
{
 unsigned c=pipe_cell(d,x,y);
 if(c!=0x142 && c!=0x143 && c!=0x162 && c!=0x163 && c!=0x140 && c!=0x141 && c!=0x160 && c!=0x161)return 0;
 unsigned mask=pipe_sides(c);
 for(int i=0;i<4;++i)if((mask&(1u<<i)) && pipe_link(d,x,y,i)!=PIPE_LINK_OPEN)return 0;
 return 1;
}
static int pipe_seam(const PipeDraft *d,int x,int y)
{
 unsigned c=pipe_cell(d,x,y);
 return c==0x142 || c==0x162?0x162:c==0x143 || c==0x163?0x163:0x180;
}
static int pipe_hold(const PipeDraft *d,int x,int y,int dir)
{
 int link=pipe_link(d,x,y,dir),nx=x+pipe_dx[dir],ny=y+pipe_dy[dir];
 if(!pipe_inside(d,nx,ny))return 2;
 unsigned c=pipe_cell(d,nx,ny);
 if(c==0x162 || c==0x163){
  if(dir<2 && c==0x163)return (pipe_link(d,nx,ny,2)==2 || pipe_link(d,nx,ny,3)==2)?2:0;
  if(dir>=2 && c==0x162)return (pipe_link(d,nx,ny,0)==2 || pipe_link(d,nx,ny,1)==2)?2:0;
  return 0;
 }
 if(link!=PIPE_LINK_ACROSS && link!=PIPE_LINK_OPEN)return 2;
 int count=0;
 /* Retail checks the X steps twice; preserve that behaviour. */
 for(int i=0;i<4;++i)if(pipe_dx[dir]+pipe_dx[i]!=0 && pipe_link(d,nx,ny,i)==PIPE_LINK_OPEN)++count;
 return count;
}
#include "design_pipe_fit.inc.c"
static void pipe_store(u16 *cells,const PipeDraft *d,int x,int y,int c)
{if(c>=0 && pipe_inside(d,x,y))cells[(unsigned)y*d->w+(unsigned)x]=(u16)c;}
/* Ov006_GetPipeEndCell: an unsupported seam becomes ordinary pipe before
 * fitting an end. Property counts are recalculated by the draft editor. */
static int pipe_end(u16 *cells,const PipeDraft *d,int x,int y)
{
 unsigned c=pipe_cell(d,x,y);
 if(!MAP_CELL_IS_PIPE(c))return -1;
 if(c==0x162 || c==0x163){
  if(pipe_connected(d,x,y))return -1;
  pipe_store(cells,d,x,y,pipe_fit(d,x,y,1));
 }
 static const int ends[]={0x121,0x120,0x103,0x102};
 int n=0,end=-1;
 for(int i=0;i<4;++i)if(pipe_link(d,x,y,i)==PIPE_LINK_OPEN){++n;end=ends[i];}
 return n==1?end:-1;
}
/* Ov006_RefitJoinedCellsAround uses two fit passes then an end-cap pass;
 * the centre is fitted after pass one, capped after pass two. */
static void pipe_refit_around(u16 *cells,const PipeDraft *d,int x,int y)
{
 for(int pass=0;pass<3;++pass){
  for(int dir=0;dir<4;++dir){
   int nx=x+pipe_dx[dir],ny=y+pipe_dy[dir];
   if(!pipe_inside(d,nx,ny))continue;
   int link=pipe_link(d,x,y,dir);unsigned c=pipe_cell(d,nx,ny);
   if(link==PIPE_LINK_OPEN || link==PIPE_LINK_ACROSS || c==0x162 || c==0x163)
    pipe_store(cells,d,nx,ny,pass==2?pipe_end(cells,d,nx,ny):pipe_fit(d,nx,ny,0));
  }
  if(pass<2 && MAP_CELL_IS_PIPE(pipe_cell(d,x,y)))
   pipe_store(cells,d,x,y,pass==1?pipe_end(cells,d,x,y):pipe_fit(d,x,y,0));
 }
}
static void pipe_refit_cross(u16 *cells,const PipeDraft *d,int x,int y)
{
 pipe_refit_around(cells,d,x,y);
 for(int i=0;i<4;++i){int nx=x+pipe_dx[i],ny=y+pipe_dy[i];if(pipe_inside(d,nx,ny))pipe_refit_around(cells,d,nx,ny);}
}

/* Draft-only shape selection. The DS editor's full placement functions also
 * manipulate the DS property list, display tasks and sound state, so do not
 * run them against live battle pointers. Use their cell conventions and
 * original river tables here, rejecting cases not yet covered. */
static unsigned draft_type(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)
{
 if(x<0 || y<0 || (unsigned)x>=w || (unsigned)y>=h)return TERRAIN_NONE;
 unsigned code=cells[(unsigned)y*w+(unsigned)x];
 return code<MAP_TILE_CODE_COUNT?MAP_TILE_TERRAIN(types[code]):TERRAIN_NONE;
}
int port_design_is_river_mouth(unsigned c)
{return c==0xfc || c==0xfd || c==0x11c || c==0x11d;}
static unsigned draft_code(const u16 *cells,unsigned w,unsigned h,int x,int y)
{return x>=0 && y>=0 && (unsigned)x<w && (unsigned)y<h?cells[(unsigned)y*w+(unsigned)x]:0xffff;}
static int land_at(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)
{
 unsigned t=draft_type(cells,types,w,h,x,y),c=draft_code(cells,w,h,x,y);
 return t!=TERRAIN_NONE && t!=TERRAIN_SEA && t!=TERRAIN_SHOAL && t!=TERRAIN_REEF &&
        !(t==TERRAIN_BRIDGE && (c==21 || c==22)) && !(t==TERRAIN_RIVER && port_design_is_river_mouth(c));
}
static int water_at(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)
{
 unsigned t=draft_type(cells,types,w,h,x,y);
 return t==TERRAIN_SEA || t==TERRAIN_SHOAL || t==TERRAIN_REEF ||
        (t==TERRAIN_RIVER && port_design_is_river_mouth(draft_code(cells,w,h,x,y)));
}
/* Ov006_IsRiverOrBridgeOnRiver and Ov006_CountsAsRiver differ in which
 * neighbouring bridge cells count. Preserve both predicates. */
static int river_at(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y,int include_bridge)
{
 unsigned t=draft_type(cells,types,w,h,x,y);
 if(t==TERRAIN_RIVER || port_design_is_river_mouth(draft_code(cells,w,h,x,y)))return 1;
 if(t!=TERRAIN_BRIDGE)return 0;
 unsigned code=draft_code(cells,w,h,x,y);int count=0;
 for(int i=0;i<4;++i){
  int nx=x+pipe_dx[i],ny=y+pipe_dy[i];unsigned nt=draft_type(cells,types,w,h,nx,ny);
  if(!port_design_is_river_mouth(draft_code(cells,w,h,nx,ny)) && (nt==TERRAIN_RIVER || (include_bridge && nt==TERRAIN_BRIDGE)))++count;
 }
 if(!count)return 0;
 int start=code==22?0:2,bridges=0;
 for(int i=start;i<start+2;++i){
  int nx=x+pipe_dx[i],ny=y+pipe_dy[i];
  if(water_at(cells,types,w,h,nx,ny))return 0;
  if(draft_type(cells,types,w,h,nx,ny)==TERRAIN_BRIDGE){
   if(!include_bridge || (code==22?draft_code(cells,w,h,nx,ny)==22:
       (draft_code(cells,w,h,x,y-1)==21 || draft_code(cells,w,h,x,y+1)==21)))++bridges;
  }
 }
 return bridges<2;
}
static int adjacent_bridge(const u16 *cells,unsigned w,unsigned h,int x,int y)
{
 static const int order[]={3,2,1,0};
 for(int i=0;i<4;++i){int d=order[i];unsigned c=draft_code(cells,w,h,x+pipe_dx[d],y+pipe_dy[d]);
  if(c==(unsigned)(d>=2?22:21))return (int)c;
 }
 return -1;
}
/* Ov006_GetRiverPiece: unlike the placement lookup, refresh only uses
 * the river neighbours, with the centre bit clear. Keep zero (no update)
 * distinct from a negative result (invalid river). */
static int river_piece(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)
{
 unsigned mask=0;
 for(int oy=-1;oy<=1;++oy)for(int ox=-1;ox<=1;++ox)
  if((ox || oy) && river_at(cells,types,w,h,x+ox,y+oy,1))
   mask|=1u<<(8-((oy+1)*3+ox+1));
 return data_ov006_0236cedc[mask];
}
/* Original placement lookups: the two land tables are indexed with the
 * centre bit set, the river table with the centre bit clear. */
static int river_shape(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)
{
 if(!land_at(cells,types,w,h,x,y))return -1;
 unsigned lm=0x10;
 for(int oy=-1;oy<=1;++oy)for(int ox=-1;ox<=1;++ox){
  if(!ox && !oy)continue;
  unsigned bit=1u<<(8-((oy+1)*3+ox+1));
  if(land_at(cells,types,w,h,x+ox,y+oy))lm|=bit;
 }
 int block=data_ov006_0236cedc[lm],river=river_piece(cells,types,w,h,x,y),code=block;
 if(block<0)return -1;
 if(!block){code=data_ov006_0236cadc[lm];if(code && river)code=river;}
 else if(river<0)return -1;
 else if(river>0){unsigned group=(unsigned)block&0xfe00;if(group==0 || group==0x2000 || group==0x4000)code=river;else return -1;}
 if(code<=0 || MAP_TILE_TERRAIN(types[code&0x1ff])!=TERRAIN_RIVER)return -1;
 return code&0x1ff;
}
int port_design_connected_cell(const u16 *cells,const u8 *types,unsigned w,unsigned h,
 unsigned x,unsigned y,unsigned terrain)
{
 if(!w || !h || w>30 || h>20 || x>=w || y>=h)return -1;
 unsigned old=cells[y*w+x];
 if(old>=MAP_TILE_CODE_COUNT)return -1;
 unsigned prev=MAP_TILE_TERRAIN(types[old]);
 const int dx[]={0,-1,1,0},dy[]={-1,0,0,1};
 const unsigned bits[]={DESIGN_NB_UP,DESIGN_NB_LEFT,DESIGN_NB_RIGHT,DESIGN_NB_DOWN};
 unsigned land=0,river=0;
 for(unsigned i=0;i<4;++i){
  if(land_at(cells,types,w,h,(int)x+dx[i],(int)y+dy[i]))land|=bits[i];
  if(river_at(cells,types,w,h,(int)x+dx[i],(int)y+dy[i],0))river|=bits[i];
 }
 if(terrain==TERRAIN_PIPE_SEAM){
  if(old!=0x142 && old!=0x143)return -1;
  for(unsigned i=0;i<4;++i){
   if((old==0x142 && (i==1 || i==2)) || (old==0x143 && (i==0 || i==3)))
    if(draft_type(cells,types,w,h,(int)x+dx[i],(int)y+dy[i])==TERRAIN_PIPE_SEAM)return -1;
  }
  return old+0x20;
 }
 if(terrain==TERRAIN_PIPE){
  PipeDraft d={cells,w,h};return pipe_fit(&d,(int)x,(int)y,1);
 }
 if(terrain==TERRAIN_BRIDGE){
  const unsigned lr=DESIGN_NB_LEFT|DESIGN_NB_RIGHT,ud=DESIGN_NB_UP|DESIGN_NB_DOWN;
  if(prev==TERRAIN_BRIDGE)return old;
  if(prev==TERRAIN_RIVER && !port_design_is_river_mouth(old)){
   if((river==0 || river==DESIGN_NB_UP || river==ud) &&
      ((land&lr) || draft_type(cells,types,w,h,(int)x-1,y)==TERRAIN_BRIDGE || draft_type(cells,types,w,h,(int)x+1,y)==TERRAIN_BRIDGE))return 21;
   if(river && !(river&~lr) && ((land&ud) || draft_type(cells,types,w,h,x,(int)y-1)==TERRAIN_BRIDGE || draft_type(cells,types,w,h,x,(int)y+1)==TERRAIN_BRIDGE))return 22;
   return -1;
  }
  if(prev!=TERRAIN_SEA && prev!=TERRAIN_SHOAL && prev!=TERRAIN_REEF)return -1;
  /* Ov006_PlaceBridge: single-land cases first consider river flow,
   * then fall through to the straight and three-neighbour cases. */
  if(land==DESIGN_NB_UP || land==DESIGN_NB_DOWN)return river && !(river&~lr)?21:22;
  if(land==DESIGN_NB_LEFT || land==DESIGN_NB_RIGHT)return river && !(river&~ud)?22:21;
  if(land==ud || ((land&ud)==ud && (land&lr)!=lr))return 22;
  if(land==lr || ((land&lr)==lr && (land&ud)!=ud))return 21;
  if((land&lr) && (land&ud) && land!=(lr|ud))return -1;
  return adjacent_bridge(cells,w,h,x,y);
 }
 if(terrain==TERRAIN_RIVER)return river_shape(cells,types,w,h,x,y);
 return -1;
}
/* Ov006_CountNeighborsOnSide / Ov006_MouthHasNoOutlet: five cells on
 * the outlet side, excluding the interior river itself. */
static int mouth_outlet_clear(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y,int dir)
{
 int dx=pipe_dx[dir],dy=pipe_dy[dir];
 for(int across=-1;across<=1;++across){
  if(land_at(cells,types,w,h,x+dx+across*dy,y+dy+across*dx))return 0;
  if(across && land_at(cells,types,w,h,x+across*dy,y+across*dx))return 0;
 }
 return 1;
}
static int river_neighbor_count(const u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)
{
 int count=0;
 for(int i=0;i<4;++i){int nx=x+pipe_dx[i],ny=y+pipe_dy[i];
  if(draft_type(cells,types,w,h,nx,ny)==TERRAIN_RIVER && !port_design_is_river_mouth(draft_code(cells,w,h,nx,ny)))++count;
 }
 return count;
}
/* Stored mouth graphics map to sea in bmap/003, but are river while being
 * edited. Use cell identity for river masks and leave the persisted mapping
 * untouched. Shoal/coast shape refits are handled by the existing adapter. */
static void add_mouths(u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)
{
 unsigned c=draft_code(cells,w,h,x,y);if(c!=24 && c!=57)return;
 static const unsigned codes[]={0x11d,0xfd,0xfc,0x11c};
 int start=c==57?0:2;
 for(int d=start;d<start+2;++d){int nx=x+pipe_dx[d],ny=y+pipe_dy[d];
  unsigned t=draft_type(cells,types,w,h,nx,ny);
  if(t!=TERRAIN_SEA && t!=TERRAIN_SHOAL && t!=TERRAIN_REEF)continue;
  if(port_design_is_river_mouth(draft_code(cells,w,h,nx,ny)))continue;
  if(mouth_outlet_clear(cells,types,w,h,nx,ny,d) && MAP_TILE_TERRAIN(types[codes[d]])==TERRAIN_SEA)
   cells[(unsigned)ny*w+(unsigned)nx]=(u16)codes[d];
 }
}
/* Ov006_RefreshNeighborRiverCells uses the raw river table. Its negative
 * branch stores plain cell 1 through func_ov006_0235da1c. The native draft
 * stores cell codes, not a second transient terrain grid; a converted
 * neighbour is therefore plain for all following lookups. */
static int refresh_river_neighbor(u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)
{
 if(draft_type(cells,types,w,h,x,y)!=TERRAIN_RIVER || port_design_is_river_mouth(draft_code(cells,w,h,x,y)))return 0;
 int piece=river_piece(cells,types,w,h,x,y);
 unsigned at=(unsigned)y*w+(unsigned)x;
 if(piece<0){
  if(MAP_TILE_TERRAIN(types[1])!=TERRAIN_PLAIN)return 0;
  cells[at]=1;
  if(y>0 && draft_type(cells,types,w,h,x,y-1)==TERRAIN_PLAIN)cells[at-w]=1;
  return 1;
 }
 if(piece>0 && MAP_TILE_TERRAIN(types[piece&0x1ff])==TERRAIN_RIVER){
  cells[at]=(u16)(piece&0x1ff);
  add_mouths(cells,types,w,h,x,y);
 }
 return 0;
}
static void reset_mouths(u16 *cells,const u8 *types,unsigned w,unsigned h,int x,int y)
{
 static const int dx[]={0,-1,1,0,-1,1,-1,1},dy[]={-1,-1,-1,1,1,1,0,0};
 for(int i=0;i<8;++i){int nx=x+dx[i],ny=y+dy[i];unsigned c=draft_code(cells,w,h,nx,ny);
  if(!port_design_is_river_mouth(c))continue;
  int dir=c==0x11d?0:c==0xfd?1:c==0xfc?2:3;
  unsigned mask=0;
  for(int oy=-1;oy<=1;++oy)for(int ox=-1;ox<=1;++ox)
   if((ox || oy) && land_at(cells,types,w,h,nx+ox,ny+oy))mask|=1u<<(8-((oy+1)*3+ox+1));
  int score=data_ov006_0236cedc[mask];
  if(score<0 || (dx[i] && dy[i] && !score) || !river_neighbor_count(cells,types,w,h,nx,ny) || !mouth_outlet_clear(cells,types,w,h,nx,ny,dir)){
   cells[(unsigned)ny*w+(unsigned)nx]=MAP_CELL_SEA;
   for(int d=0;d<4;++d){int rx=nx+pipe_dx[d],ry=ny+pipe_dy[d];
    if(draft_type(cells,types,w,h,rx,ry)==TERRAIN_RIVER){int shape=river_shape(cells,types,w,h,rx,ry);if(shape>=0)cells[(unsigned)ry*w+(unsigned)rx]=(u16)shape;}
   }
  }
 }
}
void port_design_refit_connections(u16 *cells,const u8 *types,unsigned w,unsigned h,unsigned x,unsigned y)
{
 if(!w || !h || w>30 || h>20 || x>=w || y>=h)return;
 PipeDraft d={cells,w,h};
 unsigned centre=pipe_cell(&d,x,y);
 if(centre!=0x162 && centre!=0x163)pipe_refit_cross(cells,&d,x,y);
 /* Preserve the original above/below/left/right visit order. A bounded
  * worklist propagates only actual invalid-river-to-plain conversions.
  * There can be at most one such conversion per cell in this edit. */
 static const int order[]={2,3,0,1};
 unsigned queue[30*20],head=0,tail=0;
 u8 queued[30*20]={0};
 queue[tail++]=y*w+x;queued[y*w+x]=1;
 while(head<tail){
  unsigned at=queue[head++];int cx=(int)(at%w),cy=(int)(at/w);
  for(int i=0;i<4;++i){int dir=order[i],nx=cx+pipe_dx[dir],ny=cy+pipe_dy[dir];
   if(!pipe_inside(&d,nx,ny))continue;
   if(refresh_river_neighbor(cells,types,w,h,nx,ny)){
    unsigned next=(unsigned)ny*w+(unsigned)nx;
    if(!queued[next]){queued[next]=1;queue[tail++]=next;}
   }
  }
  if(draft_type(cells,types,w,h,cx,cy)==TERRAIN_RIVER && river_neighbor_count(cells,types,w,h,cx,cy))
   add_mouths(cells,types,w,h,cx,cy);
  reset_mouths(cells,types,w,h,cx,cy);
 }
}

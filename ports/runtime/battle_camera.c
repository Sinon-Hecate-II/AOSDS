/* Matrix-command transport for original ov002 camera and sprite-cell code. */
#include "battle_camera.h"
#include "game/battle_scene.h"
#include <string.h>
extern s16 data_0214d4c4[];
BOOL Battle_IsSideAir(int);
void Battle_SetupCamera(void);
void Battle_SetSideProjection(int);
void Projection_BuildPerspectiveW(fx32,fx32,fx32,fx32,fx32,fx32,fx32,BOOL,MtxFx44 *);
void Battle_DrawSpriteCells(u16 *,int,int,int,int,int,int,int,int,u32,u32,int,int);
PortBattleCameraGlobal port_battle_camera_global;
static PortBattleCameraSideState states[2];
static BattleAnimTask sway_task;static int sway_done,shake_y[2];
extern u8 data_ov002_0236bbdc[];
void Battle_InitSway(BattleAnimTask *);
void Battle_UpdateSway(BattleAnimTask *);
void Battle_StepSideShake(u32);
void PortBattleCamera_SwayDone(void *task){(void)task;sway_done=1;}
void PortBattleCamera_Shake(unsigned s,int y){if(s<2)shake_y[s]=y;}
int port_battle_camera_bg_y(unsigned s){return shake_y[s&1];}
void port_battle_camera_reset(void){memset(states,0,sizeof(states));memset(&port_battle_camera_global,0,sizeof(port_battle_camera_global));memset(data_ov002_0236bbdc,0,2);shake_y[0]=shake_y[1]=sway_done=0;Battle_InitSway(&sway_task);}
void port_battle_camera_tick(void){if(!sway_done)Battle_UpdateSway(&sway_task);for(unsigned s=0;s<2;++s){states[s].battle.sway[0]=port_battle_camera_global.battle.sway[s];shake_y[s]=0;Battle_StepSideShake(s);}}
static PortBattleCameraSideData sides[2];
static s32 matrix[4][4],stack[8][4][4];
static unsigned depth,side;
static MtxFx44 projection;
static PortBattleQuadSink sink;
static void *sink_context;
u32 port_battle_matrix_mode,port_battle_matrix_store,port_battle_polygon,port_battle_texture,port_battle_palette;
static PortBattleGroundSink ground_sink;static void *ground_context;
void port_battle_camera_ground_sink(PortBattleGroundSink fn,void *context){ground_sink=fn;ground_context=context;}
PortBattleCameraSideState *PortBattleCamera_State(unsigned s){return &states[s&1];}
PortBattleCameraSideData *PortBattleCamera_Data(unsigned s){return &sides[s&1];}
static void identity(s32 m[4][4]){memset(m,0,16*sizeof(s32));for(unsigned i=0;i<4;++i)m[i][i]=4096;}
static void multiply(s32 rhs[4][4]){s32 out[4][4];for(unsigned i=0;i<4;++i)for(unsigned j=0;j<4;++j){long long n=0;for(unsigned k=0;k<4;++k)n+=(long long)matrix[i][k]*rhs[k][j];out[i][j]=(s32)(n>>12);}memcpy(matrix,out,sizeof(matrix));}
void PortBattleCamera_Translate(int x,int y,int z){s32 t[4][4];identity(t);t[0][3]=x;t[1][3]=y;t[2][3]=z;multiply(t);}
void PortBattleCamera_RotX(int sine,int cosine){s32 r[4][4];identity(r);r[1][1]=r[2][2]=cosine;r[1][2]=-sine;r[2][1]=sine;multiply(r);}
void PortBattleCamera_Push(void){if(depth<8)memcpy(stack[depth++],matrix,sizeof(matrix));}
void PortBattleCamera_Pop(void){if(depth)memcpy(matrix,stack[--depth],sizeof(matrix));}
void PortBattleCamera_Projection(int t,int b,int l,int r,int n,int f,int w,int load,void *out){(void)load;Projection_BuildPerspectiveW(t,b,l,r,n,f,w,FALSE,&projection);if(out)memcpy(out,&projection,sizeof(projection));}
void port_battle_camera_begin(unsigned s,const BattleLayout *layout,int combined,PortBattleQuadSink draw,void *context){
 side=s;depth=0;sink=draw;sink_context=context;sides[s].layout=layout;sides[s].unk_48=combined;
 /* Battle_DrawScene's constant look-at: (0,0,4096), up (0,4096,0), target origin. */
 identity(matrix);PortBattleCamera_Translate(0,0,-4096);Battle_SetupCamera();Battle_SetSideProjection(s);
 PortBattleSway *v=&states[s].battle.sway[0];
 PortBattleCamera_Translate(s?v->x+64:-64-v->x,v->y+(Battle_IsSideAir(s)?88:-8),v->z);
 PortBattleCamera_Translate(0,shake_y[s],0);
 unsigned idx=((v->angle+0x600)&65535)>>4;PortBattleCamera_RotX(data_0214d4c4[idx*2],data_0214d4c4[idx*2+1]);
 s32 scale[4][4];identity(scale);scale[0][0]=8192;multiply(scale);
}
static void project(int x,int y,int z,PortCameraVertex *v){
 s32 input[4]={(s16)x,(s16)y,(s16)z,4096};double pos[4];
 for(unsigned i=0;i<4;++i){long long a=0;for(unsigned k=0;k<4;++k)a+=(long long)matrix[i][k]*input[k];pos[i]=(double)(a>>12);}
 double clip[4]={0};for(unsigned i=0;i<4;++i)for(unsigned k=0;k<4;++k)clip[i]+=pos[k]*projection.m[k][i]/4096.0;
 v->clip_x=clip[0];v->clip_y=clip[1];v->clip_z=clip[2];v->w=clip[3];v->x=v->y=0;
 if(v->w!=0){v->x=side*128+64*(1+clip[0]/v->w);v->y=96*(1-clip[1]/v->w);}
}
void PortBattleCamera_Quad(int x,int y,int z,int w,int h,u32 sizeS,u32 sizeT,u32 tex,u32 pal,int flipX,int flipY){
 PortCameraVertex q[4];project(x,y,z,&q[0]);project(x+w,y,z,&q[1]);project(x+w,y+h,z,&q[2]);project(x,y+h,z,&q[3]);
 if(sink)sink(sink_context,q,sizeS,sizeT,tex,pal,flipX,flipY);
}
void port_battle_camera_cells(u16 *cells,const int a[12]){Battle_DrawSpriteCells(cells,a[0],a[1],a[2],a[3],a[4],a[5],a[6],a[7],a[8],a[9],a[10],a[11]);}

void PortBattleCamera_GroundXY(int x,int y,int z,int w,int h,int u0,int v0,int u1,int v1){PortCameraVertex q[4];project(x,y,z,&q[0]);project(x+w,y,z,&q[1]);project(x+w,y+h,z,&q[2]);project(x,y+h,z,&q[3]);if(ground_sink)ground_sink(ground_context,q,1,u0,v0,u1,v1);}
void PortBattleCamera_GroundXZ(int x,int y,int z,int w,int d,int u0,int v0,int u1,int v1){PortCameraVertex q[4];project(x,y,z,&q[0]);project(x+w,y,z,&q[1]);project(x+w,y,z+d,&q[2]);project(x,y,z+d,&q[3]);if(ground_sink)ground_sink(ground_context,q,w==64?3:2,u0,v1,u1,v0); /* Gx_SendQuadXZ assigns v0 to z+depth. */}

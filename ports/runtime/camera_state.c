/* Native divider transport; camera and matrix arithmetic remain original C. */
#include "task_runtime.h"
#include "unit_audio.h"
#include "camera_state.h"
#include "game/camera_preset.h"
#include "game/Unk_02080440.h"
#include "game/script_slot.h"
#include <stdint.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
extern Camera data_022a7d5c;
extern int gCameraPresetIndex;
#ifdef AWDS_NATIVE
extern s16 data_0214d4c4[8192];
#else
s16 data_0214d4c4[]={
#include "data/main/data_0214d4c4.inc.c"
};
#endif
void Camera_SetFromMapScroll(Camera *);
void Camera_UpdateViewMatrix(Camera *);
void Camera_BuildMatrices(Camera *,MtxFx44 *);
void Camera_Set(Camera *,s32,s32,s32,u16,u16,u16);
void G3i_PerspectiveW_(fx32,fx32,fx32,fx32,fx32,fx32,BOOL,MtxFx44 *);
BOOL MapView_FindScroll(int *,int *,BOOL);
void MapView_ScrollStep(int);
void MapScroll_BuildSpeedTable(MapScrollSlot *);
void MapScroll_Step(MapScrollSlot *);
static long long quotient;
void PortNative_DividerStart(fx32 n,fx32 d){
 if(!d){quotient=n<0?1:-1;return;}
 if(n==INT32_MIN && d==-1){quotient=LLONG_MIN;return;}
 quotient=((long long)n*4294967296LL)/d;
}
fx32 FX_Div(fx32 n,fx32 d){PortNative_DividerStart(n,d);return (fx32)(((long long)((unsigned long long)quotient+0x80000ULL))>>20);}
void FX_DivAsync(fx32 n,fx32 d){PortNative_DividerStart(n,d);}
void FX_InvAsync(fx32 d){PortNative_DividerStart(0x1000,d);}
fx32 FX_GetDivResult(void){return (fx32)(((long long)((unsigned long long)quotient+0x80000ULL))>>20);}
long long Divider_WaitRawQuotient64(void){return quotient;}
static MtxFx44 projection;
static MapScrollSlot scroll;
static int scrolling,pan_active,pan_reverse;
static CameraPanTask pan;
static int battle_pair,battle_hold,battle_out;
static unsigned battle_x,battle_y;
static Camera saved_battle_camera;
static CameraPanTask saved_battle_pan;
static MapScrollSlot saved_battle_scroll;
static int saved_battle_scrolling,saved_battle_pan_active,saved_battle_pan_reverse;
void CameraPan_InitFromScrollTile(CameraPanTask *);
void CameraPan_UpdateCurve5(CameraPanTask *);
void CameraPan_UpdateCurve4Reverse(CameraPanTask *);
void Map3d_ScreenToTilePos(int,int,VecFx32 *);
void PortCamera_PanComplete(void){pan_active=0;}
void port_camera_pan(int reverse,int frames){
 if(frames<1 || frames>32767)return;
 CameraPan_InitFromScrollTile(&pan);pan.frames=frames;pan_active=1;pan_reverse=!!reverse;
 port_unit_audio_effect(reverse?155:156);
}
void port_camera_battle_cancel(void){
 if(!battle_pair)return;
 data_022a7d5c=saved_battle_camera;pan=saved_battle_pan;scroll=saved_battle_scroll;
 scrolling=saved_battle_scrolling;pan_active=saved_battle_pan_active;pan_reverse=saved_battle_pan_reverse;
 battle_pair=battle_hold=battle_out=0;
}
static void battle_pan_init(int reverse,int frames){
 s16 x=MAP_STATE->cursorX,y=MAP_STATE->cursorY;
 MAP_STATE->cursorX=battle_x;MAP_STATE->cursorY=battle_y;
 port_camera_pan(reverse,frames);
 MAP_STATE->cursorX=x;MAP_STATE->cursorY=y;
}
void port_camera_battle_enter(unsigned x,unsigned y){
 port_camera_battle_cancel();saved_battle_camera=data_022a7d5c;saved_battle_pan=pan;saved_battle_scroll=scroll;
 saved_battle_scrolling=scrolling;saved_battle_pan_active=pan_active;saved_battle_pan_reverse=pan_reverse;
 battle_x=x;battle_y=y;battle_pair=battle_hold=1;battle_out=0;scrolling=0;
 battle_pan_init(1,16);
}
void port_camera_battle_exit(void){
 if(!battle_pair)return;
 data_022a7d5c=saved_battle_camera;battle_out=1;
 battle_pan_init(0,32);
 data_022a7d5c.x=pan.from[0];data_022a7d5c.y=pan.from[1];data_022a7d5c.z=pan.from[2];
}
int port_camera_battle_step(void){
 if(!battle_pair)return 1;
 if(pan_reverse)CameraPan_UpdateCurve4Reverse(&pan);else CameraPan_UpdateCurve5(&pan);
 if(pan_active)return 0;
 if(battle_out)port_camera_battle_cancel();
 return 1;
}
void port_camera_tile_at(int sx,int sy,int *x,int *y){VecFx32 p;Map3d_ScreenToTilePos(sx,sy,&p);*x=p.x/512;*y=-p.y/512;}
static double inverse[3][3];
static int ground_valid;
static int clamp(int v,int length,int visible){int max=length>visible?length-visible:0;return v<0?0:v>max?max:v;}
unsigned port_camera_view_width(void){return gCameraPresets[gCameraPresetIndex].viewWidth;}
unsigned port_camera_view_height(void){return gCameraPresets[gCameraPresetIndex].viewHeight;}
int port_camera_preset(unsigned preset){
 if(preset>=5)return -1;
 gCameraPresetIndex=preset;scrolling=pan_active=0;
 Camera_Set(&data_022a7d5c,gCameraPresets[preset].x,gCameraPresets[preset].y,gCameraPresets[preset].z,gCameraPresets[preset].rotX,gCameraPresets[preset].rotY,gCameraPresets[preset].rotZ);
 MAP_STATE->unk_1c4->scrollFlags=0;
 return 0;
}
static unsigned ai_controls_view;
void port_camera_ai_control(unsigned enabled){ai_controls_view=enabled!=0;}
void port_camera_reset(void){
 ai_controls_view=0;port_camera_preset(0);memset(&scroll,0,sizeof(scroll));
 G3i_PerspectiveW_(0x800,0xddb,0x1555,1,0x2000,0x1000,FALSE,&projection);
}
int port_camera_pointer_blocked(void){return pan_active || battle_hold || ai_controls_view;}
int port_camera_busy(void){return pan_active || scrolling || (MAP_STATE->unk_1c4->scrollFlags&15);}
void PortCamera_ScrollComplete(void){scrolling=0;}
static void clamp_view(void){
 Unk_02080440_1c4 *v=MAP_STATE->unk_1c4;
 int x=clamp(v->scrollX,v->mapWidth*16,port_camera_view_width()*16),y=clamp(v->scrollY,v->mapHeight*16,port_camera_view_height()*16);
 if(x!=v->scrollX)v->scrollFlags&=~3;
 if(y!=v->scrollY)v->scrollFlags&=~12;
 v->scrollX=x;v->scrollY=y;
}
void MapView_ScrollToPixel(int,int);
/* UnitShowTask_CheckVisible follows the moving pixel position even before
 * visibility is tested. Retain that edge rule while suspending cursor follow. */
void port_camera_ai_follow_pixel(int x,int y){
 if(!ai_controls_view || scrolling || pan_active)return;
 MapView_ScrollToPixel(x,y);clamp_view();
}
/* Native transport for MapScroll_Start's target calculation and original
 * speed table. Script ownership is supplied by the retail AI build boundary. */
int port_camera_scroll_tile(int x,int y,int centre){
 if(scrolling || pan_active)return 0;
 if(!MapView_FindScroll(&x,&y,centre!=0))return 1;
 memset(&scroll,0,sizeof(scroll));scroll.targetX=x*16;scroll.targetY=y*16;
 MAP_STATE->unk_1c4->scrollFlags=0;
 MapScroll_BuildSpeedTable(&scroll);scrolling=1;
 return 1;
}
void port_camera_follow(int centre){
 Unk_02080440_1c4 *v=MAP_STATE->unk_1c4;
 int x=MAP_STATE->cursorX,y=MAP_STATE->cursorY;
 if(pan_active){if(pan_reverse)CameraPan_UpdateCurve4Reverse(&pan);else CameraPan_UpdateCurve5(&pan);return;}
 if(scrolling){MapScroll_Step(&scroll);clamp_view();return;}
 if(ai_controls_view){clamp_view();return;}
 if(centre){
  MapView_FindScroll(&x,&y,TRUE);
  v->scrollX=clamp(x,v->mapWidth,port_camera_view_width())*16;
  v->scrollY=clamp(y,v->mapHeight,port_camera_view_height())*16;v->scrollFlags=0;return;
 }
 MapView_FindScroll(&x,&y,FALSE);
 x=clamp(x,v->mapWidth,port_camera_view_width())*16;y=clamp(y,v->mapHeight,port_camera_view_height())*16;
 if(abs(x-v->scrollX)>16 || abs(y-v->scrollY)>16){
  memset(&scroll,0,sizeof(scroll));scroll.targetX=x;scroll.targetY=y;
  v->scrollFlags=0;MapScroll_BuildSpeedTable(&scroll);scrolling=1;MapScroll_Step(&scroll);
 }else MapView_ScrollStep(4);
 clamp_view();
}
static void invert_ground(void){
 const MtxFx44 *m=&data_022a7d5c.mtx44;double h[3][3],det;
 for(unsigned j=0;j<3;++j){unsigned c=j==2?3:j;h[j][0]=m->m[0][c]/128.0;h[j][1]=-m->m[1][c]/128.0;h[j][2]=m->m[3][c];}
 det=h[0][0]*(h[1][1]*h[2][2]-h[1][2]*h[2][1])-h[0][1]*(h[1][0]*h[2][2]-h[1][2]*h[2][0])+h[0][2]*(h[1][0]*h[2][1]-h[1][1]*h[2][0]);
 ground_valid=det!=0 && data_022a7d5c.z!=0;
 if(!ground_valid)return;
 for(unsigned i=0;i<3;++i)for(unsigned j=0;j<3;++j){unsigned r0=(j+1)%3,r1=(j+2)%3,c0=(i+1)%3,c1=(i+2)%3;inverse[i][j]=(h[r0][c0]*h[r1][c1]-h[r0][c1]*h[r1][c0])/det;}
}
void port_camera_prepare(int scroll_y_pixels){
 s16 saved=MAP_STATE->unk_1c4->scrollY,saved_x=MAP_STATE->unk_1c4->scrollX;
 if(scroll_y_pixels>=0)MAP_STATE->unk_1c4->scrollY=scroll_y_pixels;
 MAP_STATE->unk_1c4->scrollX=clamp(saved_x,MAP_STATE->unk_1c4->mapWidth*16,port_camera_view_width()*16);
 MAP_STATE->unk_1c4->scrollY=clamp(MAP_STATE->unk_1c4->scrollY,MAP_STATE->unk_1c4->mapHeight*16,port_camera_view_height()*16);
 if(!pan_active && !battle_hold)Camera_SetFromMapScroll(&data_022a7d5c);
 Camera_UpdateViewMatrix(&data_022a7d5c);Camera_BuildMatrices(&data_022a7d5c,&projection);
 MAP_STATE->unk_1c4->scrollX=saved_x;MAP_STATE->unk_1c4->scrollY=saved;invert_ground();
}
/* Original recap camera uses hundredths of a tile, independently of the
 * battle scroll clamp. The caller restores the previous camera afterwards. */
void port_camera_prepare_recap(int x,int y,int z){
 const CameraPreset *p=&gCameraPresets[0];
 Camera_Set(&data_022a7d5c,p->x+(x-50)*512/100,p->y+y*512/100,p->z+z*512/100,p->rotX,p->rotY,p->rotZ);
 Camera_UpdateViewMatrix(&data_022a7d5c);Camera_BuildMatrices(&data_022a7d5c,&projection);invert_ground();
}
static void project_world(fx32 x,fx32 y,fx32 z,PortCameraVertex *out){
 const MtxFx44 *m=&data_022a7d5c.mtx44;long long v[4];
 for(unsigned c=0;c<4;++c)v[c]=((long long)x*m->m[0][c]+(long long)y*m->m[1][c]+(long long)z*m->m[2][c]+((long long)m->m[3][c]*4096))>>12;
 out->clip_x=v[0];out->clip_y=v[1];out->clip_z=v[2];out->w=v[3];if(v[3]<=0){out->x=out->y=-100000;return;}
 out->x=128.0+128.0*v[0]/v[3];out->y=96.0-96.0*v[1]/v[3];
}
void port_camera_project(double x,double y,double z,PortCameraVertex *out){project_world((fx32)(x*32),(fx32)(-y*32),(fx32)(z*32),out);}
void port_camera_ground(double sx,double sy,double *x,double *y){
 if(!ground_valid){*x=*y=-100000;return;}
 double a=sx/128-1,b=1-sy/96,d=inverse[2][0]*a+inverse[2][1]*b+inverse[2][2];
 if(d==0){*x=*y=-100000;return;}
 *x=(inverse[0][0]*a+inverse[0][1]*b+inverse[0][2])/d;
 *y=(inverse[1][0]*a+inverse[1][1]*b+inverse[1][2])/d;
}
int port_camera_screen_tile(int x,int y,unsigned width,unsigned height,int *tile_x,int *tile_y)
{
 double world_x,world_y;
 port_camera_ground(x,y,&world_x,&world_y);
 if(!(world_x>=0 && world_x<width*16 && world_y>=0 && world_y<height*16))return 0;
 *tile_x=(int)(world_x/16);
 *tile_y=(int)(world_y/16);
 return 1;
}

void port_camera_quad(double x,double y,double width,double height,int terrain,PortCameraVertex out[4]){
 const MtxFx33 *r=&data_022a7d5c.invRot;
 /* Original GX unit/tall quads: x=-256..260, y=-4..512/1024. */
 const fx32 lx[4]={(fx32)(width*16+4),(fx32)(width*16+4),(fx32)(-width*16),(fx32)(-width*16)};
 const fx32 ly[4]={-4,(fx32)(height*32),(fx32)(height*32),-4};
 for(unsigned i=0;i<4;++i){fx32 wx=(fx32)(x*32)+(fx32)(((long long)lx[i]*r->m[0][0]+(long long)ly[i]*r->m[1][0])>>12),wy=(fx32)(-y*32)+(terrain?32:0)+(fx32)(((long long)lx[i]*r->m[0][1]+(long long)ly[i]*r->m[1][1])>>12),wz=(fx32)(((long long)lx[i]*r->m[0][2]+(long long)ly[i]*r->m[1][2])>>12);project_world(wx,wy,wz,&out[i]);}
}
const Camera *port_camera_data(void){return &data_022a7d5c;}

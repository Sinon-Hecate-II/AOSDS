#ifndef PORT_BATTLE_CAMERA_H
#define PORT_BATTLE_CAMERA_H
#include "sdk/fx.h"
#include "game/battle_layout.h"
#include "camera_clip.h"
typedef struct PortBattleSway {s16 x,y,z;u16 angle;} PortBattleSway;
typedef struct PortBattleCameraSideState {struct {PortBattleSway sway[1];s16 bgScroll[1];u16 pipeTexture;} battle;} PortBattleCameraSideState;
typedef struct PortBattleCameraSideData {u8 unk_48;const BattleLayout *layout;} PortBattleCameraSideData;
typedef struct PortBattleCameraGlobal {struct {PortBattleSway sway[2];s16 unk_40c[2];} battle;} PortBattleCameraGlobal;
extern PortBattleCameraGlobal port_battle_camera_global;
void port_battle_camera_reset(void);
void port_battle_camera_tick(void);
void PortBattleCamera_SwayDone(void *);
void PortBattleCamera_Shake(unsigned,int);
int port_battle_camera_bg_y(unsigned);
typedef void (*PortBattleQuadSink)(void *,const PortCameraVertex[4],unsigned,unsigned,unsigned,unsigned,int,int);
extern u32 port_battle_matrix_mode,port_battle_matrix_store,port_battle_polygon,port_battle_texture,port_battle_palette;
PortBattleCameraSideState *PortBattleCamera_State(unsigned);
PortBattleCameraSideData *PortBattleCamera_Data(unsigned);
void PortBattleCamera_Translate(int,int,int);
void PortBattleCamera_RotX(int,int);
void PortBattleCamera_Push(void);
void PortBattleCamera_Pop(void);
void PortBattleCamera_Projection(int,int,int,int,int,int,int,int,void *);
void PortBattleCamera_Quad(int,int,int,int,int,u32,u32,u32,u32,int,int);
void port_battle_camera_begin(unsigned,const BattleLayout *,int,PortBattleQuadSink,void *);
typedef void (*PortBattleGroundSink)(void *,const PortCameraVertex[4],unsigned,int,int,int,int);
void port_battle_camera_ground_sink(PortBattleGroundSink,void *);
void PortBattleCamera_GroundXY(int,int,int,int,int,int,int,int,int);
void PortBattleCamera_GroundXZ(int,int,int,int,int,int,int,int,int);
void port_battle_camera_cells(u16 *,const int args[12]);
#endif

#ifndef PORT_NATIVE_SDK_GX_H
#define PORT_NATIVE_SDK_GX_H
#include "../../../include/sdk/gx.h"
/* Only the VRAM bank/control path is mapped here. Geometry/FIFO and DMA are
 * not implemented by this adapter and must not be called by native bindings. */
typedef union PortVramControls { u32 align; u8 bytes[12]; } PortVramControls;
extern PortVramControls port_vram_controls;
extern u32 port_display_control[2];
extern u16 port_3d_control;
#undef REG_VRAMCNT_ABCD
#undef REG_VRAMCNT_A
#undef REG_VRAMCNT_B
#undef REG_VRAMCNT_C
#undef REG_VRAMCNT_D
#undef REG_VRAMCNT_E
#undef REG_VRAMCNT_F
#undef REG_VRAMCNT_G
#undef REG_VRAMCNT_H
#undef REG_VRAMCNT_I
#undef IO_VRAM_BANKS_H_I_CTRL
#undef REG_DISPCNT
#undef REG_DB_DISPCNT
#undef REG_DISP3DCNT
#define REG_VRAMCNT_ABCD ((volatile u32 *)&port_vram_controls.bytes[0])
#define REG_VRAMCNT_A ((volatile u8 *)&port_vram_controls.bytes[0])
#define REG_VRAMCNT_B ((volatile u8 *)&port_vram_controls.bytes[1])
#define REG_VRAMCNT_C ((volatile u8 *)&port_vram_controls.bytes[2])
#define REG_VRAMCNT_D ((volatile u8 *)&port_vram_controls.bytes[3])
#define REG_VRAMCNT_E ((volatile u8 *)&port_vram_controls.bytes[4])
#define REG_VRAMCNT_F ((volatile u8 *)&port_vram_controls.bytes[5])
#define REG_VRAMCNT_G ((volatile u8 *)&port_vram_controls.bytes[6])
#define REG_VRAMCNT_H ((volatile u8 *)&port_vram_controls.bytes[8])
#define REG_VRAMCNT_I ((volatile u8 *)&port_vram_controls.bytes[9])
#define IO_VRAM_BANKS_H_I_CTRL ((volatile u16 *)&port_vram_controls.bytes[8])
#define REG_DISPCNT ((volatile u32 *)&port_display_control[0])
#define REG_DB_DISPCNT ((volatile u32 *)&port_display_control[1])
#define REG_DISP3DCNT ((volatile u16 *)&port_3d_control)
#endif

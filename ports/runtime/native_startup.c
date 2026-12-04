#include "native_startup.h"
#include "task_runtime.h"
void ScreenWipe_GrowCornersStart(Task *task);
void ScreenWipe_GrowCornersUpdate(Task *task);
void func_0202d6a8(Task *task);
void func_020fd934(Task *task);
void port_missing_CursorBandTask_Update(Task *task) { (void)task; port_task_fault("CursorBandTask_Update"); }
void port_missing_GameMode_StartNext(Task *task) { (void)task; port_task_fault("GameMode_StartNext"); }
void port_missing_MainMenu_DrawFrame(Task *task) { (void)task; port_task_fault("MainMenu_DrawFrame"); }
void port_missing_MainMenu_OpenUpdate(Task *task) { (void)task; port_task_fault("MainMenu_OpenUpdate"); }
void port_missing_MainMenu_PageFlipUpdate(Task *task) { (void)task; port_task_fault("MainMenu_PageFlipUpdate"); }
void port_missing_MainMenu_Setup(Task *task) { (void)task; port_task_fault("MainMenu_Setup"); }
void port_missing_MedalCountTask_Update(Task *task) { (void)task; port_task_fault("MedalCountTask_Update"); }
void port_missing_Overlay_SwapSlot4ForSlots0And1(Task *task) { (void)task; port_task_fault("Overlay_SwapSlot4ForSlots0And1"); }
void port_missing_Overlay_SwapSlots0And1ForSlot4(Task *task) { (void)task; port_task_fault("Overlay_SwapSlots0And1ForSlot4"); }
void port_missing_ScreenWipe_EaseUpUpdate(Task *task) { (void)task; port_task_fault("ScreenWipe_EaseUpUpdate"); }
void port_missing_SongFadeOut_End(Task *task) { (void)task; port_task_fault("SongFadeOut_End"); }
void port_missing_SongFadeOut_Step(Task *task) { (void)task; port_task_fault("SongFadeOut_Step"); }
void port_missing_WindowWipe_StartHide(Task *task) { (void)task; port_task_fault("WindowWipe_StartHide"); }
void port_missing_func_02005a0c(Task *task) { (void)task; port_task_fault("func_02005a0c"); }
void port_missing_func_0202eccc(Task *task) { (void)task; port_task_fault("func_0202eccc"); }
void port_missing_func_0202ef24(Task *task) { (void)task; port_task_fault("func_0202ef24"); }
BOOL port_missing_func_020b983c(void) { port_task_fault("func_020b983c"); return FALSE; }
void port_missing_func_ov004_022ade10(Task *task) { (void)task; port_task_fault("func_ov004_022ade10"); }
void EventScript_Init(void); void port_bind_EventScript_Init(Task *task) { (void)task; EventScript_Init(); }
void Link_ClearPlay(void); void port_bind_Link_ClearPlay(Task *task) { (void)task; Link_ClearPlay(); }
void MainMenu_ClearCursors(void); void port_bind_MainMenu_ClearCursors(Task *task) { (void)task; MainMenu_ClearCursors(); }
void MainMenu_Prepare(void); void port_bind_MainMenu_Prepare(Task *task) { (void)task; MainMenu_Prepare(); }
void MapSelect_ResetTables(void); void port_bind_MapSelect_ResetTables(Task *task) { (void)task; MapSelect_ResetTables(); }
void func_0200a630(void); void port_bind_func_0200a630(Task *task) { (void)task; func_0200a630(); }
void func_0202f94c(void); void port_bind_func_0202f94c(Task *task) { (void)task; func_0202f94c(); }

#include "native_data.h"
#include <string.h>

#define BOOT_SCRIPT(name, address, count) TaskScriptCmd name[count];
#define BOOT_BIND(address, target)
#include "startup_layout.inc"
#undef BOOT_SCRIPT
#undef BOOT_BIND

static uintptr_t boot_reference(u32 address)
{
    switch (address) {
#define BOOT_SCRIPT(name, address, count)
#define BOOT_BIND(address, target) case address: return (uintptr_t)target;
#include "startup_layout.inc"
#undef BOOT_SCRIPT
#undef BOOT_BIND
    default: return address;
    }
}

static int decode_script(FILE *file, TaskScriptCmd *out, unsigned count, u64 *checksum)
{
    for (unsigned i = 0; i < count; ++i) {
        PortDsTaskScriptCmd cmd;
        if (fread(&cmd, 1, sizeof(cmd), file) != sizeof(cmd)) return 0;
        const u8 *bytes = (const u8 *)&cmd;
        for (unsigned j = 0; j < sizeof(cmd); ++j)
            *checksum = (*checksum ^ bytes[j]) * UINT64_C(1099511628211);
        out[i] = (TaskScriptCmd){cmd.op, cmd.arg, boot_reference(cmd.value)};
    }
    return 1;
}

int port_native_startup_load(void)
{
    static int loaded;
    if (loaded) return 1;
    FILE *file = port_native_data_open("startup.bin");
    if (!file) return 0;
    char magic[4];
    u64 checksum = UINT64_C(14695981039346656037);
    int ok = fread(magic, 1, sizeof(magic), file) == sizeof(magic) &&
             memcmp(magic, "AWS1", sizeof(magic)) == 0;
#define BOOT_SCRIPT(name, address, count) ok = ok && decode_script(file, name, count, &checksum);
#define BOOT_BIND(address, target)
#include "startup_layout.inc"
#undef BOOT_SCRIPT
#undef BOOT_BIND
    ok = ok && fgetc(file) == EOF && !ferror(file);
    fclose(file);
    loaded = ok && checksum == UINT64_C(0xba03b6a894cfa36);
    if (!loaded) fprintf(stderr, "Native data: startup.bin invalid (format=%d, checksum=%016llx, expected 0ba03b6a894cfa36).\n", ok, (unsigned long long)checksum);
    return loaded;
}

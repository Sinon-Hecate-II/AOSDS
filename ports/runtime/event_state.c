#include "event_state.h"
#include "game/event_script.h"
#include "game/Unk_022977a4.h"
#include <string.h>
#include "game/native_map_list_tables.h"
#include "game/main_menu.h"
#include "game/battle_save.h"
#include "game/play_records.h"
#include "game/visual_mode.h"
#include "game/save_progress.h"
#include "game/save_data.h"
#include "game/Unk_022a7fac.h"
#include "host_files.h"
#include "game/Unk_0216e2b0.h"

u32 gLinkPlay;
u8 gEventSkipState;
Unk_0216e2b0 data_0216e2b0;
s16 data_0216e29c, data_0216e2a8;
void Screens_InitEffectState(void);
MapListTables data_0229c768;
MainMenu data_0229c720;
MainMenu *data_021599d0 = &data_0229c720;
void MainMenu_Init(void);
/* Save_ResetProgress defaults Visual A and music on. Native boot does not
 * run the cartridge save initializer; retain explicit choices across maps. */
PlayRecords gPlayRecords={.visualMode=VISUAL_A,.unk_0e=1};
SaveRecordBuffer data_02291774;
SaveSlotTable data_02297f3c;
u32 data_02297fa8[2 * SAVE_SLOT_COUNT];
Unk_022a7fac data_022a7fac;
Unk_022a7b80 data_022a7b80;
static Unk_027c0280 graphics, secondary_graphics;
static Unk_02080440 secondary_screen;
static Unk_02080440_5c native_weather[2];
Unk_02080440_48 data_02183b08, data_02189cd8;
static u8 sub_bg[0x20000], sub_palette[0x400];
#ifdef AWDS_NATIVE
extern char gBmapDir[6];
#else
char gBmapDir[] = {
#include "data/main/gBmapDir.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern char gTileCodeFileMap248First[4];
#else
char gTileCodeFileMap248First[] = {
#include "data/main/gTileCodeFileMap248First.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern char gTileCodeFileDefault[4];
#else
char gTileCodeFileDefault[] = {
#include "data/main/gTileCodeFileDefault.inc.c"
};
#endif
static u8 main_bg[0x20000];
static u8 palette[0x400];
Unk_027c0280 *data_027c0280;
Unk_027c0288 data_027c0288;
EventScriptSlot data_022977f0[EVENT_SCRIPT_SLOTS];
const EventScriptCommand *gEventScriptQueue[EVENT_SCRIPT_QUEUE_SIZE];
u16 gEventTextMap[EVENT_TEXT_MAP_ROWS][EVENT_TEXT_MAP_WIDTH];
u16 gEventScriptKeys;
s16 gEventScriptOwnsInput;
u8 *data_02297790;
u16 data_022978e0[SCREEN_HEIGHT];
s16 data_027c0240, data_027c024c, data_02297774;
u8 gGameFlagsLow[4];
Unk_022977a4 data_022977a4;

BOOL PortNative_IsMainBg(const void *pointer) {
  uintptr_t address = (uintptr_t)pointer;
  return address >= (uintptr_t)main_bg && address < (uintptr_t)main_bg + sizeof(main_bg);
}
Unk_027c0280 *PortNative_GfxForScreen(const void *screen) {
  if (screen == data_027c0288.unk_00 || screen == &graphics) return &graphics;
  if (screen == data_027c0288.unk_04 || screen == &secondary_graphics) return &secondary_graphics;
  port_task_fault("unregistered native screen");
  return &graphics;
}
void port_event_prepare(void) {
  unsigned i;
  Unk_02080440 *main_screen = data_027c027c;
  data_027c0288.unk_00 = main_screen;
  data_027c0288.unk_04 = &secondary_screen;
  Unk_02080440_48 *worlds[2] = {&data_02183b08, &data_02189cd8};
  port_file_clear_regions();
  for (i=0;i<2;++i) {
    Unk_02080440_48 *state = worlds[i];
    memset(state, 0, sizeof(*state));
    state->unk_1c4 = (Unk_02080440_1c4 *)&state->unk_184;
    state->mapTiles = (MapTiles *)state->mapTilesBuf;
    state->units = STATE_UNIT_SLOTS(state);
    state->players = state->playerSlots;
    state->tileCodeTerrain = state->tileCodeTerrainBuf;
    state->unk_6088 = state->unk_6088Buf;
    port_file_register(state->tileCodeTerrain, sizeof(state->tileCodeTerrainBuf));
    memset(&native_weather[i],0,sizeof(native_weather[i]));
    main_screen->unk_5c[i]=&native_weather[i];
    secondary_screen.unk_5c[1-i]=&native_weather[i];
    main_screen->unk_48[i] = state;
    secondary_screen.unk_48[1-i] = state;
  }
  memset(&secondary_graphics,0,sizeof(secondary_graphics));
  secondary_graphics.bgVram = sub_bg;
  secondary_graphics.paletteBuffer = sub_palette;
  memset(&data_02297f3c,0,sizeof(data_02297f3c));
  memset(data_02297f3c.id,0xff,sizeof(data_02297f3c.id));
  memset(&graphics, 0, sizeof(graphics));
  graphics.bgVram = main_bg;
  graphics.paletteBuffer = palette;
  data_027c0280 = &graphics;
  MainMenu_Init();
  Screens_InitEffectState();
}

# `ports/runtime/intro_original/bridge.c`

[Source index](README.md) · [Contributor guides](../README.md)

[Open source](../../../ports/runtime/intro_original/bridge.c) · 256 lines.

Generated lexical navigation. Signatures and selected declarations are copied from source; call names are syntactic candidates, not a verified call graph. See the linked mode guide for behaviour and state semantics. Unknown identifiers remain unknown.

## Definitions

| Definition | Source lines | Call names (first 18, if any) |
|---|---|---|
| `static int load_intro_cells(void)` | [32–44](../../../ports/runtime/intro_original/bridge.c#L32-L44) | `port_native_data_open`, `port_intro_data_read`, `fclose` |
| `static void fail(const char *message)` | [67](../../../ports/runtime/intro_original/bridge.c#L67) | `snprintf` |
| `const char *port_boot_original_error(void)` | [68](../../../ports/runtime/intro_original/bridge.c#L68) | — |
| `static Node *node_for(void *p)` | [69](../../../ports/runtime/intro_original/bridge.c#L69) | — |
| `void Task_ResumeScript(void *p)` | [72](../../../ports/runtime/intro_original/bridge.c#L72) | `node_for`, `fail` |
| `void Task_Destroy(void *p)` | [73](../../../ports/runtime/intro_original/bridge.c#L73) | `node_for`, `fail`, `destroy` |
| `Task *Task_Create(const TaskScriptCmd *script,void *parent)` | [74](../../../ports/runtime/intro_original/bridge.c#L74) | `memset`, `run_script`, `fail` |
| `static void run_script(Node *n)` | [75](../../../ports/runtime/intro_original/bridge.c#L75) | `Task_Destroy`, `fail` |
| `void Screen_SetCurrentGfx(void *p)` | [76](../../../ports/runtime/intro_original/bridge.c#L76) | — |
| `void Screen_SetCurrent(void *p)` | [77](../../../ports/runtime/intro_original/bridge.c#L77) | — |
| `void Screen_SetBgMode(int mode)` | [78](../../../ports/runtime/intro_original/bridge.c#L78) | `GFX_BG_MODE` |
| `BOOL Screen_IsTextBg(int layer)` | [79](../../../ports/runtime/intro_original/bridge.c#L79) | `GFX_BG_MODE` |
| `BOOL Screen_IsAffineBg(int layer)` | [80](../../../ports/runtime/intro_original/bridge.c#L80) | `Screen_IsTextBg` |
| `void Screen_InitLayers(const GfxLayer *config)` | [81](../../../ports/runtime/intro_original/bridge.c#L81) | `GFX_LAYER`, `Screen_IsAffineBg`, `memset` |
| `void Gfx_ClearLayerMap(int layer)` | [82](../../../ports/runtime/intro_original/bridge.c#L82) | `memset`, `GFX_LAYER` |
| `void Gfx_RequestLayerCopy(int layer)` | [83](../../../ports/runtime/intro_original/bridge.c#L83) | — |
| `void Palette_Flush(void)` | [84](../../../ports/runtime/intro_original/bridge.c#L84) | — |
| `static size_t capacity(void *p)` | [85–91](../../../ports/runtime/intro_original/bridge.c#L85-L91) | `REGION` |
| `void Mem_Copy32(const void *src,void *dst,u32 size)` | [92](../../../ports/runtime/intro_original/bridge.c#L92) | `capacity`, `fail`, `memmove` |
| `void Mem_Zero32(u32 value,void *dst,u32 size)` | [93](../../../ports/runtime/intro_original/bridge.c#L93) | `capacity`, `fail` |
| `void TileMap_AddToEntries(u16 *p,u16 size,int add)` | [94](../../../ports/runtime/intro_original/bridge.c#L94) | `capacity`, `fail` |
| `void Bg_FillRect(u16 *p,int x,int y,int w,int h,int value)` | [95](../../../ports/runtime/intro_original/bridge.c#L95) | `capacity`, `fail` |
| `void *Ov004_GetResourceData(const char *name)` | [96](../../../ports/runtime/intro_original/bridge.c#L96) | `getenv`, `fail`, `strcmp`, `strlen`, `snprintf`, `strncmp`, `fopen`, `fseek`, `ftell`, `fclose`, `malloc`, `fread`, `free`, `strcpy` |
| `void Ov004_CopyResource(const char *name,void *out)` | [97](../../../ports/runtime/intro_original/bridge.c#L97) | `co_copy`, `Ov004_GetResourceData`, `Mem_Copy32` |
| `void Data_Unpack(const void *src,void *dst)` | [98](../../../ports/runtime/intro_original/bridge.c#L98) | `capacity`, `port_lz77`, `fail` |
| `void Ov004_UnpackResource(const char *name,void *out)` | [99](../../../ports/runtime/intro_original/bridge.c#L99) | `Ov004_GetResourceData`, `Data_Unpack` |
| `void Ov004_StartClock(Unk_ov004_022bf158 *s)` | [100](../../../ports/runtime/intro_original/bridge.c#L100) | — |
| `void Ov004_ResetClock(Unk_ov004_022bf158 *s)` | [101](../../../ports/runtime/intro_original/bridge.c#L101) | `Ov004_StartClock` |
| `void Ov004_UpdateElapsedFrames(Unk_ov004_022bf158 *s)` | [102](../../../ports/runtime/intro_original/bridge.c#L102) | — |
| `u64 OS_GetTick(void)` | [103](../../../ports/runtime/intro_original/bridge.c#L103) | — |
| `void Ov004_ApplyBgCharBase(void)` | [104](../../../ports/runtime/intro_original/bridge.c#L104) | — |
| `static Task *fade_start(int kind,int screen,int frames,int from,int to,const void *colors,int first,int count)` | [108](../../../ports/runtime/intro_original/bridge.c#L108) | `Task_Create`, `TASK_LIST`, `node_for`, `fail`, `memcpy` |
| `Task *func_020fccd8(void *parent,int frames)` | [109](../../../ports/runtime/intro_original/bridge.c#L109) | `fade_start` |
| `Task *BrightnessFade_StartOutBlackScreen0(void *parent,int frames)` | [110](../../../ports/runtime/intro_original/bridge.c#L110) | `fade_start` |
| `Task *PaletteFade_StartFromBlack(int parent,void *colors,int frames,int first,int count)` | [111](../../../ports/runtime/intro_original/bridge.c#L111) | `fade_start` |
| `static void identity(double m[4][4])` | [116](../../../ports/runtime/intro_original/bridge.c#L116) | `memset` |
| `static void multiply(double m[4][4],double n[4][4])` | [119](../../../ports/runtime/intro_original/bridge.c#L119) | `floor`, `memcpy` |
| `void G3X_Reset(void)` | [120](../../../ports/runtime/intro_original/bridge.c#L120) | `identity` |
| `void G3X_SetClearColor(int c,int a,int d,int p,BOOL f)` | [121](../../../ports/runtime/intro_original/bridge.c#L121) | — |
| `void G3i_LookAt_(const void *a,const void *b,void *c,int d,int e)` | [122](../../../ports/runtime/intro_original/bridge.c#L122) | — |
| `void G3i_PerspectiveW_(int a,int b,int c,int d,int e,int f,BOOL g,void *h)` | [123](../../../ports/runtime/intro_original/bridge.c#L123) | — |
| `void G3i_OrthoW_(int a,int b,int c,int d,int e,int f,int g,int h,int i)` | [124](../../../ports/runtime/intro_original/bridge.c#L124) | — |
| `void G3_RotY(int sine,int cosine)` | [125](../../../ports/runtime/intro_original/bridge.c#L125) | `identity`, `multiply` |
| `static uint32_t rgb5(unsigned c)` | [126](../../../ports/runtime/intro_original/bridge.c#L126) | — |
| `static double edge(double ax,double ay,double bx,double by,double x,double y)` | [127](../../../ports/runtime/intro_original/bridge.c#L127) | — |
| `static void triangle(Vertex a,Vertex b,Vertex c)` | [128–152](../../../ports/runtime/intro_original/bridge.c#L128-L152) | `edge`, `fabs`, `floor`, `fmin`, `ceil`, `fmax`, `fail`, `rgb5` |
| `static void emit_polygon(void)` | [153](../../../ports/runtime/intro_original/bridge.c#L153) | `memcpy`, `triangle` |
| `void B_GxWrite(int reg,u32 value)` | [154–172](../../../ports/runtime/intro_original/bridge.c#L154-L172) | `memcpy`, `fail`, `identity`, `multiply`, `floor`, `emit_polygon` |
| `int func_ov004_022ada10(void)` | [173](../../../ports/runtime/intro_original/bridge.c#L173) | `B_GxWrite` |
| `void Sprite_Queue(int list,int x,int y,void *cells,int attr,int tile)` | [176](../../../ports/runtime/intro_original/bridge.c#L176) | `fail` |
| `void func_0200270c(int x,int y,int attr,int list,int mirror)` | [177](../../../ports/runtime/intro_original/bridge.c#L177) | `Sprite_Queue` |
| `static int render_bg(int layer,uint32_t *out)` | [179–192](../../../ports/runtime/intro_original/bridge.c#L179-L192) | `GFX_LAYER`, `memset`, `memcpy`, `fail`, `Screen_IsAffineBg`, `rgb5`, `port_text_bg` |
| `static unsigned to555(uint32_t v)` | [193](../../../ports/runtime/intro_original/bridge.c#L193) | — |
| `static uint32_t blend(uint32_t top,uint32_t bottom,unsigned eva,unsigned evb)` | [194](../../../ports/runtime/intro_original/bridge.c#L194) | `to555`, `rgb5` |
| `static void render_objects(uint32_t *out,int priority)` | [195–199](../../../ports/runtime/intro_original/bridge.c#L195-L199) | `rgb5` |
| `static void compose(void)` | [200–203](../../../ports/runtime/intro_original/bridge.c#L200-L203) | `rgb5`, `render_bg`, `GFX_LAYER`, `blend`, `render_objects`, `to555` |
| `static void co_copy(uintptr_t id,void *out)` | [207](../../../ports/runtime/intro_original/bridge.c#L207) | `getenv`, `fail`, `Mem_Copy32`, `snprintf`, `fopen`, `fseek`, `ftell`, `fclose`, `malloc`, `fread`, `capacity`, `port_lz77`, `free`, `memset` |
| `void port_boot_original_close(void)` | [217](../../../ports/runtime/intro_original/bridge.c#L217) | `free`, `memset` |
| `static void start_scene(unsigned number)` | [218](../../../ports/runtime/intro_original/bridge.c#L218) | `Task_Destroy`, `memset`, `Ov004_ResetClock`, `Ov004_StartClock` |
| `int port_boot_original_begin(void)` | [220–230](../../../ports/runtime/intro_original/bridge.c#L220-L230) | `B_LoadIntroData`, `load_intro_cells`, `fail`, `port_native_presentation_load`, `port_boot_original_close`, `memset`, `GFX_BG_MODE`, `port_boot_read_resource`, `snprintf`, `Ov004_GetResourceData`, `port_wallpaper_offsets`, `memcpy`, `start_scene` |
| `unsigned port_boot_original_scene(void)` | [231](../../../ports/runtime/intro_original/bridge.c#L231) | — |
| `unsigned port_boot_original_frame(void)` | [232](../../../ports/runtime/intro_original/bridge.c#L232) | — |
| `static void run_nodes(unsigned list)` | [233–240](../../../ports/runtime/intro_original/bridge.c#L233-L240) | `Math_Ease`, `memcpy`, `Palette_Darken`, `Task_Destroy`, `run_script`, `update` |
| `int port_boot_original_tick(void)` | [241–246](../../../ports/runtime/intro_original/bridge.c#L241-L246) | `start_scene`, `memset`, `G3X_Reset`, `run_nodes`, `BgAffine_FromParams`, `compose` |
| `int port_boot_original_draw(uint32_t *top)` | [247](../../../ports/runtime/intro_original/bridge.c#L247) | `memcpy` |
| `int port_boot_original_matrix_checks(void)` | [249–256](../../../ports/runtime/intro_original/bridge.c#L249-L256) | `G3X_Reset`, `G3_RotY`, `B_GxWrite`, `fabs` |

## File-scope declaration landmarks

The declaration excerpt is intentionally truncated; consult the linked source for initialisers and additional comma-separated variables. These may include declarations as well as definitions.

| Declaration | Line | Source excerpt |
|---|---|---|
| `u32 gTaskSystemReady` | [18](../../../ports/runtime/intro_original/bridge.c#L18) | `u32 gTaskSystemReady;` |
| `Unk_027c0280 *data_027c0280` | [19](../../../ports/runtime/intro_original/bridge.c#L19) | `Unk_027c0280 *data_027c0280;` |
| `Unk_027c0288 data_027c0288` | [20](../../../ports/runtime/intro_original/bridge.c#L20) | `Unk_027c0288 data_027c0288;` |
| `Unk_02080440 *data_027c027c` | [21](../../../ports/runtime/intro_original/bridge.c#L21) | `Unk_02080440 *data_027c027c;` |
| `int data_027c0284` | [22](../../../ports/runtime/intro_original/bridge.c#L22) | `int data_027c0284;` |
| `static Unk_ov004_022bf158 state` | [23](../../../ports/runtime/intro_original/bridge.c#L23) | `static Unk_ov004_022bf158 state;` |
| `Unk_ov004_022bf158 *data_ov004_022bf158` | [24](../../../ports/runtime/intro_original/bridge.c#L24) | `Unk_ov004_022bf158 *data_ov004_022bf158=&state;` |
| `static u8 bg3_buffer[0x10000]` | [25](../../../ports/runtime/intro_original/bridge.c#L25) | `static u8 bg3_buffer[0x10000],block_buffer[0x4800];` |
| `void *data_ov004_022bf150` | [26](../../../ports/runtime/intro_original/bridge.c#L26) | `void *data_ov004_022bf150=bg3_buffer,*data_ov004_022bf154=block_buffer;` |
| `u16 B_data_02177b08[4096]` | [27](../../../ports/runtime/intro_original/bridge.c#L27) | `u16 B_data_02177b08[4096],B_data_02178b08[4096],B_data_02179b08[4096],B_data_0217ab08[4096];` |
| `u32 B_REG_DISP3DCNT` | [28](../../../ports/runtime/intro_original/bridge.c#L28) | `u32 B_REG_DISP3DCNT,B_REG_SWAP_BUFFERS,B_REG_VIEWPORT,B_REG_MTX_STORE;` |
| `OamCellList1 B_data_027c0040` | [29](../../../ports/runtime/intro_original/bridge.c#L29) | `OamCellList1 B_data_027c0040, B_data_027c0028;` |
| `OamCellList4 B_data_027c01c0` | [30](../../../ports/runtime/intro_original/bridge.c#L30) | `OamCellList4 B_data_027c01c0;` |
| `static u16 portrait_cells[38]` | [31](../../../ports/runtime/intro_original/bridge.c#L31) | `static u16 portrait_cells[38];` |
| `unsigned RES_WALL_RACHEL_MAP` | [45](../../../ports/runtime/intro_original/bridge.c#L45) | `unsigned RES_WALL_RACHEL_MAP, RES_WALL_RACHEL_PALETTE;` |
| `unsigned RES_WALL_JOHN_MAP` | [46](../../../ports/runtime/intro_original/bridge.c#L46) | `unsigned RES_WALL_JOHN_MAP, RES_WALL_JOHN_PALETTE;` |
| `unsigned RES_WALL_SASHA_MAP` | [47](../../../ports/runtime/intro_original/bridge.c#L47) | `unsigned RES_WALL_SASHA_MAP, RES_WALL_SASHA_PALETTE;` |
| `unsigned RES_WALL_BITTMANN_MAP` | [48](../../../ports/runtime/intro_original/bridge.c#L48) | `unsigned RES_WALL_BITTMANN_MAP, RES_WALL_BITTMANN_PALETTE;` |
| `unsigned RES_WALL_KOUZOU_MAP` | [49](../../../ports/runtime/intro_original/bridge.c#L49) | `unsigned RES_WALL_KOUZOU_MAP, RES_WALL_KOUZOU_PALETTE;` |
| `unsigned RES_WALL_ZIPO_MAP` | [50](../../../ports/runtime/intro_original/bridge.c#L50) | `unsigned RES_WALL_ZIPO_MAP, RES_WALL_ZIPO_PALETTE;` |
| `unsigned RES_WALL_CHAKKA_MAP` | [51](../../../ports/runtime/intro_original/bridge.c#L51) | `unsigned RES_WALL_CHAKKA_MAP, RES_WALL_CHAKKA_PALETTE;` |
| `unsigned RES_WALL_CANDLE_MAP` | [52](../../../ports/runtime/intro_original/bridge.c#L52) | `unsigned RES_WALL_CANDLE_MAP, RES_WALL_CANDLE_PALETTE;` |
| `static Unk_027c0280 gfx[2]` | [53](../../../ports/runtime/intro_original/bridge.c#L53) | `static Unk_027c0280 gfx[2];` |
| `static u8 bg[2][BG_BYTES]` | [54](../../../ports/runtime/intro_original/bridge.c#L54) | `static u8 bg[2][BG_BYTES],obj[2][0x20000],pal[2][0x400],extpal[4096];` |
| `static u16 maps[2][4][MAP_BYTES/2]` | [55](../../../ports/runtime/intro_original/bridge.c#L55) | `static u16 maps[2][4][MAP_BYTES/2];` |
| `static u8 tex[TEX_BYTES]` | [56](../../../ports/runtime/intro_original/bridge.c#L56) | `static u8 tex[TEX_BYTES],texpal[0x100];` |
| `static uint32_t canvas[256*192]` | [57](../../../ports/runtime/intro_original/bridge.c#L57) | `static uint32_t canvas[256*192],cached[256*192];` |
| `static double depth[256*192]` | [58](../../../ports/runtime/intro_original/bridge.c#L58) | `static double depth[256*192];` |
| `static unsigned ticks` | [59](../../../ports/runtime/intro_original/bridge.c#L59) | `static unsigned ticks,clock_start,scene_number,ready,main_done;` |
| `static char error_text[192]` | [60](../../../ports/runtime/intro_original/bridge.c#L60) | `static char error_text[192];` |
| `static Ov004Task main_task` | [61](../../../ports/runtime/intro_original/bridge.c#L61) | `static Ov004Task main_task;` |
| `static Node nodes[NODE_COUNT]` | [64](../../../ports/runtime/intro_original/bridge.c#L64) | `static Node nodes[NODE_COUNT];static unsigned node_serial;` |
| `static unsigned node_serial` | [64](../../../ports/runtime/intro_original/bridge.c#L64) | `static unsigned node_serial;` |
| `static Resource resources[128]` | [66](../../../ports/runtime/intro_original/bridge.c#L66) | `static Resource resources[128];static unsigned resource_count;` |
| `static unsigned resource_count` | [66](../../../ports/runtime/intro_original/bridge.c#L66) | `static unsigned resource_count;` |
| `static double model[4][4]` | [113](../../../ports/runtime/intro_original/bridge.c#L113) | `static double model[4][4],matrix_stack[32][4][4];static unsigned stack_count,matrix_mode,stream_count,vertex_half,vertex_count;` |
| `static unsigned stack_count` | [113](../../../ports/runtime/intro_original/bridge.c#L113) | `static unsigned stack_count,matrix_mode,stream_count,vertex_half,vertex_count;` |
| `static int32_t streamed[3]` | [114](../../../ports/runtime/intro_original/bridge.c#L114) | `static int32_t streamed[3];static u32 tex_param,pal_base,poly_attr,color;` |
| `static u32 tex_param` | [114](../../../ports/runtime/intro_original/bridge.c#L114) | `static u32 tex_param,pal_base,poly_attr,color;` |
| `static Vertex vertices[4]` | [115](../../../ports/runtime/intro_original/bridge.c#L115) | `static Vertex vertices[4];static double tex_u,tex_v;static s16 vertex_x,vertex_y;static int perspective=1;` |
| `static double tex_u` | [115](../../../ports/runtime/intro_original/bridge.c#L115) | `static double tex_u,tex_v;static s16 vertex_x,vertex_y;static int perspective=1;` |
| `static s16 vertex_x` | [115](../../../ports/runtime/intro_original/bridge.c#L115) | `static s16 vertex_x,vertex_y;static int perspective=1;` |
| `static int perspective` | [115](../../../ports/runtime/intro_original/bridge.c#L115) | `static int perspective=1;` |
| `static QueuedSprite sprites[256]` | [175](../../../ports/runtime/intro_original/bridge.c#L175) | `static QueuedSprite sprites[256];static unsigned sprite_count;` |
| `static unsigned sprite_count` | [175](../../../ports/runtime/intro_original/bridge.c#L175) | `static unsigned sprite_count;` |
| `static uint32_t bg_layers[4][256*192]` | [178](../../../ports/runtime/intro_original/bridge.c#L178) | `static uint32_t bg_layers[4][256*192];` |
| `extern char co_info_body_files[28][2][48]` | [204](../../../ports/runtime/intro_original/bridge.c#L204) | `extern char co_info_body_files[28][2][48];` |
| `extern u8 port_co_mood_palettes[28][8][32]` | [206](../../../ports/runtime/intro_original/bridge.c#L206) | `extern u8 port_co_mood_palettes[28][8][32];` |
| `static Callback init_callbacks[]` | [215](../../../ports/runtime/intro_original/bridge.c#L215) | `static Callback init_callbacks[]={Ov004Task_InitSpriteScene,Ov004Task_InitPictureScene,Ov004Task_SetupLayer3SceneWithLayers1And2,Ov004Task_SetupLayer2Scen…` |
| `static Callback update_callbacks[]` | [216](../../../ports/runtime/intro_original/bridge.c#L216) | `static Callback update_callbacks[]={Ov004Task_PlayTwoTurningQuadsScene,Ov004Task_RunBannerTimeline,Ov004Task_PlayTurningQuadScene2,Ov004Task_RunSlidingQua…` |

## Selected local variable landmarks

These are lexical declaration candidates, not exhaustive variable documentation. Parameters are in the function signatures above. Read the original function body for initialisers, units, lifetime and invariants.

- `load_intro_cells` ([32–44](../../../ports/runtime/intro_original/bridge.c#L32-L44)): `const PortIntroDataTarget targets[]` ([33](../../../ports/runtime/intro_original/bridge.c#L33)); `FILE *file` ([39](../../../ports/runtime/intro_original/bridge.c#L39)); `int ok` ([41](../../../ports/runtime/intro_original/bridge.c#L41))
- `node_for` ([69](../../../ports/runtime/intro_original/bridge.c#L69)): `unsigned i` ([69](../../../ports/runtime/intro_original/bridge.c#L69))
- `Task_ResumeScript` ([72](../../../ports/runtime/intro_original/bridge.c#L72)): `Node *n` ([72](../../../ports/runtime/intro_original/bridge.c#L72))
- `Task_Destroy` ([73](../../../ports/runtime/intro_original/bridge.c#L73)): `Node *n` ([73](../../../ports/runtime/intro_original/bridge.c#L73))
- `Task_Create` ([74](../../../ports/runtime/intro_original/bridge.c#L74)): `unsigned i` ([74](../../../ports/runtime/intro_original/bridge.c#L74)); `Node *n` ([74](../../../ports/runtime/intro_original/bridge.c#L74))
- `run_script` ([75](../../../ports/runtime/intro_original/bridge.c#L75)): `unsigned budget` ([75](../../../ports/runtime/intro_original/bridge.c#L75)); `const TaskScriptCmd *c` ([75](../../../ports/runtime/intro_original/bridge.c#L75))
- `Screen_IsTextBg` ([79](../../../ports/runtime/intro_original/bridge.c#L79)): `int mode` ([79](../../../ports/runtime/intro_original/bridge.c#L79))
- `Screen_InitLayers` ([81](../../../ports/runtime/intro_original/bridge.c#L81)): `unsigned i` ([81](../../../ports/runtime/intro_original/bridge.c#L81)); `int screen` ([81](../../../ports/runtime/intro_original/bridge.c#L81)); `GfxLayer *l` ([81](../../../ports/runtime/intro_original/bridge.c#L81))
- `capacity` ([85–91](../../../ports/runtime/intro_original/bridge.c#L85-L91)): `uintptr_t v` ([85](../../../ports/runtime/intro_original/bridge.c#L85)); `unsigned i` ([85](../../../ports/runtime/intro_original/bridge.c#L85))
- `Mem_Zero32` ([93](../../../ports/runtime/intro_original/bridge.c#L93)): `u32 *p` ([93](../../../ports/runtime/intro_original/bridge.c#L93)); `unsigned i` ([93](../../../ports/runtime/intro_original/bridge.c#L93))
- `TileMap_AddToEntries` ([94](../../../ports/runtime/intro_original/bridge.c#L94)): `unsigned i` ([94](../../../ports/runtime/intro_original/bridge.c#L94))
- `Bg_FillRect` ([95](../../../ports/runtime/intro_original/bridge.c#L95)): `int a` ([95](../../../ports/runtime/intro_original/bridge.c#L95)); `u16 *v` ([95](../../../ports/runtime/intro_original/bridge.c#L95))
- `Ov004_GetResourceData` ([96](../../../ports/runtime/intro_original/bridge.c#L96)): `unsigned i` ([96](../../../ports/runtime/intro_original/bridge.c#L96)); `char path[1024]` ([96](../../../ports/runtime/intro_original/bridge.c#L96)); `const char *root` ([96](../../../ports/runtime/intro_original/bridge.c#L96)); `FILE *f` ([96](../../../ports/runtime/intro_original/bridge.c#L96)); `long n` ([96](../../../ports/runtime/intro_original/bridge.c#L96))
- `Ov004_CopyResource` ([97](../../../ports/runtime/intro_original/bridge.c#L97)): `void *p` ([97](../../../ports/runtime/intro_original/bridge.c#L97)); `unsigned i` ([97](../../../ports/runtime/intro_original/bridge.c#L97))
- `Data_Unpack` ([98](../../../ports/runtime/intro_original/bridge.c#L98)): `unsigned i` ([98](../../../ports/runtime/intro_original/bridge.c#L98)); `size_t n` ([98](../../../ports/runtime/intro_original/bridge.c#L98))
- `Ov004_UnpackResource` ([99](../../../ports/runtime/intro_original/bridge.c#L99)): `void *p` ([99](../../../ports/runtime/intro_original/bridge.c#L99))
- `Ov004_ResetClock` ([101](../../../ports/runtime/intro_original/bridge.c#L101)): `unsigned i` ([101](../../../ports/runtime/intro_original/bridge.c#L101))
- `fade_start` ([108](../../../ports/runtime/intro_original/bridge.c#L108)): `Task *t` ([108](../../../ports/runtime/intro_original/bridge.c#L108)); `Node *n` ([108](../../../ports/runtime/intro_original/bridge.c#L108))
- `identity` ([116](../../../ports/runtime/intro_original/bridge.c#L116)): `unsigned i` ([116](../../../ports/runtime/intro_original/bridge.c#L116))
- `multiply` ([119](../../../ports/runtime/intro_original/bridge.c#L119)): `double v[4][4]` ([119](../../../ports/runtime/intro_original/bridge.c#L119)); `unsigned i` ([119](../../../ports/runtime/intro_original/bridge.c#L119))
- `G3_RotY` ([125](../../../ports/runtime/intro_original/bridge.c#L125)): `double m[4][4]` ([125](../../../ports/runtime/intro_original/bridge.c#L125))
- `rgb5` ([126](../../../ports/runtime/intro_original/bridge.c#L126)): `unsigned r` ([126](../../../ports/runtime/intro_original/bridge.c#L126))
- `triangle` ([128–152](../../../ports/runtime/intro_original/bridge.c#L128-L152)): `double ax` ([129](../../../ports/runtime/intro_original/bridge.c#L129)); `int x` ([129](../../../ports/runtime/intro_original/bridge.c#L129)); `unsigned width` ([129](../../../ports/runtime/intro_original/bridge.c#L129)); `double w0` ([139](../../../ports/runtime/intro_original/bridge.c#L139)); `int u` ([139](../../../ports/runtime/intro_original/bridge.c#L139)); `unsigned at` ([139](../../../ports/runtime/intro_original/bridge.c#L139))
- `emit_polygon` ([153](../../../ports/runtime/intro_original/bridge.c#L153)): `Vertex input[8]` ([153](../../../ports/runtime/intro_original/bridge.c#L153)); `unsigned i` ([153](../../../ports/runtime/intro_original/bridge.c#L153)); `Vertex prev` ([153](../../../ports/runtime/intro_original/bridge.c#L153)); `int pin` ([153](../../../ports/runtime/intro_original/bridge.c#L153)); `Vertex cur` ([153](../../../ports/runtime/intro_original/bridge.c#L153)); `int cin` ([153](../../../ports/runtime/intro_original/bridge.c#L153)); `double t` ([153](../../../ports/runtime/intro_original/bridge.c#L153)); `Vertex v` ([153](../../../ports/runtime/intro_original/bridge.c#L153))
- `B_GxWrite` ([154–172](../../../ports/runtime/intro_original/bridge.c#L154-L172)): `unsigned i` ([154](../../../ports/runtime/intro_original/bridge.c#L154)); `double m[4][4]` ([160](../../../ports/runtime/intro_original/bridge.c#L160)); `double p[4]` ([169](../../../ports/runtime/intro_original/bridge.c#L169)); `Vertex *v` ([169](../../../ports/runtime/intro_original/bridge.c#L169))
- `func_0200270c` ([177](../../../ports/runtime/intro_original/bridge.c#L177)): `int xx` ([177](../../../ports/runtime/intro_original/bridge.c#L177))
- `render_bg` ([179–192](../../../ports/runtime/intro_original/bridge.c#L179-L192)): `Unk_027c0280 *g` ([179](../../../ports/runtime/intro_original/bridge.c#L179)); `GfxLayer *l` ([179](../../../ports/runtime/intro_original/bridge.c#L179)); `BgControl *c` ([179](../../../ports/runtime/intro_original/bridge.c#L179)); `size_t offset` ([179](../../../ports/runtime/intro_original/bridge.c#L179)); `unsigned x` ([179](../../../ports/runtime/intro_original/bridge.c#L179)); `u8 *tiles` ([179](../../../ports/runtime/intro_original/bridge.c#L179)); `BgAffine *a` ([182](../../../ports/runtime/intro_original/bridge.c#L182)); `int sx` ([183](../../../ports/runtime/intro_original/bridge.c#L183)); `unsigned tile` ([183](../../../ports/runtime/intro_original/bridge.c#L183)); `unsigned sx` ([188](../../../ports/runtime/intro_original/bridge.c#L188)); `unsigned po` ([188](../../../ports/runtime/intro_original/bridge.c#L188))
- `blend` ([194](../../../ports/runtime/intro_original/bridge.c#L194)): `unsigned a` ([194](../../../ports/runtime/intro_original/bridge.c#L194)); `unsigned v` ([194](../../../ports/runtime/intro_original/bridge.c#L194))
- `render_objects` ([195–199](../../../ports/runtime/intro_original/bridge.c#L195-L199)): `static const u8 widths[3][4]` ([195](../../../ports/runtime/intro_original/bridge.c#L195)); `unsigned n` ([195](../../../ports/runtime/intro_original/bridge.c#L195)); `QueuedSprite *q` ([196](../../../ports/runtime/intro_original/bridge.c#L196)); `int k` ([196](../../../ports/runtime/intro_original/bridge.c#L196)); `const u16 *c` ([196](../../../ports/runtime/intro_original/bridge.c#L196)); `unsigned a0` ([196](../../../ports/runtime/intro_original/bridge.c#L196)); `int cx` ([196](../../../ports/runtime/intro_original/bridge.c#L196)); `int dx` ([197](../../../ports/runtime/intro_original/bridge.c#L197)); `unsigned sx` ([197](../../../ports/runtime/intro_original/bridge.c#L197))
- `compose` ([200–203](../../../ports/runtime/intro_original/bridge.c#L200-L203)): `Unk_027c0280 *g` ([200](../../../ports/runtime/intro_original/bridge.c#L200)); `unsigned i` ([200](../../../ports/runtime/intro_original/bridge.c#L200)); `int priority` ([200](../../../ports/runtime/intro_original/bridge.c#L200)); `u8 plane[256*192]` ([200](../../../ports/runtime/intro_original/bridge.c#L200)); `uint32_t backdrop` ([200](../../../ports/runtime/intro_original/bridge.c#L200)); `unsigned bgid` ([201](../../../ports/runtime/intro_original/bridge.c#L201)); `uint32_t c` ([201](../../../ports/runtime/intro_original/bridge.c#L201)); `unsigned c` ([202](../../../ports/runtime/intro_original/bridge.c#L202)); `int v` ([202](../../../ports/runtime/intro_original/bridge.c#L202))
- `co_copy` ([207](../../../ports/runtime/intro_original/bridge.c#L207)): `unsigned co` ([207](../../../ports/runtime/intro_original/bridge.c#L207)); `char path[1024]` ([207](../../../ports/runtime/intro_original/bridge.c#L207)); `const char *root` ([207](../../../ports/runtime/intro_original/bridge.c#L207)); `FILE *f` ([207](../../../ports/runtime/intro_original/bridge.c#L207)); `long n` ([207](../../../ports/runtime/intro_original/bridge.c#L207)); `u8 *bytes` ([207](../../../ports/runtime/intro_original/bridge.c#L207)); `size_t written` ([207](../../../ports/runtime/intro_original/bridge.c#L207))
- `port_boot_original_close` ([217](../../../ports/runtime/intro_original/bridge.c#L217)): `unsigned i` ([217](../../../ports/runtime/intro_original/bridge.c#L217))
- `start_scene` ([218](../../../ports/runtime/intro_original/bridge.c#L218)): `unsigned i` ([218](../../../ports/runtime/intro_original/bridge.c#L218))
- `port_boot_original_begin` ([220–230](../../../ports/runtime/intro_original/bridge.c#L220-L230)): `unsigned i` ([220](../../../ports/runtime/intro_original/bridge.c#L220)); `char name[8]` ([227](../../../ports/runtime/intro_original/bridge.c#L227)); `u8 *p` ([228](../../../ports/runtime/intro_original/bridge.c#L228)); `size_t map_offset` ([228](../../../ports/runtime/intro_original/bridge.c#L228))
- `run_nodes` ([233–240](../../../ports/runtime/intro_original/bridge.c#L233-L240)): `Node *ordered[NODE_COUNT]` ([234](../../../ports/runtime/intro_original/bridge.c#L234)); `unsigned serials[NODE_COUNT]` ([234](../../../ports/runtime/intro_original/bridge.c#L234)); `Node *n` ([237](../../../ports/runtime/intro_original/bridge.c#L237)); `Node *n` ([239](../../../ports/runtime/intro_original/bridge.c#L239)); `int level` ([239](../../../ports/runtime/intro_original/bridge.c#L239))
- `port_boot_original_tick` ([241–246](../../../ports/runtime/intro_original/bridge.c#L241-L246)): `unsigned i` ([241](../../../ports/runtime/intro_original/bridge.c#L241))

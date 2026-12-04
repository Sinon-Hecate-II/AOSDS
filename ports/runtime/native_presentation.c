#include "native_data.h"
#include "native_presentation.h"
#include "native_battle_art.h"
#include "native_cpu_data.h"
#include <string.h>

#define PRESENTATION(type, name, dimensions) _Alignas(type) _Alignas(2) type name dimensions;
#include "presentation_layout.inc"
#undef PRESENTATION

#define PRESENTATION(type, name, dimensions) + sizeof(name)
enum { PRESENTATION_BYTES = 0
#include "presentation_layout.inc"
};
#undef PRESENTATION

/* The original cartridge tables are not native compiler inputs. Read the
 * verified first-run data before any Survival menus or battle code use them. */
static int port_native_survival_load(void)
{
    extern int gSurvivalModeBudgets[6];
    extern u16 gSurvivalMapsMode0[12], gSurvivalMapsMode1[12], gSurvivalMapsMode2[12];
    extern u16 gSurvivalMapsMode3[12], gSurvivalMapsMode4[12], gSurvivalMapsMode5[12];
    u16 *const lists[] = {gSurvivalMapsMode0, gSurvivalMapsMode1, gSurvivalMapsMode2,
                          gSurvivalMapsMode3, gSurvivalMapsMode4, gSurvivalMapsMode5};
    FILE *file = port_native_data_open("survival.bin");
    if (!file) return 0;
    u8 bytes[168];
    char magic[4];
    int ok = fread(magic, 1, sizeof(magic), file) == sizeof(magic) &&
             memcmp(magic, "AWV1", sizeof(magic)) == 0 &&
             fread(bytes, 1, sizeof(bytes), file) == sizeof(bytes) &&
             fgetc(file) == EOF && !ferror(file);
    fclose(file);
    if (!ok || port_native_checksum(bytes, sizeof(bytes)) != UINT64_C(0xa4686bd93f38ae1c)) {
        fprintf(stderr, "Native data: survival.bin invalid; prepare data from the verified ROM.\n");
        return 0;
    }
    const u8 *part = bytes;
    for (unsigned i = 0; i < 6; ++i, part += 4)
        gSurvivalModeBudgets[i] = (int)((u32)part[0] | (u32)part[1] << 8 | (u32)part[2] << 16 | (u32)part[3] << 24);
    for (unsigned mode = 0; mode < 6; ++mode)
        for (unsigned i = 0; i < 12; ++i, part += 2)
            lists[mode][i] = (u16)(part[0] | (u16)part[1] << 8);
    return 1;
}

int port_native_presentation_load(void)
{
    static int loaded;
    if (loaded) return 1;
    FILE *file = port_native_data_open("presentation.bin");
    if (!file) return 0;
    static u8 data[PRESENTATION_BYTES];
    char magic[4];
    int ok = fread(magic, 1, sizeof(magic), file) == sizeof(magic) &&
             memcmp(magic, "AWP2", sizeof(magic)) == 0 &&
             fread(data, 1, sizeof(data), file) == sizeof(data) &&
             fgetc(file) == EOF && !ferror(file);
    fclose(file);
    u64 checksum = port_native_checksum(data, sizeof(data));
    if (!ok || checksum != UINT64_C(0xfb337d8409aa77f8)) {
        fprintf(stderr, "Native data: presentation.bin invalid (format=%d, payload=%zu, checksum=%016llx, expected fb337d8409aa77f8).\n", ok, sizeof(data), (unsigned long long)checksum);
        return 0;
    }
    const u8 *part = data;
#define PRESENTATION(type, name, dimensions) memcpy(name, part, sizeof(name)); part += sizeof(name);
#include "presentation_layout.inc"
#undef PRESENTATION
    int port_native_day_load(void);
    int port_native_tilefx_load(void);
    int port_native_capture_load(void);
#define LOAD_STAGE(fn, label) do { if (!(fn)()) { fprintf(stderr, "Native data: failed %s.\n", label); return 0; } } while (0)
    LOAD_STAGE(port_native_bind_unit_terrain, "unit and terrain pointer binding");
    LOAD_STAGE(port_native_survival_load, "survival.bin");
    LOAD_STAGE(port_native_commanders_load, "commander_rules.bin");
    LOAD_STAGE(port_native_battle_art_load, "land, cutscene, factory, corner or field art");
    LOAD_STAGE(port_native_cpu_load, "cpu.bin");
    LOAD_STAGE(port_native_day_load, "day.bin");
    LOAD_STAGE(port_native_tilefx_load, "tilefx.bin");
    LOAD_STAGE(port_native_capture_load, "capture.bin");
#ifdef AWDS_RETAIL_AI_INTEGRATION
    int port_native_objectfx_load(void),port_native_blastfx_load(void),port_native_cargo_load(void);
    LOAD_STAGE(port_native_objectfx_load, "objectfx.bin");
    LOAD_STAGE(port_native_blastfx_load, "blastfx.bin");
    LOAD_STAGE(port_native_cargo_load, "cargo.bin");
#endif
#undef LOAD_STAGE
    loaded = 1;
    return loaded;
}

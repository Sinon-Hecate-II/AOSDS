#include "native_data.h"
#include "co_state.h"
#include "game/co_data.h"
#include <string.h>

CoRecord gCoTable[CO_COUNT];
s8 Ov000_gNoBoost[TERRAIN_ID_COUNT];
CoStatRow data_0216e03c;

#define CO_CALLBACK(name, address) extern void name();
#include "co_callback_layout.inc"
#undef CO_CALLBACK

static CoPowerFunc callback(u32 address)
{
    switch (address) {
    case 0: return NULL;
#define CO_CALLBACK(name, address) case address: return name;
#include "co_callback_layout.inc"
#undef CO_CALLBACK
    default: return port_co_unavailable;
    }
}

#define CO_DATA(section, address, size) _Alignas(4) static u8 data_##address[size];
#include "co_data_layout.inc"
#undef CO_DATA

static const struct { u32 address; void *bytes; size_t size; } targets[] = {
#define CO_DATA(section, address, size) {address, data_##address, size},
#include "co_data_layout.inc"
#undef CO_DATA
};

static const void *data_pointer(u32 address)
{
    if (address == 0x02350320) return Ov000_gNoBoost;
    if (address == 0x0216e03c) return &data_0216e03c;
    for (unsigned i = 0; i < ARRAY_COUNT(targets); ++i)
        if (targets[i].address == address) return targets[i].bytes;
    return NULL;
}

static void bind_power(CoPowerBlock *out, const PortDsCoPowerBlock *in)
{
    out->name = in->name;
    out->activate = callback(in->activate);
    memcpy(&out->skills1, &in->skills1,
           offsetof(PortDsCoPowerBlock, terrainFirepower) - offsetof(PortDsCoPowerBlock, skills1));
    out->terrainFirepower = data_pointer(in->terrainFirepower);
    out->highlightEffect = in->highlightEffect;
    out->highlightColor = in->highlightColor;
    memcpy(out->pad_32, in->pad_32, sizeof(out->pad_32));
    out->affectsUnit = (CoUnitFilterFunc)callback(in->affectsUnit);
    out->unitBonus = callback(in->unitBonus);
    out->calcBonus = callback(in->calcBonus);
    memcpy(out->sounds, in->sounds, sizeof(out->sounds));
    for (unsigned i = 0; i < MOVE_CHART_COUNT; ++i)
        out->movementCost[i] = data_pointer(in->movementCost[i]);
    for (unsigned i = 0; i < UNIT_CLASS_COUNT; ++i)
        out->statRows[i] = data_pointer(in->statRows[i]);
}

int port_native_commanders_load(void)
{
    static int loaded;
    if (loaded) return 1;
    FILE *file = port_native_data_open("commander_rules.bin");
    if (!file) return 0;
    static u8 bytes[22616];
    char magic[4];
    int ok = fread(magic, 1, sizeof(magic), file) == sizeof(magic) &&
             memcmp(magic, "AWD1", sizeof(magic)) == 0 &&
             fread(bytes, 1, sizeof(bytes), file) == sizeof(bytes) &&
             fgetc(file) == EOF && !ferror(file);
    fclose(file);
    u64 checksum = port_native_checksum(bytes, sizeof(bytes));
    if (!ok || checksum != UINT64_C(0xb5794241368ab2c7)) {
        fprintf(stderr, "Native data: commander_rules.bin invalid (format=%d, checksum=%016llx, expected b5794241368ab2c7).\n", ok, (unsigned long long)checksum);
        return 0;
    }

    size_t offset = CO_COUNT * sizeof(PortDsCoRecord);
    for (unsigned i = 0; i < ARRAY_COUNT(targets); ++i) {
        if (targets[i].size > sizeof(bytes) - offset) return 0;
        memcpy(targets[i].bytes, bytes + offset, targets[i].size);
        offset += targets[i].size;
    }
    if (offset != sizeof(bytes)) return 0;
    for (unsigned i = 0; i < CO_COUNT; ++i) {
        PortDsCoRecord in;
        memcpy(&in, bytes + i * sizeof(in), sizeof(in));
        CoRecord *out = &gCoTable[i];
        memcpy(out, &in, offsetof(PortDsCoRecord, nameGraphics));
        for (unsigned j = 0; j < ARRAY_COUNT(in.nameGraphics); ++j)
            out->nameGraphics[j] = data_pointer(in.nameGraphics[j]);
        for (unsigned j = 0; j < ARRAY_COUNT(in.tagPartners); ++j)
            out->tagPartners[j] = (CoTagPartner){in.tagPartners[j].co, in.tagPartners[j].stars,
                                                data_pointer(in.tagPartners[j].recordAddress)};
        memcpy(out->tagFirepower, in.tagFirepower, sizeof(out->tagFirepower));
        for (unsigned state = 0; state < POWER_STATE_COUNT; ++state)
            bind_power(&out->blocks[state], &in.blocks[state]);
    }
    loaded = 1;
    return 1;
}

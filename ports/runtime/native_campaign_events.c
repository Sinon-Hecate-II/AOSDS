#include "native_data.h"
#include "types.h"
#include "game/map_script.h"
#include <string.h>

enum RecordKind { MAP_SCRIPT, TRIGGER, COMMAND };
enum { EVENT_BYTES = 164296 };

#define MAPSCRIPT(name, address, count) MapScript name;
#define EVENTTRIGGER(name, address, count) EventTrigger name[count];
#define EVENTSCRIPTCOMMAND(name, address, count) EventScriptCommand name[count];
#define CALLBACK(result, name, address) result name(void);
#define TASK_TOKEN(name, address) static const u8 name;
#include "campaign_event_symbols.inc"
#undef MAPSCRIPT
#undef EVENTTRIGGER
#undef EVENTSCRIPTCOMMAND
#undef CALLBACK
#undef TASK_TOKEN

static const struct {
    u32 address;
    unsigned count;
    enum RecordKind kind;
    void *records;
} objects[] = {
#define MAPSCRIPT(name, address, count) {address, count, MAP_SCRIPT, &name},
#define EVENTTRIGGER(name, address, count) {address, count, TRIGGER, name},
#define EVENTSCRIPTCOMMAND(name, address, count) {address, count, COMMAND, name},
#define CALLBACK(result, name, address)
#define TASK_TOKEN(name, address)
#include "campaign_event_symbols.inc"
#undef MAPSCRIPT
#undef EVENTTRIGGER
#undef EVENTSCRIPTCOMMAND
#undef CALLBACK
#undef TASK_TOKEN
};

static const struct {
    u32 address;
    uintptr_t target;
} bindings[] = {
#define MAPSCRIPT(name, address, count)
#define EVENTTRIGGER(name, address, count)
#define EVENTSCRIPTCOMMAND(name, address, count)
#define CALLBACK(result, name, address) {address, (uintptr_t)name},
#define TASK_TOKEN(name, address) {address, (uintptr_t)&name},
#include "campaign_event_symbols.inc"
#undef MAPSCRIPT
#undef EVENTTRIGGER
#undef EVENTSCRIPTCOMMAND
#undef CALLBACK
#undef TASK_TOKEN
};

static unsigned disk_size(enum RecordKind kind)
{
    const unsigned widths[] = {28, 8, 16};
    return widths[kind];
}

static u16 word16(const u8 *p)
{
    return p[0] | (u16)p[1] << 8;
}

static u32 word32(const u8 *p)
{
    return word16(p) | (u32)word16(p + 2) << 16;
}

static void *find_object(u32 address, enum RecordKind kind)
{
    unsigned width = disk_size(kind);
    for (unsigned i = 0; i < ARRAY_COUNT(objects); ++i) {
        if (address < objects[i].address) break;
        u32 offset = address - objects[i].address;
        if (objects[i].kind != kind || offset >= objects[i].count * width || offset % width)
            continue;
        if (kind == TRIGGER) return (EventTrigger *)objects[i].records + offset / width;
        if (kind == COMMAND) return (EventScriptCommand *)objects[i].records + offset / width;
        return objects[i].records;
    }
    return NULL;
}

void *port_native_campaign_reference(u32 address, int script)
{
    return find_object(address, script ? MAP_SCRIPT : COMMAND);
}

static uintptr_t find_binding(u32 address)
{
    for (unsigned i = 0; i < ARRAY_COUNT(bindings); ++i)
        if (bindings[i].address == address) return bindings[i].target;
    return 0;
}

static int decode_map_script(MapScript *script, const u8 *bytes)
{
    const EventTrigger *lists[7];
    for (unsigned i = 0; i < ARRAY_COUNT(lists); ++i) {
        u32 address = word32(bytes + i * 4);
        lists[i] = find_object(address, TRIGGER);
        if (address && !lists[i]) return 0;
    }
    *script = (MapScript){lists[0], lists[1], lists[2], lists[3], lists[4], lists[5], lists[6]};
    return 1;
}

static int decode_trigger(EventTrigger *trigger, const u8 *bytes)
{
    trigger->kind = bytes[0];
    trigger->param = bytes[1];
    trigger->day = word16(bytes + 2);
    u32 address = word32(bytes + 4);
    if (trigger->kind >= EVENT_TRIGGER_TEST_TRUE && trigger->kind < EVENT_TRIGGER_NORMAL_MODE) {
        trigger->u.test = (BOOL (*)(void))find_binding(address);
        return trigger->u.test != NULL;
    }
    trigger->u.script = find_object(address, COMMAND);
    return !address || trigger->u.script != NULL;
}

static int decode_command(EventScriptCommand *command, const u8 *bytes)
{
    command->opcode = bytes[0];
    memcpy(command->pad_01, bytes + 1, sizeof(command->pad_01));
    u32 address = word32(bytes + 4);
    command->unk_08 = (s16)word16(bytes + 8);
    command->unk_0a = (s16)word16(bytes + 10);
    command->arg = word32(bytes + 12);
    if (command->opcode == EVENT_OP_JUMP_IF_TRUE) {
        command->arg = find_binding((u32)command->arg);
        if (!command->arg) return 0;
    }
    switch (command->opcode) {
    case EVENT_OP_CALL:
    case EVENT_OP_CALL_UNLESS_SKIPPING:
    case EVENT_OP_WAIT_TASK:
    case EVENT_OP_WAIT_TASK_SCREEN1:
        command->u.ptr = (const void *)find_binding(address);
        break;
    default:
        command->u.ptr = find_object(address, COMMAND);
        break;
    }
    return !address || command->u.ptr != NULL;
}

static int decode_events(const u8 *data)
{
    const u8 *record = data;
    for (unsigned i = 0; i < ARRAY_COUNT(objects); ++i) {
        enum RecordKind kind = objects[i].kind;
        for (unsigned j = 0; j < objects[i].count; ++j) {
            int ok;
            switch (kind) {
            case MAP_SCRIPT: ok = decode_map_script(objects[i].records, record); break;
            case TRIGGER: ok = decode_trigger((EventTrigger *)objects[i].records + j, record); break;
            default: ok = decode_command((EventScriptCommand *)objects[i].records + j, record); break;
            }
            if (!ok) return 0;
            record += disk_size(kind);
        }
    }
    return record == data + EVENT_BYTES;
}

int port_native_campaign_load(void)
{
    static int loaded;
    if (loaded) return 1;
    FILE *file = port_native_data_open("campaign_events.bin");
    if (!file) return 0;

    static u8 data[EVENT_BYTES];
    char magic[4];
    int ok = fread(magic, 1, sizeof(magic), file) == sizeof(magic) &&
             memcmp(magic, "AWC1", sizeof(magic)) == 0 &&
             fread(data, 1, sizeof(data), file) == sizeof(data) && fgetc(file) == EOF && !ferror(file);
    fclose(file);
    if (!ok) return 0;

    // Check the known AWRE event stream before resolving any script callbacks.
    if (port_native_checksum(data, sizeof(data)) != UINT64_C(0xe9c0e9e34c724cf4)) return 0;

    loaded = decode_events(data);
    return loaded;
}

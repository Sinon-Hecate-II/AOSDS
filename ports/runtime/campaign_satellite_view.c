/* Black Onyx presentation from Gfx_LoadBmap085 and the mode 2–5 task
 * scripts. Keep its upper-screen resources private to the scene. */
#include "campaign_satellite_view.h"
#include "campaign_satellite.h"
#include "game/math.h"
#include "host_files.h"
#include "native_audio.h"
#include "retail_ai/capture_host.h"
#include "retail_ai/sprite_transport.h"
#include "video.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef AWDS_NATIVE
extern u8 port_direct_data_0213b8ac[68];
#define satellite_frames port_direct_data_0213b8ac
#else
_Alignas(2) static const u8 satellite_frames[] = {
#include "data/main/data_0213b8ac.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern u8 port_direct_data_0213b8f0[1200];
#define effect_frames port_direct_data_0213b8f0
#else
_Alignas(2) static const u8 effect_frames[] = {
#include "data/main/data_0213b8f0.inc.c"
};
#endif
#ifdef AWDS_NATIVE
extern s8 port_direct_gEffectSceneShakeOffsets[8][2];
#define fall_shake port_direct_gEffectSceneShakeOffsets
#else
static const s8 fall_shake[][2] = {
#include "data/main/gEffectSceneShakeOffsets.inc.c"
};
#endif
static u8 obj[32768], obj_palette[1024];
static u8 sky_tiles[45056], sky_map[4096], sky_palette[512];

typedef enum SatelliteScene {
    SATELLITE_HIDDEN, SATELLITE_IDLE, SATELLITE_CHARGE,
    SATELLITE_MISSILE, SATELLITE_LASER, SATELLITE_FALL,
} SatelliteScene;

typedef struct SceneSprite {
    SpriteAnim anim;
    int x,y;
} SceneSprite;

static SceneSprite effects[12];
static SpriteAnim body, charge;
static SatelliteScene scene;
static unsigned age, final_hit, flash_age;
static int loaded, body_y;
static u32 cosmetic_rng;

enum {
    SATELLITE_X = 128,
    SATELLITE_Y = 60,
    BODY_BASE = 0x2070,
    EFFECT_BASE = 0x4170,
    MISSILE_IMPACT = 17, /* 192 to 60 at 8 pixels per frame */
    MISSILE_END = 80,
    LASER_END = 102,     /* 72 + 30 in data_021698a0 */
    FALL_WAIT = 120,
    FALL_SCROLL = 120,
    FALL_FLASH = 420,   /* 120 + 120 + 180 in data_02169ab0 */
    FALL_END = 661,     /* final flash and shake */
};

static int read_palette(const char *name, u8 *out, size_t size)
{
    const char *base = getenv("AWDS_FILES");
    if (!base) base = "extract/files";
    char path[1024];
    int n = snprintf(path,sizeof(path),"%s/bmap/%s",base,name);
    if (n < 0 || n >= (int)sizeof(path)) return 0;
    FILE *file = fopen(path,"rb");
    if (!file) return 0;
    int ok = fread(out,1,size,file) == size;
    fclose(file);
    return ok;
}

static int load_assets(void)
{
    if (loaded) return 1;
    u32 File_UnpackTo(void *, const char *);
    port_file_register(obj + 0xe00, 8192);
    port_file_register(obj + 0x2e00, 14144);
    port_file_register(sky_tiles, sizeof(sky_tiles));
    port_file_register(sky_map, sizeof(sky_map));
    if (File_UnpackTo(obj + 0xe00,"/bmap/085") != 8192 ||
        File_UnpackTo(obj + 0x2e00,"/bmap/087") != 14144 ||
        File_UnpackTo(sky_tiles,"/bmap/08e") != sizeof(sky_tiles) ||
        File_UnpackTo(sky_map,"/bmap/08f") != sizeof(sky_map) ||
        !read_palette("086",obj_palette+0x240,32) ||
        !read_palette("088",obj_palette+0x280,32) ||
        !read_palette("090",sky_palette,sizeof(sky_palette))) {
        port_task_fault("Black Onyx scene resources unavailable");
        return 0;
    }
    loaded = 1;
    return 1;
}

static void sprite_start(SpriteAnim *sprite, const void *file, int number, unsigned base)
{
    PortRetailAiSprite_Init(sprite,file,0,2);
    PortRetailAiSprite_SetAnimation(sprite,number);
    sprite->tileBase = base;
}

static void effect_start(int number, int x, int y)
{
    for (unsigned i = 0; i < sizeof(effects)/sizeof(effects[0]); ++i) {
        if (effects[i].anim.data) continue;
        sprite_start(&effects[i].anim,effect_frames,number,EFFECT_BASE);
        effects[i].x = x;
        effects[i].y = y;
        return;
    }
}

void port_satellite_view_reset(void)
{
    scene = SATELLITE_HIDDEN;
    age = flash_age = final_hit = 0;
    body_y = SATELLITE_Y;
    cosmetic_rng = 0x21b8f0;
    memset(&body,0,sizeof(body));
    memset(&charge,0,sizeof(charge));
    memset(effects,0,sizeof(effects));
}

void port_satellite_view_show(void)
{
    if (scene != SATELLITE_HIDDEN || !load_assets()) return;
    sprite_start(&body,satellite_frames,0,BODY_BASE);
    scene = SATELLITE_IDLE;
    age = 0;
}

void port_satellite_view_charge(void)
{
    port_satellite_view_show();
    if (scene != SATELLITE_IDLE) return;
    sprite_start(&charge,effect_frames,0,EFFECT_BASE);
    scene = SATELLITE_CHARGE;
    age = 0;
}

void port_satellite_view_shot(int destroyed)
{
    port_satellite_view_show();
    if (scene == SATELLITE_HIDDEN) return;
    scene = SATELLITE_MISSILE;
    age = 0;
    final_hit = destroyed;
    effect_start(4,SATELLITE_X,192);
}

void port_satellite_view_laser(void)
{
    port_satellite_view_show();
    if (scene == SATELLITE_HIDDEN) return;
    scene = SATELLITE_LASER;
    age = 0;
    effect_start(7,SATELLITE_X,SATELLITE_Y);
    effect_start(3,SATELLITE_X,SATELLITE_Y);
}

int port_satellite_view_busy(void)
{
    return scene == SATELLITE_MISSILE || scene == SATELLITE_LASER || scene == SATELLITE_FALL;
}

static int jitter(unsigned mask)
{
    cosmetic_rng = cosmetic_rng * 1664525 + 1013904223;
    return (int)((cosmetic_rng >> 16) & mask) - (int)(mask + 1) / 2;
}

void port_satellite_view_tick(void)
{
    if (scene == SATELLITE_HIDDEN) return;
    ++age;
    if (flash_age) --flash_age;
    PortRetailAiSprite_Advance(&body);
    for (unsigned i = 0; i < sizeof(effects)/sizeof(effects[0]); ++i) {
        SpriteAnim *sprite = &effects[i].anim;
        if (!sprite->data) continue;
        if (!PortRetailAiSprite_Advance(sprite) &&
            !(scene == SATELLITE_MISSILE && effects[i].y == 192 && age < MISSILE_IMPACT))
            sprite->data = NULL;
    }

    switch (scene) {
    case SATELLITE_CHARGE:
        if (age % 600 == 1) port_unit_audio_effect(180);
        if (!PortRetailAiSprite_Advance(&charge))
            sprite_start(&charge,effect_frames,0,EFFECT_BASE);
        break;
    case SATELLITE_MISSILE:
        if (age == MISSILE_IMPACT) {
            effect_start(5,SATELLITE_X,SATELLITE_Y);
            flash_age = 6;
            port_unit_audio_effect(172);
        }
        if (age == MISSILE_END) {
            scene = final_hit ? SATELLITE_FALL : SATELLITE_IDLE;
            age = 0;
            if (final_hit) {
                port_audio_music_fade(127,80,40);
                port_unit_audio_effect(182);
            }
        }
        break;
    case SATELLITE_LASER:
        if (age >= LASER_END) scene = SATELLITE_IDLE;
        break;
    case SATELLITE_FALL:
        if (age <= FALL_WAIT + FALL_SCROLL && age % 20 == 0 && body_y < 192) {
            int x = SATELLITE_X + jitter(63);
            int y = body_y + jitter(63);
            effect_start(5,x,y);
        }
        if (age >= FALL_WAIT && age <= FALL_WAIT + FALL_SCROLL) {
            unsigned scroll = age - FALL_WAIT;
            body_y = SATELLITE_Y + Math_Ease(1,0,192,scroll,FALL_SCROLL);
            if (scroll == 102) PortRetailAiSprite_SetAnimation(&body,1);
        }
        if (age >= FALL_END) {
            port_audio_music_fade(-1,127,40);
            port_satellite_view_reset();
        }
        break;
    case SATELLITE_IDLE:
        if (port_campaign_satellite_missiles_left() <= 2 && age % 8 == 0)
            effect_start(6,SATELLITE_X+jitter(31),SATELLITE_Y+jitter(31));
        break;
    default:
        break;
    }
}

static void brighten(u32 *pixels, unsigned strength)
{
    for (unsigned i = 0; i < 256*192; ++i) {
        u32 c = pixels[i];
        unsigned r = c>>16&255, g = c>>8&255, b = c&255;
        pixels[i] = 0xff000000 | ((r+(255-r)*strength/16)<<16) |
                    ((g+(255-g)*strength/16)<<8) | (b+(255-b)*strength/16);
    }
}

int port_satellite_view_draw(u32 *pixels)
{
    if (scene == SATELLITE_HIDDEN) return 0;
    if (port_text_bg(sky_tiles,sizeof(sky_tiles),sky_map,sizeof(sky_map),
                     sky_palette,sizeof(sky_palette),8,32,64,0,0,pixels)) return -1;
    int shake_x = 0, shake_y = 0;
    if (scene == SATELLITE_FALL && age < FALL_WAIT + FALL_SCROLL) {
        unsigned index = age % (sizeof(fall_shake)/sizeof(fall_shake[0])-1);
        shake_x = fall_shake[index][0];
        shake_y = fall_shake[index][1];
    }
    if (body_y < 192 &&
        PortCapture_RasterSceneSprite(pixels,&body,SATELLITE_X+shake_x,body_y+shake_y,obj,obj_palette)) return -1;
    if (scene == SATELLITE_CHARGE &&
        PortCapture_RasterSceneSprite(pixels,&charge,SATELLITE_X,body_y,obj,obj_palette)) return -1;
    for (unsigned i = 0; i < sizeof(effects)/sizeof(effects[0]); ++i) {
        const SceneSprite *sprite = &effects[i];
        if (!sprite->anim.data) continue;
        int y = sprite->y;
        if (scene == SATELLITE_MISSILE && y == 192) {
            if (age >= MISSILE_IMPACT) continue;
            y -= (int)age*8;
        }
        if (PortCapture_RasterSceneSprite(pixels,&sprite->anim,sprite->x,y,obj,obj_palette)) return -1;
    }
    if (flash_age) brighten(pixels,flash_age <= 2 ? flash_age*8 : (6-flash_age)*4);
    if (scene == SATELLITE_FALL && age >= FALL_FLASH) {
        unsigned elapsed = age - FALL_FLASH;
        unsigned strength = elapsed < 160 ? elapsed/10 : elapsed < 190 ? 16 : (240-elapsed)*16/50;
        brighten(pixels,strength);
    }
    return 1;
}

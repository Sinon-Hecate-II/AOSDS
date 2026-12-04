/* The two BIOS tables the ARM7's sound driver calls (GBATEK "BIOS Sound Functions"): GetPitchTable
 * (0x10000 x (2^(i/768) - 1) rounded, matching a dump in all 768 entries) and GetVolumeTable (the
 * ARM9's own copy, the BIOS's byte for byte). */
#include "snd7_internal.h"
#include "snd7_native.h"

#include <math.h>

static uint16_t pitch_table[768];
static int pitch_ready;

uint16_t khdays_snd7_pitch_table(int index)
{
    if (!pitch_ready) {
        for (int i = 0; i < 768; ++i) {
            pitch_table[i] = (uint16_t)floor(65536.0 * (pow(2.0, i / 768.0) - 1.0) + 0.5);
        }
        pitch_ready = 1;
    }
    return pitch_table[index];
}

uint16_t snd7_pitch_table(int index)
{
    return khdays_snd7_pitch_table(index);
}

/* AWDS SND_CalcChannelVolume uses this 724-byte ARM9 table; the ARM7
 * counterpart calls BIOS GetVolumeTable. Supply the original ARM9 copy
 * from the verified local ROM instead of approximating its entries. */
static const uint8_t *volume_table;
void snd7_set_volume_table(const uint8_t *table){volume_table=table;}
uint8_t snd7_volume_table(int index)
{
    if(!volume_table||index<0||index>=724)return 0;
    return volume_table[index];
}

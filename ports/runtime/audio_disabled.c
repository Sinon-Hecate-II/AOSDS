/* Optional host sink. Headless original-code checks leave it disconnected. */
#include "game/sound.h"
#include "game/song.h"
#include "native_audio.h"
BOOL gSoundReady = FALSE;
SoundHandle gMusicHandle, gSeHandle;
u16 gCurrentSong = SONG_NONE;
u16 gPendingSong = SONG_NONE;
static void (*audio_sink)(uint32_t, int);
void port_audio_set_sink(void (*sink)(uint32_t, int)) {
 audio_sink=sink;gSoundReady=sink!=0;
 gCurrentSong=gPendingSong=SONG_NONE;
}
BOOL NNS_SndArcPlayerStartSeq(SoundHandle *handle, int sequence) {
 if(!audio_sink || sequence<0)return FALSE;
 audio_sink((uint32_t)sequence,handle==&gMusicHandle);return TRUE;
}
void Sound_PlayOnHandle(SoundHandle *handle, u32 sound_id) {
 if(audio_sink)audio_sink(sound_id,handle==&gMusicHandle);
}

/* Reserved transport flag, stripped before resolving the SDAT file. */
void port_audio_loop(uint32_t id){if(audio_sink)audio_sink(id==0xffffffff?id:id|0x80000000u,0);}

void port_audio_sub(uint32_t id){if(audio_sink)audio_sink(id,2);}

void port_audio_sub_stop(uint32_t frames){if(audio_sink)audio_sink(frames,3);}

void port_audio_music_fade(int from,int to,unsigned frames){
 if(audio_sink)audio_sink(((uint32_t)(from<0?255:from)<<24)|((uint32_t)to<<16)|(frames&65535),4);
}

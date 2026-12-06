/* Small dynamically loaded SDL2 adapter. Game code never sees SDL types. */
#include "sdl_runtime.h"
#include "frame_pacing.h"
#include "game/keypad.h"
#include "../common/input_bindings.h"
#include "controller_input.h"
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "screen_layout.h"
#include "native_audio.h"
#include "driver_probe.h"
#include "driver_runtime.h"
static int use_driver;
#ifdef _WIN32
#include <windows.h>
static HMODULE library;
typedef FARPROC PortSdlSymbol;
#define OPEN() LoadLibraryA("SDL2.dll")
#define SYMBOL(name) GetProcAddress(library,name)
#define CLOSE() FreeLibrary(library)
#else
#include <dlfcn.h>
static void *library;
typedef void *PortSdlSymbol;
#define OPEN() dlopen("libSDL2-2.0.so.0",RTLD_NOW|RTLD_LOCAL)
#define SYMBOL(name) dlsym(library,name)
#define CLOSE() dlclose(library)
#endif
static int (*sdl_fn_Init)(uint32_t);
static void (*sdl_fn_Quit)(void);
static void (*sdl_fn_SetMainReady)(void);
static void (*sdl_fn_SetWindowTitle)(void *,const char *);
static const char *(*sdl_fn_GetError)(void);
static void *(*sdl_fn_CreateWindow)(const char *,int,int,int,int,uint32_t);
static void *(*sdl_fn_CreateRenderer)(void *,int,uint32_t);
static void *(*sdl_fn_CreateTexture)(void *,uint32_t,int,int,int);
static void (*sdl_fn_DestroyWindow)(void *),(*sdl_fn_DestroyRenderer)(void *),(*sdl_fn_DestroyTexture)(void *);
static int (*sdl_fn_PollEvent)(void *);
static const uint8_t *(*sdl_fn_GetKeyboardState)(int *);
static int (*sdl_fn_UpdateTexture)(void *,const void *,const void *,int);
static int (*sdl_fn_RenderCopy)(void *,void *,const void *,const void *);
static void (*sdl_fn_RenderPresent)(void *);
static int (*sdl_fn_RenderClear)(void *);
static void (*sdl_fn_Delay)(uint32_t);
static uint64_t (*sdl_fn_GetPerformanceCounter)(void),(*sdl_fn_GetPerformanceFrequency)(void);
static PortFramePacer frame_pacer;
static PortIntroClock intro_clock;
unsigned port_sdl_intro_steps(int music_backed){return port_intro_clock_steps(&intro_clock,sdl_fn_GetPerformanceCounter(),sdl_fn_GetPerformanceFrequency(),music_backed);}
static void *window,*renderer,*texture;
static int dual_screen=1, single_upper, intro_view, swap_allowed=1;
static InputBindings bindings;
static int pad_swap_held, pad_focused;
static void *(*sdl_fn_GetKeyboardFocus)(void);
static ScreenLayout screen_layout;
static ScreenRect screen_bounds;
static uint32_t upper_pixels[256*192],display_pixels[256*384];
int port_sdl_display_mode(int dual){if(library)return -1;dual_screen=dual!=0;return 0;}
int port_sdl_dual(void){return dual_screen;}
void port_sdl_intro_view(int active){
 if(!dual_screen && active && !intro_view)single_upper=0;
 intro_view=active!=0;
}
void port_sdl_set_swap_allowed(int allowed){
 swap_allowed=allowed!=0;
 if(!swap_allowed)single_upper=0;
}
static int can_swap_screen(void){return !dual_screen && !intro_view && swap_allowed;}
void port_sdl_show_bottom(void){single_upper=0;}
int port_sdl_showing_upper(void){return !dual_screen && (intro_view || single_upper);}
const uint32_t *port_sdl_visible_pixels(const uint32_t *bottom){return port_sdl_showing_upper()?upper_pixels:bottom;}
void port_sdl_upper(const uint32_t *pixels){memcpy(upper_pixels,pixels,sizeof(upper_pixels));}
int port_sdl_bottom_point(int *x,int *y){
 /* The upper screen has no digitizer. Intro clicks remain skip gestures. */
 return !(port_sdl_showing_upper() && !intro_view) && screen_layout_touch(screen_layout.bottom,x,y);
}
/* SDL2 ABI; keeping this adapter independent of SDL development headers. */
typedef struct AudioSpec {
 int frequency;uint16_t format;uint8_t channels,silence;
 uint16_t samples,padding;uint32_t size;
 void (*callback)(void *,uint8_t *,int);void *userdata;
} AudioSpec;
static int (*sdl_fn_InitSubSystem)(uint32_t);
static uint32_t (*sdl_fn_OpenAudioDevice)(const char *,int,const AudioSpec *,AudioSpec *,int);
static void (*sdl_fn_CloseAudioDevice)(uint32_t),(*sdl_fn_PauseAudioDevice)(uint32_t,int);
static void (*sdl_fn_LockAudioDevice)(uint32_t),(*sdl_fn_UnlockAudioDevice)(uint32_t);
static uint32_t audio_device;static unsigned audio_output,effect_output;static int muted,m_key;
static void driver_mix(void *unused,uint8_t *stream,int bytes){
 (void)unused;memset(stream,0,(size_t)bytes);
 awds_driver_runtime_mix((int16_t *)stream,(size_t)bytes/4);
 int effects=awds_driver_runtime_effect_active();
 for(int i=0;i+3<bytes;i+=4)if(((int16_t *)stream)[i/2]||((int16_t *)stream)[i/2+1]){++audio_output;if(effects)++effect_output;}
 if(muted)memset(stream,0,(size_t)bytes);
}
static void audio_play(uint32_t id,int kind){
 if(!audio_device)return;
 if(use_driver){sdl_fn_LockAudioDevice(audio_device);awds_driver_runtime_request(id,kind);sdl_fn_UnlockAudioDevice(audio_device);return;}
}
void port_sdl_music(uint32_t id){audio_play(id,1);}
uint16_t port_sdl_sound_channels(uint8_t levels[16]){uint16_t mask=0;memset(levels,0,16);if(use_driver&&audio_device){sdl_fn_LockAudioDevice(audio_device);mask=awds_driver_channels(levels);sdl_fn_UnlockAudioDevice(audio_device);}return mask;}
void port_sdl_effect(uint32_t id){audio_play(id,0);}
int port_sdl_using_driver(void){return use_driver;}
unsigned port_sdl_driver_missing(void){
 unsigned n=0;if(use_driver&&audio_device){sdl_fn_LockAudioDevice(audio_device);n=awds_driver_runtime_missing();sdl_fn_UnlockAudioDevice(audio_device);}return n;
}
static const char *audio_pack_path(void){
 const char *pack=getenv("AWDS_AUDIO_DRIVER_PACK");
 return pack&&*pack?pack:"build/native-audio-driver/awds.bin";
}
int port_sdl_check_sound_pack(void){
 const char *pack=audio_pack_path();
 if(!awds_driver_open(pack)){fprintf(stderr,"SDAT sound pack unavailable or damaged: %s. Prepare ROM assets again.\n",pack);return 0;}
 awds_driver_close();return 1;
}
unsigned port_sdl_effect_output(void){unsigned count=0;if(audio_device){sdl_fn_LockAudioDevice(audio_device);count=effect_output;sdl_fn_UnlockAudioDevice(audio_device);}return count;}
unsigned port_sdl_audio_output(void){
 unsigned count=0;if(audio_device){sdl_fn_LockAudioDevice(audio_device);count=audio_output;sdl_fn_UnlockAudioDevice(audio_device);}return count;
}
static PortPointerEvent pointer_events[128];
static unsigned pointer_read,pointer_count;
static int pointer_held;

static void queue_pointer(PortPointerPhase phase,int x,int y)
{
 if(phase!=PORT_POINTER_CANCEL && !port_sdl_bottom_point(&x,&y)){
  if(phase==PORT_POINTER_PRESS)return;
  phase=PORT_POINTER_CANCEL;
  pointer_held=0;
 }
 unsigned capacity=sizeof(pointer_events)/sizeof(*pointer_events);
 if(pointer_count==capacity){
  /* Preserve a release or cancel even under a flood of motion events. */
  if(phase==PORT_POINTER_DRAG)return;
  --pointer_count;
 }
 pointer_events[pointer_count++]=(PortPointerEvent){phase,x,y};
 if(phase==PORT_POINTER_PRESS)pointer_held=1;
}
int port_sdl_request_screen_swap(void)
{
 if(!can_swap_screen())return 0;
 /* Drop queued gestures and cancel any gesture already delivered to the game. */
 pointer_count=pointer_read=0;
 queue_pointer(PORT_POINTER_CANCEL,0,0);
 pointer_held=0;
 single_upper=!single_upper;
 return 1;
}
static int (*sdl_fn_SetHint)(const char *,const char *);
static int (*sdl_fn_RenderSetLogicalSize)(void *,int,int);
static const char *failure="SDL2 runtime is unavailable";
#define LOAD(name, symbol_name) do { \
  void (*symbol)(void); \
  _Static_assert(sizeof(symbol)==sizeof(name),"SDL function pointer ABI"); \
  /* memcpy avoids ISO C function/object pointer aliasing. */ \
  { PortSdlSymbol raw=SYMBOL(symbol_name); memcpy(&symbol,&raw,sizeof(symbol)); } \
  memcpy(&name,&symbol,sizeof(name)); if(!name) { failure="SDL2 symbol missing: " #name; goto fail; } \
} while(0)
const char *port_sdl_error(void) { return failure; }
void port_sdl_close(void) {
 controller_close();pad_swap_held=pad_focused=0;
 port_audio_set_sink(NULL);
 if(audio_device){sdl_fn_CloseAudioDevice(audio_device);audio_device=0;}
 if(use_driver){fprintf(stderr,"SDAT audio: %u requests, %u unresolved\n",awds_driver_runtime_requests(),awds_driver_runtime_missing());awds_driver_runtime_close();use_driver=0;}
 audio_output=effect_output=0;muted=m_key=0;intro_clock=(PortIntroClock){0};
 single_upper=intro_view=0;swap_allowed=1;pointer_held=0;pointer_read=pointer_count=0;
 if(texture && sdl_fn_DestroyTexture) sdl_fn_DestroyTexture(texture);
 if(renderer && sdl_fn_DestroyRenderer) sdl_fn_DestroyRenderer(renderer);
 if(window && sdl_fn_DestroyWindow) sdl_fn_DestroyWindow(window);
 texture=renderer=window=NULL;
 if(library) { if(sdl_fn_Quit) sdl_fn_Quit(); CLOSE(); library=0; }
}
int port_sdl_open(const char *title) {
 single_upper=intro_view=0;swap_allowed=1;pad_swap_held=pad_focused=0;
 bindings=input_defaults();input_parse(getenv(AWDS_INPUT_ENV),&bindings);
 screen_layout=screen_layout_preset(0);
 if(dual_screen)screen_layout_parse(getenv(SCREEN_LAYOUT_ENV),&screen_layout);
 screen_bounds=dual_screen?screen_layout_bounds(screen_layout):screen_layout.bottom;
 screen_layout.top.x-=screen_bounds.x;
 screen_layout.top.y-=screen_bounds.y;
 screen_layout.bottom.x-=screen_bounds.x;
 screen_layout.bottom.y-=screen_bounds.y;
 library=OPEN(); if(!library) return -1;
 LOAD(sdl_fn_SetHint,"SDL_SetHint");
 LOAD(sdl_fn_RenderSetLogicalSize,"SDL_RenderSetLogicalSize");
 LOAD(sdl_fn_RenderClear,"SDL_RenderClear");
 LOAD(sdl_fn_Init, "SDL_Init");LOAD(sdl_fn_Quit, "SDL_Quit");LOAD(sdl_fn_SetMainReady, "SDL_SetMainReady");LOAD(sdl_fn_SetWindowTitle, "SDL_SetWindowTitle");LOAD(sdl_fn_GetError, "SDL_GetError");LOAD(sdl_fn_CreateWindow, "SDL_CreateWindow");LOAD(sdl_fn_CreateRenderer, "SDL_CreateRenderer");LOAD(sdl_fn_CreateTexture, "SDL_CreateTexture");
 LOAD(sdl_fn_DestroyWindow, "SDL_DestroyWindow");LOAD(sdl_fn_DestroyRenderer, "SDL_DestroyRenderer");LOAD(sdl_fn_DestroyTexture, "SDL_DestroyTexture");LOAD(sdl_fn_PollEvent, "SDL_PollEvent");
 LOAD(sdl_fn_GetKeyboardFocus,"SDL_GetKeyboardFocus");
 LOAD(sdl_fn_GetKeyboardState, "SDL_GetKeyboardState");LOAD(sdl_fn_UpdateTexture, "SDL_UpdateTexture");LOAD(sdl_fn_RenderCopy, "SDL_RenderCopy");LOAD(sdl_fn_RenderPresent, "SDL_RenderPresent");LOAD(sdl_fn_Delay, "SDL_Delay");
 LOAD(sdl_fn_GetPerformanceCounter,"SDL_GetPerformanceCounter");LOAD(sdl_fn_GetPerformanceFrequency,"SDL_GetPerformanceFrequency");
 LOAD(sdl_fn_InitSubSystem,"SDL_InitSubSystem");LOAD(sdl_fn_OpenAudioDevice,"SDL_OpenAudioDevice");
 LOAD(sdl_fn_CloseAudioDevice,"SDL_CloseAudioDevice");LOAD(sdl_fn_PauseAudioDevice,"SDL_PauseAudioDevice");
 LOAD(sdl_fn_LockAudioDevice,"SDL_LockAudioDevice");LOAD(sdl_fn_UnlockAudioDevice,"SDL_UnlockAudioDevice");
 sdl_fn_SetMainReady(); /* Required by SDL2 on Windows when SDL_main is bypassed. */
 if(sdl_fn_Init(0x20)) goto sdl_fail;
 if(bindings.controller_enabled && !controller_open(0))fprintf(stderr,"SDL2 controller input unavailable; keyboard remains enabled.\n");
 int scale=dual_screen?2:3;
 if(screen_bounds.w>512 || screen_bounds.h>400)scale=1;
 window=sdl_fn_CreateWindow(title,0x1fff0000,0x1fff0000,
                            screen_bounds.w*scale,screen_bounds.h*scale,4|32);
 if(!window) goto sdl_fail;
 renderer=sdl_fn_CreateRenderer(window,-1,1); if(!renderer) goto sdl_fail;
 if(sdl_fn_RenderSetLogicalSize(renderer,screen_bounds.w,screen_bounds.h))goto sdl_fail;
 sdl_fn_SetHint("SDL_RENDER_SCALE_QUALITY","0");
 texture=sdl_fn_CreateTexture(renderer,0x16362004,1,256,dual_screen?384:192); if(!texture) goto sdl_fail;
 {AudioSpec wanted={AWDS_DRIVER_RATE,0x8010,2,0,1024,0,0,driver_mix,NULL};
  {
   const char *pack=audio_pack_path();
   if(awds_driver_runtime_open(pack)){use_driver=1;fprintf(stderr,"SDAT audio enabled (%zu owned bytes)\n",awds_driver_memory());}
   else {fprintf(stderr,"SDAT sound pack unavailable or damaged: %s. Prepare ROM assets again. Audio disabled.\n",pack);goto audio_done;}
  }
  if(!sdl_fn_InitSubSystem(0x10))audio_device=sdl_fn_OpenAudioDevice(NULL,0,&wanted,NULL,0);
  if(audio_device){port_audio_set_sink(audio_play);sdl_fn_PauseAudioDevice(audio_device,0);}
  else fprintf(stderr,"Audio device unavailable: %s\n",sdl_fn_GetError());
 audio_done:;
 }
 port_frame_pacer_start(&frame_pacer,sdl_fn_GetPerformanceCounter(),sdl_fn_GetPerformanceFrequency());
 return 0;
sdl_fail:
 /* SDL's error storage ends at sdl_fn_Quit; retain a stable explanation. */
 failure="SDL2 video initialization or resource creation failed";
fail: port_sdl_close(); return -1;
}
void port_sdl_title(const char *title) { if(window) sdl_fn_SetWindowTitle(window,title); }
int port_sdl_poll(uint16_t *buttons) {
 union { uint64_t align[8]; uint32_t type;
  struct {uint32_t type,timestamp,window_id,which;uint8_t button,state,clicks,pad;int32_t x,y;} mouse;
  struct {uint32_t type,timestamp,window_id,which,state;int32_t x,y;} motion;
  struct {uint32_t type,timestamp,window_id;uint8_t event;} window;
  struct {uint32_t type,timestamp,window_id;uint8_t state,repeat,pad2,pad3;int32_t scancode;} key;
 } event;
 const uint8_t *keys;
 int swapped=0;
 pointer_read=pointer_count=0;
 while(sdl_fn_PollEvent(&event)){
  if(event.type==0x100)return 0;
  /* SDL_KEYDOWN: configured host-only swap, ignoring repeats and dual mode. */
  if(event.type==0x300 && event.key.scancode==bindings.key[INPUT_SWAP] && !event.key.repeat)
   swapped|=port_sdl_request_screen_swap();
  if(event.type==0x401 && event.mouse.button==1)
   queue_pointer(PORT_POINTER_PRESS,event.mouse.x,event.mouse.y);
  if(event.type==0x400 && pointer_held)
   queue_pointer(PORT_POINTER_DRAG,event.motion.x,event.motion.y);
  if(event.type==0x402 && event.mouse.button==1 && pointer_held){
   queue_pointer(PORT_POINTER_RELEASE,event.mouse.x,event.mouse.y);
   pointer_held=0;
  }
  if(event.type==0x200 && event.window.event==13 && pointer_held){
   queue_pointer(PORT_POINTER_CANCEL,0,0);
   pointer_held=0;
  }
 }
 int key_count=0;
 keys=sdl_fn_GetKeyboardState(&key_count);
 if(input_key_down(keys,key_count,41))return 0;
 int mute=input_key_down(keys,key_count,16);
 if(audio_device && mute && !m_key){sdl_fn_LockAudioDevice(audio_device);muted=!muted;sdl_fn_UnlockAudioDevice(audio_device);}m_key=mute;
 uint32_t pad=controller_poll();
 int focused=sdl_fn_GetKeyboardFocus()==window;
 int pad_swap=input_pad_action(&bindings,pad,INPUT_SWAP);
 if(focused && pad_focused && pad_swap && !pad_swap_held && !swapped)
  port_sdl_request_screen_swap();
 pad_swap_held=pad_swap;pad_focused=focused;
 *buttons=input_ds_bits(&bindings,keys,key_count,focused?pad:0);
 return 1;
}
int port_sdl_take_pointer(PortPointerEvent *event)
{
 if(pointer_read==pointer_count)return 0;
 *event=pointer_events[pointer_read++];
 return 1;
}
int port_sdl_present(const uint32_t *pixels) {
 if(dual_screen){memcpy(display_pixels,upper_pixels,sizeof(upper_pixels));memcpy(display_pixels+256*192,pixels,sizeof(upper_pixels));pixels=display_pixels;}
 else pixels=port_sdl_visible_pixels(pixels);
 if(sdl_fn_UpdateTexture(texture,NULL,pixels,256*4) || sdl_fn_RenderClear(renderer))return -1;
 ScreenRect top_source={0,0,256,192},bottom_source={0,dual_screen?192:0,256,192};
 if(dual_screen && sdl_fn_RenderCopy(renderer,texture,&top_source,&screen_layout.top))return -1;
 if(sdl_fn_RenderCopy(renderer,texture,&bottom_source,&screen_layout.bottom))return -1;
 sdl_fn_RenderPresent(renderer);
 {uint32_t wait=port_frame_pacer_wait(&frame_pacer,sdl_fn_GetPerformanceCounter());if(wait)sdl_fn_Delay(wait);}
 return 0;
}

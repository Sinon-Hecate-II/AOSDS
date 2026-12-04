/* Shared optional SDL2 GameController adapter, no SDL headers or link dependency. */
#include "controller_input.h"
#include "../common/input_bindings.h"
#ifdef _WIN32
#include <windows.h>
static HMODULE lib;
typedef FARPROC Symbol;
#define OPEN() LoadLibraryA("SDL2.dll")
#define SYM(s) GetProcAddress(lib,s)
#define CLOSE() FreeLibrary(lib)
#else
#include <dlfcn.h>
static void *lib;
typedef void *Symbol;
#define OPEN() dlopen("libSDL2-2.0.so.0",RTLD_NOW|RTLD_LOCAL)
#define SYM(s) dlsym(lib,s)
#define CLOSE() dlclose(lib)
#endif
static int (*init_sub)(uint32_t),(*num_joysticks)(void),(*is_controller)(int),(*attached)(void *);
static int (*hint)(const char *,const char *),(*event_state)(int),(*joy_event_state)(int);
static void (*quit_sub)(uint32_t),(*update)(void),(*close_pad)(void *),(*main_ready)(void),(*pump)(void);
static void *(*open_pad)(int);
static uint8_t (*button)(void *,int);
static int16_t (*axis)(void *,int);
static const char *(*name)(void *);
static void *pad;
static int initialized, launcher_mode, ready, count;
static uint32_t last;
#define LOAD(f,s) do { Symbol raw=SYM(s); _Static_assert(sizeof(raw)==sizeof(f),"SDL ABI"); memcpy(&f,&raw,sizeof(f)); if(!f)goto fail; } while(0)
int controller_open(int launcher){
 if(lib)return initialized;
 lib=OPEN();if(!lib)return 0;
 LOAD(init_sub,"SDL_InitSubSystem");LOAD(quit_sub,"SDL_QuitSubSystem");
 LOAD(main_ready,"SDL_SetMainReady");LOAD(hint,"SDL_SetHint");
 LOAD(num_joysticks,"SDL_NumJoysticks");LOAD(is_controller,"SDL_IsGameController");
 LOAD(open_pad,"SDL_GameControllerOpen");LOAD(close_pad,"SDL_GameControllerClose");
 LOAD(attached,"SDL_GameControllerGetAttached");LOAD(name,"SDL_GameControllerName");
 LOAD(button,"SDL_GameControllerGetButton");LOAD(axis,"SDL_GameControllerGetAxis");
 LOAD(update,"SDL_GameControllerUpdate");LOAD(event_state,"SDL_GameControllerEventState");
 LOAD(joy_event_state,"SDL_JoystickEventState");LOAD(pump,"SDL_PumpEvents");
 main_ready();launcher_mode=launcher!=0;
 if(launcher_mode)hint("SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS","1");
 if(init_sub(0x2000))goto fail; /* SDL_INIT_GAMECONTROLLER includes joystick. */
 initialized=1;
 /* Poll state explicitly; do not queue controller motion events indefinitely. */
 event_state(0);joy_event_state(0);
 return 1;
fail: controller_close();return 0;
}
void controller_close(void){
 if(pad){close_pad(pad);pad=NULL;}
 if(initialized)quit_sub(0x2000);
 if(lib){CLOSE();lib=NULL;}
 initialized=ready=count=0;last=0;
}
uint32_t controller_poll(void){
 if(!initialized)return 0;
 if(launcher_mode)pump();
 update();
 if(pad && !attached(pad)){close_pad(pad);pad=NULL;last=0;ready=0;}
 count=num_joysticks();if(count<0)count=0;
 if(!pad)for(int i=0;i<count;i++)if(is_controller(i) && (pad=open_pad(i))){ready=0;last=0;break;}
 if(!pad)return 0;
 uint32_t state=0;
 for(int i=0;i<21;i++)if(i!=5 && button(pad,i))state|=UINT32_C(1)<<i;
 for(int i=0;i<6;i++)state|=input_axis_bits(last,i,axis(pad,i));
 last=state;
 /* Require neutral after a new device appears; no accidental confirm on plug-in. */
 if(!ready){if(!state)ready=1;return 0;}
 return state;
}
const char *controller_name(void){return pad?name(pad):NULL;}
int controller_count(void){return count;}

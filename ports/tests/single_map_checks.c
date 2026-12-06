/* Native map selector regression: real frontend, loaded retail catalogue/art.
 * Disposable profile; no gameplay or save-writing fixtures are required. */
#include "frontend.h"
#include "task_runtime.h"
#include "event_state.h"
#include "host_input.h"
#include "native_map_data.h"
#include "game/keypad.h"
#include <stdio.h>
#include <string.h>

static PortTaskRuntime runtime;
static u32 lower[256*192+2],upper[256*192],dual_upper[256*192];
#define CHECK(c) do{if(!(c)){fprintf(stderr,"Single map check line %d: %s\n",__LINE__,#c);return 1;}}while(0)

static void tap(u16 key)
{
 port_front_input(0);port_front_input(key);port_front_input(0);
}
static u32 pixel(unsigned x,unsigned y)
{
 return lower[1+y*256+x];
}

/* Neither rows, cursor corners nor the scrollbar may overwrite the original
 * red/blue strips. The compact property panel uses the same retail colours. */
static int check_frames(void)
{
 u32 red=pixel(20,81),blue=pixel(20,182);
 CHECK(red!=blue);
 for(unsigned x=6;x<=98;++x){
  CHECK(pixel(x,81)==red);
  CHECK(pixel(x,182)==blue);
 }
 for(unsigned x=200;x<=247;++x){
  CHECK(pixel(x,4)==red);
  CHECK(pixel(x,58)==blue);
 }
 return 0;
}

static int draw(void)
{
 lower[0]=0x13579bdf;lower[256*192+1]=0x2468ace0;
 CHECK(!port_front_draw(lower+1));
 CHECK(lower[0]==0x13579bdf && lower[256*192+1]==0x2468ace0);
 return 0;
}
static int tick(unsigned n)
{
 for(unsigned i=0;i<n;++i)CHECK(!draw());
 return 0;
}
static int open_maps(int ds)
{
 port_front_dual(0);port_front_intro_enable(0);port_front_setup_enable(1);
 port_input_init();CHECK(!port_front_init());
 tap(PAD_BUTTON_A);CHECK(!tick(96));
 tap(PAD_KEY_DOWN);tap(PAD_KEY_DOWN);tap(PAD_BUTTON_A);CHECK(!tick(20));
 tap(PAD_BUTTON_A);CHECK(!tick(20));
 if(ds)tap(PAD_KEY_DOWN);
 tap(PAD_BUTTON_A);CHECK(!tick(20));
 CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_map_id()==1);
 return 0;
}
static int pointer(PortPointerPhase phase,int x,int y)
{
 return port_front_pointer(&(PortPointerEvent){phase,x,y});
}

int main(void)
{
 port_task_init(&runtime);port_event_prepare();
 CHECK(!open_maps(0));
 /* The upper buffer remains available for diagnostics and dual display,
  * but the combined single-screen selector locks host swapping. */
 CHECK(!port_front_screen_swap_allowed());
 CHECK(!port_front_draw_top(upper));port_front_dual(1);
 CHECK(port_front_screen_swap_allowed());
 CHECK(!port_front_draw_top(dual_upper));
 CHECK(!memcmp(upper,dual_upper,sizeof(upper)));port_front_dual(0);
 /* All maps in all categories render in list order, wrapping independently. */
 unsigned seen=0;
 for(unsigned category=2;category<=7;++category){
  unsigned first=seen;
  while(seen<PORT_VERSUS_CATALOG_COUNT && port_versus_catalog[seen].category==category){
   CHECK(port_front_map_id()==port_versus_catalog[seen].id);
   CHECK(!draw());CHECK(!check_frames());tap(PAD_KEY_DOWN);++seen;
  }
  CHECK(seen>first && port_front_map_id()==port_versus_catalog[first].id);
  tap(PAD_BUTTON_R);
 }
 CHECK(seen==PORT_VERSUS_CATALOG_COUNT && port_front_map_id()==1);
 /* Scroll one row past the five-row window. The first visible row becomes
  * Crater Isle; returning to the first row via touch selects, not confirms. */
 CHECK(!draw());
 CHECK(pixel(95,84)==pixel(20,81));
 CHECK(pixel(95,178)!=pixel(20,81));
 for(unsigned i=0;i<5;++i)tap(PAD_KEY_DOWN);
 CHECK(port_front_map_id()==port_versus_catalog[5].id);
 CHECK(!pointer(PORT_POINTER_PRESS,25,94));
 CHECK(!pointer(PORT_POINTER_RELEASE,25,94));
 CHECK(port_front_map_id()==2 && port_front_screen()==PORT_FRONT_MAPS);
 CHECK(!port_front_click(96,56));
 CHECK(port_front_map_id()!=2);CHECK(!port_front_click(8,56));
 CHECK(port_front_map_id()==2); /* category restores selection */
 /* Drag the scrollbar from the middle of its thumb to the bottom and back. */
 CHECK(!pointer(PORT_POINTER_PRESS,97,92));
 CHECK(!pointer(PORT_POINTER_DRAG,97,240));
 CHECK(!pointer(PORT_POINTER_RELEASE,97,240));
 CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_map_id()>5);
 CHECK(!draw());CHECK(!check_frames());
 CHECK(pixel(95,178)==pixel(20,81));
 CHECK(pixel(95,84)!=pixel(20,81));
 CHECK(!pointer(PORT_POINTER_PRESS,97,175));
 CHECK(!pointer(PORT_POINTER_DRAG,97,-30));
 CHECK(!pointer(PORT_POINTER_RELEASE,97,-30));
 CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_map_id()==2);
 CHECK(!draw());CHECK(!check_frames());
 CHECK(pixel(95,84)==pixel(20,81));
 /* Drag across rows: must not confirm. A separate tap confirms. */
 CHECK(!pointer(PORT_POINTER_PRESS,20,104));
 CHECK(!pointer(PORT_POINTER_DRAG,20,124));
 CHECK(!pointer(PORT_POINTER_RELEASE,20,124));
 CHECK(port_front_map_id()==3 && port_front_screen()==PORT_FRONT_MAPS);
 CHECK(!pointer(PORT_POINTER_PRESS,20,124));
 CHECK(!pointer(PORT_POINTER_CANCEL,20,124));
 CHECK(port_front_screen()==PORT_FRONT_MAPS);
 CHECK(!pointer(PORT_POINTER_PRESS,20,124));
 CHECK(!pointer(PORT_POINTER_RELEASE,20,124));
 CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
 CHECK(port_front_screen_swap_allowed());
 tap(PAD_BUTTON_B);CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_map_id()==3);
 CHECK(!port_front_click(240,176));CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);
 port_front_close();
 /* DS map setup preserves the first-map/second-map handoff. This is not a
  * claim that single-screen two-front gameplay is supported. */
 CHECK(!open_maps(1));CHECK(port_front_two_maps());
 tap(PAD_BUTTON_A);CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_first_map()==1);
 tap(PAD_KEY_DOWN);CHECK(port_front_map_id()==2);
 tap(PAD_BUTTON_B);CHECK(port_front_first_map()==0 && port_front_map_id()==1);
 port_front_close();CHECK(!runtime.failed);port_task_destroy_all(&runtime);
 printf("PASS: %u Versus map renders; category/row wrap, scrolling, pointer, confirmation/back, swap policy and DS first-map selection\n",seen);
 return 0;
}

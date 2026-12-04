/* The preview and normal startup use the same complete ten-scene runner. */
#include "boot_sequence.h"
static int intro_preview(int smoke){
 uint16_t keys=0,previous=0;unsigned frame=0;uint32_t song=UINT32_MAX;int status=1;
 if(port_sdl_open("Advanced Orbital Strike DS | Original intro preview"))return 1;
 if(port_boot_sequence_begin())goto finish;
 port_sdl_intro_view(1);
 while(port_sdl_poll(&keys)){
  PortPointerEvent pointer;
  unsigned click=0;
  uint32_t wanted;
  while(port_sdl_take_pointer(&pointer))if(pointer.phase==PORT_POINTER_PRESS)click=1;
  if(smoke)keys=0;
  port_boot_sequence_input((keys&~previous)&(PAD_BUTTON_A|PAD_BUTTON_START),(unsigned)click);previous=keys;
  wanted=port_boot_sequence_music();if(wanted!=song){port_sdl_music(wanted);song=wanted;}
  unsigned steps=port_sdl_intro_steps(wanted==41);
  while(steps-- && port_boot_sequence_active())if(port_boot_sequence_step())goto finish;
  if(port_boot_sequence_draw(upper_pixels,1) || port_boot_sequence_draw(pixels,0))goto finish;
  port_sdl_upper(upper_pixels);
  if(port_sdl_present(pixels))goto finish;
  if(smoke && frame%120==0){char path[96];snprintf(path,sizeof(path),"build/native/intro-live-%02u-%04u.ppm",port_boot_sequence_scene(),frame);dump_frame(path);}
  if(!port_boot_sequence_active())break;
  if(++frame>4000)goto finish;
 }
 status=0;
 if(smoke && port_boot_sequence_active()){status=1;goto finish;}
 printf("%s: ten-scene original startup sequence, %u frames\n",smoke?"PASS":"Preview ended",frame);
finish:
 if(status)fprintf(stderr,"Intro preview failed at scene %u frame %u: %s\n",port_boot_sequence_scene(),frame,port_boot_sequence_error());
 port_boot_sequence_close();port_sdl_close();return status;
}

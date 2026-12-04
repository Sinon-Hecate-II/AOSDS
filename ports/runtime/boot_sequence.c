#include "boot_sequence.h"
#include "boot_logos.h"
#include "boot_picture_scene.h"
#include "boot_quad_scene.h"
#include "boot_original.h"
#include "boot_display.h"
#include "unit_audio.h"
#include <string.h>
static unsigned mode,white_frames;
static int active,skipped;
static uint32_t top_pixels[256*192],bottom_pixels[256*192];
static const char *failure;
void port_boot_sequence_close(void){port_boot_logos_close();port_boot_picture_close();port_boot_quad_close();port_boot_original_close();active=skipped=0;mode=white_frames=0;failure=NULL;}
int port_boot_sequence_begin(void){port_boot_sequence_close();if(port_boot_logos_begin()){failure="Missing startup logo assets";return -1;}if(port_boot_picture_begin()){failure="Missing startup picture assets";return -1;}if(port_boot_quad_begin()){failure="Missing startup quad assets";return -1;}if(port_boot_original_begin())return -1;active=1;return port_boot_display_draw(0,top_pixels,bottom_pixels);}
int port_boot_sequence_skipped(void){return skipped;}
int port_boot_sequence_active(void){return active;}
unsigned port_boot_sequence_scene(void){return mode==0?port_boot_logos_scene():mode==1?3:mode==2?4:mode==3?port_boot_original_scene():11;}
uint32_t port_boot_sequence_music(void){return active && mode>=1 && (mode<=3 || (mode==4 && !skipped))?41:UINT32_MAX;}
const char *port_boot_sequence_error(void){return failure?failure:port_boot_original_error();}
static void exit_white(void){unsigned i;for(i=0;i<256*192;++i)top_pixels[i]=bottom_pixels[i]=0xffffffff;}
void port_boot_sequence_input(unsigned confirm,unsigned touch){int skip_result=0;if(!active || mode==4)return;if(!mode)skip_result=port_boot_logos_skip(confirm,touch);else if(mode==1)skip_result=port_boot_picture_skip(confirm,touch);else if(mode==2)skip_result=port_boot_quad_skip(confirm,touch);else skip_result=confirm || touch;if(skip_result){skipped=1;
 port_unit_audio_effect(0x10006);mode=4;white_frames=0;}}
int port_boot_sequence_step(void){
 if(!active)return 0;
 if(mode==4){exit_white();if(++white_frames==2)active=0;return 0;}
 if(mode==3){int result=port_boot_original_tick();if(result<0)return -1;if(result==1){mode=4;white_frames=1;exit_white();return 0;}if(port_boot_original_draw(top_pixels) || port_boot_picture_draw(bottom_pixels,1))return -1;return 0;}
 if(port_boot_display_draw(mode,top_pixels,bottom_pixels))return -1;
 if(mode==0){port_boot_logos_tick();if(port_boot_logos_scene()==3){mode=1;}}
 else if(mode==1){port_boot_picture_tick();if(!port_boot_picture_active()){mode=2;}}
 else {port_boot_quad_tick();if(!port_boot_quad_active()){mode=3;}}
 return 0;
}
int port_boot_sequence_draw(uint32_t *out,int top){if(!out)return -1;memcpy(out,top?top_pixels:bottom_pixels,sizeof(top_pixels));return 0;}

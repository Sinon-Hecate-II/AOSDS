#include "boot_display.h"
#include "boot_logos.h"
#include "boot_picture_scene.h"
#include "boot_quad_scene.h"
int port_boot_display_draw(unsigned stage,uint32_t *top,uint32_t *bottom){
 if(!top || !bottom)return -1;
 switch(stage){
  case 0:return port_boot_logos_draw(top,0) || port_boot_logos_draw(bottom,1)?-1:0;
  case 1:return port_boot_picture_draw(top,0) || port_boot_picture_draw(bottom,1)?-1:0;
  case 2:return port_boot_quad_draw(top) || port_boot_picture_draw(bottom,1)?-1:0;
  default:return -1;
 }
}

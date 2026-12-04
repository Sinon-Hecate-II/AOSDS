#include "boot_original.h"
static int boot_original_checks(void){
 static u32 image[256*192],again[256*192];unsigned steps,previous=5,seen=0,seed=gRngState;
 CHECK(!port_boot_original_matrix_checks());
 CHECK(!port_boot_original_begin());
 for(steps=0;steps<3000;++steps){int result=port_boot_original_tick();unsigned scene=port_boot_original_scene(),frame=port_boot_original_frame();
  if(result<0){fprintf(stderr,"Original intro scene %u frame %u: %s\n",scene,frame,port_boot_original_error());return 1;}
  CHECK(scene>=5 && scene<=10 && scene>=previous && scene<=previous+1);previous=scene;seen|=1u<<(scene-5);
  CHECK(!port_boot_original_draw(image) && !port_boot_original_draw(again) && !memcmp(image,again,sizeof(image)));
  if(frame==0 || frame==50 || frame==100 || frame==200 || frame==330 || frame==407){char path[128];memcpy(pixels,image,sizeof(image));snprintf(path,sizeof(path),"build/native/intro-original-%02u-%03u.ppm",scene,frame);dump(path);}
  if(result==1)break;
 }
 CHECK(steps<3000 && seen==63 && gRngState==seed);port_boot_original_close();CHECK(port_boot_original_draw(image)==-1);return 0;
}

#include "boot_picture_scene.h"
static int boot_picture_checks(void){
 static u32 lower[256*192],upper[256*192],again[256*192];unsigned at,i,seed=gRngState;uint64_t hashes[4]={0};
 CHECK(!port_boot_picture_begin());CHECK(port_boot_picture_active() && !port_boot_picture_frame());
 CHECK(!port_boot_picture_draw(pixels,0));for(i=0;i<256*192;++i)CHECK(pixels[i]==0xff000000);
 CHECK(!port_boot_picture_draw(pixels,1));for(i=0;i<256*192;++i)CHECK(pixels[i]==0xff000000);
 for(at=0;at<223;++at){
  CHECK(port_boot_picture_active() && port_boot_picture_frame()==at);
  CHECK(!port_boot_picture_draw(lower,0) && !port_boot_picture_draw(upper,1));
  CHECK(!port_boot_picture_draw(again,0) && !memcmp(again,lower,sizeof(lower)));
  CHECK(port_boot_picture_frame()==at);
  if(at==32 || at==108 || at==118 || at==136 || at==164 || at==192 || at==218){char path[96];memcpy(pixels,lower,sizeof(lower));snprintf(path,sizeof(path),"build/native/intro-picture-%03u-lower.ppm",at);dump(path);memcpy(pixels,upper,sizeof(upper));snprintf(path,sizeof(path),"build/native/intro-picture-%03u-upper.ppm",at);dump(path);}
  if(at==108 || at==136 || at==164 || at==192){unsigned id=(at-108)/28;for(i=0;i<256*192;++i)hashes[id]=hashes[id]*33+lower[i];}
  CHECK(!port_boot_picture_skip(0,0));port_boot_picture_tick();
 }
 CHECK(!port_boot_picture_active() && port_boot_picture_frame()==223);
 for(i=1;i<4;++i)CHECK(hashes[i]!=hashes[i-1]);
 CHECK(gRngState==seed);CHECK(!port_boot_picture_begin());CHECK(port_boot_picture_skip(1,0) && !port_boot_picture_active());
 CHECK(!port_boot_picture_begin());CHECK(port_boot_picture_skip(0,1) && !port_boot_picture_active());
 port_boot_picture_close();CHECK(port_boot_picture_draw(pixels,0)==-1 && !port_boot_picture_frame());
 return 0;
}

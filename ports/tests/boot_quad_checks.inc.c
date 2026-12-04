#include "boot_quad_scene.h"
#include "boot_display.h"
static int boot_quad_checks(void){
 static u32 top[256*192],bottom[256*192],again[256*192];unsigned i,at,seed=gRngState;uint64_t hashes[4]={0};
 /* Physical placement: the single-screen Nintendo logo belongs on TOP. */
 CHECK(!port_boot_logos_begin());for(i=0;i<30;++i)port_boot_logos_tick();CHECK(!port_boot_display_draw(0,top,bottom));
 {unsigned visible=0;for(i=0;i<256*192;++i){visible+=top[i]!=0xff000000;CHECK(bottom[i]==0xff000000);}CHECK(visible>100);}
 port_boot_logos_close();
 CHECK(!port_boot_picture_begin());for(i=0;i<223;++i)port_boot_picture_tick();
 CHECK(!port_boot_quad_begin());
 for(at=0;at<223;++at){
  CHECK(port_boot_quad_active() && port_boot_quad_frame()==at);CHECK(!port_boot_display_draw(2,top,bottom));
  CHECK(!port_boot_quad_draw(again) && !memcmp(again,top,sizeof(top)) && port_boot_quad_frame()==at);
  if(at==106 || at==130 || at==142 || at==170){unsigned id=at==106?0:at==130?1:at==142?2:3;char path[96];for(i=0;i<256*192;++i)hashes[id]=hashes[id]*33+top[i];memcpy(pixels,top,sizeof(top));snprintf(path,sizeof(path),"build/native/intro-quad-%03u-top.ppm",at);dump(path);}
  if(at==106)for(i=0;i<256*192;++i)CHECK(top[i]==0xffffffff);
  CHECK(!port_boot_quad_skip(0,0));port_boot_quad_tick();
 }
 for(i=1;i<4;++i)CHECK(hashes[i]!=hashes[i-1]);
 CHECK(!port_boot_quad_active() && port_boot_quad_frame()==223 && seed==gRngState);
 CHECK(!port_boot_quad_begin());CHECK(port_boot_quad_skip(1,0));CHECK(!port_boot_quad_begin());CHECK(port_boot_quad_skip(0,1));
 port_boot_quad_close();port_boot_picture_close();CHECK(port_boot_quad_draw(top)==-1);CHECK(port_boot_display_draw(99,top,bottom)==-1);return 0;
}

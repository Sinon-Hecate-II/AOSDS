#include "boot_logos.h"
static int boot_logos_checks(void){
 static u32 upper[256*192],lower[256*192],again[256*192];unsigned i,count,seed=gRngState;
 CHECK(!port_boot_logos_begin());CHECK(port_boot_logos_scene()==1);
 CHECK(!port_boot_logos_draw(pixels,0));for(i=0;i<256*192;++i)CHECK(pixels[i]==0xff000000);
 CHECK(!port_boot_logos_skip(1,1));
 for(i=0;i<30;++i)port_boot_logos_tick();
 CHECK(!port_boot_logos_draw(pixels,0));dump("build/native/boot-logo-first.ppm");memcpy(lower,pixels,sizeof(lower));
 CHECK(!port_boot_logos_draw(upper,1));for(i=0;i<256*192;++i)CHECK(upper[i]==0xff000000);
 {unsigned visible=0;for(i=0;i<256*192;++i)visible+=lower[i]!=0xff000000;CHECK(visible>100);}
 CHECK(!port_boot_logos_draw(again,0) && !memcmp(again,lower,sizeof(lower)) && port_boot_logos_scene()==1);
 for(count=0;port_boot_logos_scene()==1 && count<200;++count){port_boot_logos_tick();}
 CHECK(port_boot_logos_scene()==2);
 CHECK(!port_boot_logos_draw(pixels,0));for(i=0;i<256*192;++i)CHECK(pixels[i]==0xff000000);
 for(i=0;i<30;++i)port_boot_logos_tick();
 CHECK(!port_boot_logos_draw(pixels,0));dump("build/native/boot-logo-second-lower.ppm");memcpy(lower,pixels,sizeof(lower));
 CHECK(!port_boot_logos_draw(pixels,1));dump("build/native/boot-logo-second-upper.ppm");CHECK(memcmp(lower,pixels,sizeof(lower)));
 CHECK(!port_boot_logos_skip(0,0));CHECK(port_boot_logos_skip(0,1) && port_boot_logos_scene()==3);
 CHECK(!port_boot_logos_begin());for(count=0;port_boot_logos_scene()<3 && count<400;++count)port_boot_logos_tick();CHECK(count<400 && port_boot_logos_scene()==3);
 CHECK(!port_boot_logos_draw(pixels,0));for(i=0;i<256*192;++i)CHECK(pixels[i]==0xff000000);
 CHECK(gRngState==seed);port_boot_logos_close();CHECK(!port_boot_logos_scene() && port_boot_logos_draw(pixels,0)==-1);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_FILES","build/native/missing-intro-assets"));
#else
 CHECK(!setenv("AWDS_FILES","build/native/missing-intro-assets",1));
#endif
 CHECK(port_boot_logos_begin()==-1 && !port_boot_logos_scene());
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_FILES","extract/files"));
#else
 CHECK(!setenv("AWDS_FILES","extract/files",1));
#endif
 return 0;
}

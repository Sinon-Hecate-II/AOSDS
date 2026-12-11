#include "war_record_overlay.h"
#include <stdio.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"overlay check failed: %s\n",#x);return 1; } } while(0)
int main(void)
{
 CHECK(war_record_blend(0xff000000,0xffffffff)==0xffbfbfbf);
 CHECK(war_record_blend(0xffffffff,0xff000000)==0xff3f3f3f);
 CHECK(war_record_blend(0xffff0000,0xff0000ff)==0xff3f00bf);
 CHECK(war_record_blend(0xff00ff00,0xff00ff00)==0xff00ff00);
 CHECK(war_record_blend(0xff122436,0xff9aacbe)==0xff788a9c);
 puts("War Room overlay: independent colour channels and 75% opacity passed");
 return 0;
}

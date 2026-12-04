/* Source Ov004Task_RunPressStartScreen case 11. Both flying passes use the
 * white texture palette; the flash reveals the normal palette at case 20. */
static int title_entry_active(void){return screen==PORT_FRONT_TITLE && title_entry_engaged && (port_title_entry_active(title_entry_age,title_entry_skipped) || title_entry_age>=PORT_TITLE_IDLE_LIMIT);}
static void title_entry_begin(int skipped){title_entry_engaged=1;title_entry_skipped=skipped;title_entry_age=0;}
/* Preserve elapsed ticks and the sound cue when presentations are skipped. */
static void title_entry_advance(unsigned steps){unsigned before=title_entry_age,left=PORT_TITLE_REPLAY_AGE-before;title_entry_age+=steps<left?steps:left;if(!title_entry_skipped && before<87 && title_entry_age>=87)port_unit_audio_effect(84);}
static void title_entry_logo_at(u32 *pixels,int offset){
 unsigned x,y;
 if(title_entry_engaged && !title_entry_skipped && title_entry_age<125){
  unsigned f;int pass;
  if(title_entry_age<64)return;
  f=title_entry_age-64;if(f>60)f=60;
  for(pass=0;pass<2;++pass){int z=pass?Math_Ease(0,-200,0,(int)f,60):Math_Ease(0,1000,0,(int)f,60),alpha=pass?Math_Ease(2,0,31,(int)f,60):30;
   if(z+166<=0 || !alpha)continue;
   for(y=0;y<192;++y)for(x=0;x<256;++x){int u=((int)x-128)*(z+166)*0x800/(96*0xddb)+128,v=((int)y-(48+offset))*(z+166)*0x800/(96*0xddb)+48;
    if(u>=0 && u<256 && v>=0 && v<128 && logo[v*256+u]){u32 b=pixels[y*256+x];unsigned r=(b>>16&255),g=(b>>8&255),c=b&255;r+=(255-r)*(unsigned)alpha/31;g+=(255-g)*(unsigned)alpha/31;c+=(255-c)*(unsigned)alpha/31;pixels[y*256+x]=0xff000000|r<<16|g<<8|c;}
   }
  }return;
 }
 for(y=0;y<128;++y)for(x=0;x<256;++x){unsigned ink=logo[y*256+x];if(ink)pixels[(y+offset)*256+x]=colour(logo_palette,ink);}
}
static void title_entry_white(u32 *pixels){unsigned i,w=title_entry_engaged?port_title_entry_white(title_entry_age,title_entry_skipped):0;if(!w)return;for(i=0;i<256*192;++i){unsigned c=pixels[i],r=c>>19&31,g=c>>11&31,b=c>>3&31;r+=(31-r)*w/16;g+=(31-g)*w/16;b+=(31-b)*w/16;pixels[i]=0xff000000|((r<<3|r>>2)<<16)|((g<<3|g>>2)<<8)|(b<<3|b>>2);}}

/* Same 5-bit master brightness operation as the original hardware. */
static void title_idle_black(u32 *pixels){unsigned i,d=title_entry_engaged?port_title_idle_black(title_entry_age):0;if(!d)return;for(i=0;i<256*192;++i){unsigned c=pixels[i],r=c>>19&31,g=c>>11&31,b=c>>3&31;r-=r*d/16;g-=g*d/16;b-=b*d/16;pixels[i]=0xff000000|((r<<3|r>>2)<<16)|((g<<3|g>>2)<<8)|(b<<3|b>>2);}}

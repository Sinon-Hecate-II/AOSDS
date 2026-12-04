/* Original MainMenu_OpenUpdate / MainMenu_PageFlipUpdate and CursorBandTask.
 * Original texture quads and integer sine-table samples; no replacement title. */
static void cursor_band_step(void){
 static const unsigned frames[]={0,1,2,3,2,1},holds[]={18,3,2,1,2,3};
 band_picture=frames[band_step];
 if(band_timer==holds[band_step]){band_step=(band_step+1)%6;band_timer=0;}
 ++band_timer;band_scroll=(band_scroll+2)&31;
}
static void cursor_band_draw(u32 *pixels){
 unsigned dx,dy;int row=menu_row_y(gMenuCursor->selectedId);
 unsigned bank=0x1dc+page.palette*32,index=menu_resource[bank+8]|menu_resource[bank+9]<<8;
 u32 col=0xff000000|((index&31)*255/31<<16)|(((index>>5)&31)*255/31<<8)|((index>>10)&31)*255/31;
 for(dy=0;dy<32;++dy)for(dx=0;dx<256;++dx){unsigned sx=(dx+32-((band_scroll+30)&31))&31,at=band_picture*512+(dy/8*4+sx/8)*32+(dy&7)*4+(sx&7)/2,ink=band_tiles[at]>>((sx&1)*4)&15;int py=row-8+(int)dy;
  if(ink && py>=0 && py<192)pixels[py*256+dx]=col;
 }
}
static int opening_draw(u32 *pixels){
 static const int cosine[]={4096,4017,3784,3406,2896,2276,1567,799,0};
 void MainMenu_DrawPicture192x144(void);
 unsigned at=opening;
 if(!at)return 0;
 draw_pixels=pixels;
 if(at<=56){intro_translate=at<40?-Math_Ease(4,256,0,(int)at,40):0;MainMenu_DrawPicture192x144();if(at==56)port_unit_audio_effect(76);}
 else {unsigned turn=16-(at-57);intro_scale=cosine[turn>8?16-turn:turn];if(turn>8)MainMenu_DrawPicture192x144();else if(turn<8)MainMenu_DrawPage();}
 intro_translate=0;intro_scale=4096;draw_pixels=NULL;
 if(at==72){opening=0;}else ++opening;
 return 1;
}

/* Native History adapter. Order, counter and help IDs follow data_0215d6c4.
 * The medal thresholds are shared with frontend_medals.inc.c. Graphics are
 * decoded locally from the user's ROM, never distributed as screenshots. */
static const struct HistoryEntry { u32 text,help[4]; unsigned unit,army; } history_entries[]={
 { 0x7a000005, {0x7a000033,0x7a000034,0x7a000035,0x7a000036}, 0, 0 },
 { 0x7a000006, {0x7a000037,0x7a000038,0x7a000039,0x7a00003a}, 0, 0 },
 { 0x7a000007, {0x7a00003b,0x7a00003c,0x7a00003d,0x7a00003e}, 0, 0 },
 { 0x7a000008, {0x7a00003f,0x7a000040,0x7a000041,0x7a000042}, 0, 0 },
 { 0x7a000009, {0x7a000043,0x7a000044,0x7a000045,0x7a000046}, 0, 0 },
 { 0x7a000028, {0x7a000197,0x7a000198,0x7a000199,0x7a00019a}, 0, 0 },
 { 0x7a000029, {0x7a00019b,0x7a00019c,0x7a00019d,0x7a00019e}, 0, 0 },
 { 0x7a00002a, {0x7a00019f,0x7a0001a0,0x7a0001a1,0x7a0001a2}, 0, 0 },
 { 0x7a00002b, {0x7a0001a3,0x7a0001a4,0x7a0001a5,0x7a0001a6}, 0, 0 },
 { 0x7a00002c, {0x7a0001a7,0x7a0001a8,0x7a0001a9,0x7a0001aa}, 0, 0 },
 { 0x7a00002d, {0x7a0001ab,0x7a0001ac,0x7a0001ad,0x7a0001ae}, 0, 0 },
 { 0x7a00000a, {0x7a000047,0x7a000048,0x7a000049,0x7a00004a}, 0, 0 },
 { 0x7a00000b, {0x7a00004b,0x7a00004c,0x7a00004d,0x7a00004e}, 0, 0 },
 { 0x7a00000c, {0x7a00004f,0x7a000050,0x7a000051,0x7a000052}, 0, 0 },
 { 0x7a00000d, {0x7a000053,0x7a000054,0x7a000055,0x7a000056}, 0, 0 },
 { 0x7a000024, {0x7a000187,0x7a000188,0x7a000189,0x7a00018a}, 0, 0 },
 { 0x7a000025, {0x7a00018b,0x7a00018c,0x7a00018d,0x7a00018e}, 0, 0 },
 { 0x7a000026, {0x7a00018f,0x7a000190,0x7a000191,0x7a000192}, 0, 0 },
 { 0x7a000015, {0x7a000073,0x7a000074,0x7a000075,0x7a000076}, 0, 0 },
 { 0x7a000016, {0x7a000077,0x7a000078,0x7a000079,0x7a00007a}, 0, 0 },
 { 0x7a000017, {0x7a00007b,0x7a00007c,0x7a00007d,0x7a00007e}, 0, 0 },
 { 0x7a00000e, {0x7a000057,0x7a000058,0x7a000059,0x7a00005a}, 0, 0 },
 { 0x7a00000f, {0x7a00005b,0x7a00005c,0x7a00005d,0x7a00005e}, 0, 0 },
 { 0x7a000010, {0x7a00005f,0x7a000060,0x7a000061,0x7a000062}, 0, 0 },
 { 0x7a000011, {0x7a000063,0x7a000064,0x7a000065,0x7a000066}, 0, 0 },
 { 0x7a000012, {0x7a000067,0x7a000068,0x7a000069,0x7a00006a}, 0, 0 },
 { 0x7a000013, {0x7a00006b,0x7a00006c,0x7a00006d,0x7a00006e}, 0, 0 },
 { 0x7a000018, {0x7a00007f,0x7a000080,0x7a000081,0x7a000082}, 0, 0 },
 { 0x7a000014, {0x7a00006f,0x7a000070,0x7a000071,0x7a000072}, 0, 0 },
 { 0x7a000027, {0x7a000193,0x7a000194,0x7a000195,0x7a000196}, 0, 0 },
 { 0x7a000019, {0x7a000083,0x7a000084,0x7a000085,0x7a000086}, 0, 0 },
 { 0x7a00001b, {0x7a00008b,0x7a00008c,0x7a00008d,0x7a00008e}, 0, 0 },
 { 0x7a00001c, {0x7a00008f,0x7a000090,0x7a000091,0x7a000092}, 0, 0 },
 { 0x7a00001d, {0x7a000093,0x7a000094,0x7a000095,0x7a000096}, 0, 0 },
 { 0x7a00001a, {0x7a000087,0x7a000088,0x7a000089,0x7a00008a}, 0, 0 },
 { 0x7a00001e, {0x7a000097,0x7a000098,0x7a000099,0x7a00009a}, 0, 0 },
 { 0x7a000020, {0x7a00009f,0x7a0000a0,0x7a0000a1,0x7a0000a2}, 0, 0 },
 { 0x7a000021, {0x7a0000a3,0x7a0000a4,0x7a0000a5,0x7a0000a6}, 0, 0 },
 { 0x7a00002e, {0x7a0001af,0x7a0001b0,0x7a0001b1,0x7a0001b2}, 0, 0 },
 { 0x7a00002f, {0x7a0001b3,0x7a0001b4,0x7a0001b5,0x7a0001b6}, 0, 0 },
 { 0x7a000030, {0x7a0001b7,0x7a0001b8,0x7a0001b9,0x7a0001ba}, 0, 0 },
 { 0x7a000031, {0x7a0001bb,0x7a0001bc,0x7a0001bd,0x7a0001be}, 0, 0 },
 { 0x7a000032, {0x7a0001bf,0x7a0001c0,0x7a0001c1,0x7a0001c2}, 0, 0 },
 { 0x7a000022, {0x7a0000a7,0x7a0000a8,0x7a0000a9,0x7a0000aa}, 1, 1 },
 { 0x7a000022, {0x7a0000af,0x7a0000b0,0x7a0000b1,0x7a0000b2}, 2, 1 },
 { 0x7a000022, {0x7a0000b7,0x7a0000b8,0x7a0000b9,0x7a0000ba}, 6, 1 },
 { 0x7a000022, {0x7a0000c7,0x7a0000c8,0x7a0000c9,0x7a0000ca}, 14, 1 },
 { 0x7a000022, {0x7a0000cf,0x7a0000d0,0x7a0000d1,0x7a0000d2}, 5, 1 },
 { 0x7a000022, {0x7a0000d7,0x7a0000d8,0x7a0000d9,0x7a0000da}, 3, 1 },
 { 0x7a000022, {0x7a0000df,0x7a0000e0,0x7a0000e1,0x7a0000e2}, 8, 1 },
 { 0x7a000022, {0x7a0000e7,0x7a0000e8,0x7a0000e9,0x7a0000ea}, 4, 1 },
 { 0x7a000022, {0x7a0000ef,0x7a0000f0,0x7a0000f1,0x7a0000f2}, 10, 1 },
 { 0x7a000022, {0x7a0000f7,0x7a0000f8,0x7a0000f9,0x7a0000fa}, 11, 1 },
 { 0x7a000022, {0x7a0000ff,0x7a000100,0x7a000101,0x7a000102}, 15, 1 },
 { 0x7a000022, {0x7a000107,0x7a000108,0x7a000109,0x7a00010a}, 9, 1 },
 { 0x7a000022, {0x7a0000bf,0x7a0000c0,0x7a0000c1,0x7a0000c2}, 7, 1 },
 { 0x7a000022, {0x7a00010f,0x7a000110,0x7a000111,0x7a000112}, 16, 1 },
 { 0x7a000022, {0x7a000117,0x7a000118,0x7a000119,0x7a00011a}, 17, 1 },
 { 0x7a000022, {0x7a00011f,0x7a000120,0x7a000121,0x7a000122}, 12, 1 },
 { 0x7a000022, {0x7a000127,0x7a000128,0x7a000129,0x7a00012a}, 13, 1 },
 { 0x7a000022, {0x7a00012f,0x7a000130,0x7a000131,0x7a000132}, 19, 1 },
 { 0x7a000022, {0x7a000137,0x7a000138,0x7a000139,0x7a00013a}, 20, 1 },
 { 0x7a000022, {0x7a00013f,0x7a000140,0x7a000141,0x7a000142}, 21, 1 },
 { 0x7a000022, {0x7a000147,0x7a000148,0x7a000149,0x7a00014a}, 25, 1 },
 { 0x7a000022, {0x7a00014f,0x7a000150,0x7a000151,0x7a000152}, 22, 1 },
 { 0x7a000022, {0x7a000157,0x7a000158,0x7a000159,0x7a00015a}, 24, 1 },
 { 0x7a000022, {0x7a00015f,0x7a000160,0x7a000161,0x7a000162}, 23, 1 },
 { 0x7a000022, {0x7a000167,0x7a000168,0x7a000169,0x7a00016a}, 18, 1 },
 { 0x7a000023, {0x7a0000ab,0x7a0000ac,0x7a0000ad,0x7a0000ae}, 1, 5 },
 { 0x7a000023, {0x7a0000b3,0x7a0000b4,0x7a0000b5,0x7a0000b6}, 2, 5 },
 { 0x7a000023, {0x7a0000bb,0x7a0000bc,0x7a0000bd,0x7a0000be}, 6, 5 },
 { 0x7a000023, {0x7a0000cb,0x7a0000cc,0x7a0000cd,0x7a0000ce}, 14, 5 },
 { 0x7a000023, {0x7a0000d3,0x7a0000d4,0x7a0000d5,0x7a0000d6}, 5, 5 },
 { 0x7a000023, {0x7a0000db,0x7a0000dc,0x7a0000dd,0x7a0000de}, 3, 5 },
 { 0x7a000023, {0x7a0000e3,0x7a0000e4,0x7a0000e5,0x7a0000e6}, 8, 5 },
 { 0x7a000023, {0x7a0000eb,0x7a0000ec,0x7a0000ed,0x7a0000ee}, 4, 5 },
 { 0x7a000023, {0x7a0000f3,0x7a0000f4,0x7a0000f5,0x7a0000f6}, 10, 5 },
 { 0x7a000023, {0x7a0000fb,0x7a0000fc,0x7a0000fd,0x7a0000fe}, 11, 5 },
 { 0x7a000023, {0x7a000103,0x7a000104,0x7a000105,0x7a000106}, 15, 5 },
 { 0x7a000023, {0x7a00010b,0x7a00010c,0x7a00010d,0x7a00010e}, 9, 5 },
 { 0x7a000023, {0x7a0000c3,0x7a0000c4,0x7a0000c5,0x7a0000c6}, 7, 5 },
 { 0x7a000023, {0x7a000113,0x7a000114,0x7a000115,0x7a000116}, 16, 5 },
 { 0x7a000023, {0x7a00011b,0x7a00011c,0x7a00011d,0x7a00011e}, 17, 5 },
 { 0x7a000023, {0x7a000123,0x7a000124,0x7a000125,0x7a000126}, 12, 5 },
 { 0x7a000023, {0x7a00012b,0x7a00012c,0x7a00012d,0x7a00012e}, 13, 5 },
 { 0x7a000023, {0x7a000133,0x7a000134,0x7a000135,0x7a000136}, 19, 5 },
 { 0x7a000023, {0x7a00013b,0x7a00013c,0x7a00013d,0x7a00013e}, 20, 5 },
 { 0x7a000023, {0x7a000143,0x7a000144,0x7a000145,0x7a000146}, 21, 5 },
 { 0x7a000023, {0x7a00014b,0x7a00014c,0x7a00014d,0x7a00014e}, 25, 5 },
 { 0x7a000023, {0x7a000153,0x7a000154,0x7a000155,0x7a000156}, 22, 5 },
 { 0x7a000023, {0x7a00015b,0x7a00015c,0x7a00015d,0x7a00015e}, 24, 5 },
 { 0x7a000023, {0x7a000163,0x7a000164,0x7a000165,0x7a000166}, 23, 5 },
 { 0x7a000023, {0x7a00016b,0x7a00016c,0x7a00016d,0x7a00016e}, 18, 5 },
 { 0x7a000023, {0x7a00016f,0x7a000170,0x7a000171,0x7a000172}, 0, 0 },
 { 0x7a000023, {0x7a000173,0x7a000174,0x7a000175,0x7a000176}, 0, 0 },
 { 0x7a000023, {0x7a000177,0x7a000178,0x7a000179,0x7a00017a}, 0, 0 },
 { 0x7a000023, {0x7a00017b,0x7a00017c,0x7a00017d,0x7a00017e}, 0, 0 },
 { 0x7a000023, {0x7a00017f,0x7a000180,0x7a000181,0x7a000182}, 0, 0 },
 { 0x7a000023, {0x7a000183,0x7a000184,0x7a000185,0x7a000186}, 0, 0 },
 { 0x7a00001f, {0x7a00009b,0x7a00009c,0x7a00009d,0x7a00009e}, 0, 0 },
};
static const unsigned history_starts[]={0,43,68,93,100};
static unsigned history_tab,history_pages[4],history_row,history_col;
static u8 history_tabs[4096],history_item_tiles[768],history_item_palette[32],history_upper_tiles[4096],history_upper_obj[17920],history_upper_pal[160],history_obj_pal[320],history_tab_pal[32],history_maps[2][2048];
static int history_loaded;
static int history_load(void){
 u8 *res=NULL,*lang=NULL,*med=NULL;size_t rs,ls,ms,written,used;int result=-1;
 if(history_loaded)return 0;
 if(read_file("ohashi/res_history",&res,&rs) || read_file("ohashi/res_history_lang_E",&lang,&ls) || read_file("ohashi/res_history_medal",&med,&ms))goto done;
 if(rs<0x454 || ls<0x34b8 || ms<0x2f4)goto done;
 #define HISTORY_UNPACK(src,n,off,dst,expected) (port_lz77((src)+(off),(n)-(off),(dst),sizeof(dst),&written,&used) || written!=(expected))
 memset(history_maps,0,sizeof(history_maps));
 if(HISTORY_UNPACK(res,rs,0,history_maps[0],1536) || HISTORY_UNPACK(res,rs,0x100,history_maps[1],1536) ||
 HISTORY_UNPACK(lang,ls,0,history_tabs,4096) || HISTORY_UNPACK(lang,ls,0x424,history_upper_obj,17920) || HISTORY_UNPACK(lang,ls,0x34b4,history_upper_tiles,4096) || HISTORY_UNPACK(med,ms,0x6c,history_item_tiles,768))goto done;
 #undef HISTORY_UNPACK
 memcpy(history_item_palette,med+0x2d4,32);memcpy(history_tab_pal,res+0xe0,32);memcpy(history_upper_pal,res+0x3b4,160);memcpy(history_obj_pal,lang+0x3374,320);
 history_loaded=1;result=0;
 done:free(res);free(lang);free(med);return result;
}
static unsigned history_count(void){return history_starts[history_tab+1]-history_starts[history_tab];}
_Static_assert(ARRAY_COUNT(history_entries)==ARRAY_COUNT(medal_rules),"history record table mismatch");
static unsigned history_page_count(void){return (history_count()+8)/9;}
static unsigned history_rows(void){unsigned n=history_count()-history_pages[history_tab]*9;return n<9?n:9;}
static unsigned history_index(void){return history_starts[history_tab]+history_pages[history_tab]*9+history_row;}
static u32 history_value(unsigned i){u32 v;memcpy(&v,(const u8 *)&gPlayRecords+offsetof(PlayRecords,playFrames)+medal_rules[i].counter*sizeof(v),sizeof(v));return v;}
static unsigned history_earned(void){unsigned n=0;for(unsigned i=0;i<100;++i){u32 v=history_value(i);for(unsigned m=0;m<3;++m)n+=v>=medal_rules[i].thresholds[m];}return n;}
static void history_clamp(void){if(history_row>=history_rows())history_row=history_rows()-1;}
static void history_page(int dir){unsigned n=history_page_count();history_pages[history_tab]=(history_pages[history_tab]+n+dir)%n;history_clamp();}
static void history_switch(unsigned tab){history_tab=tab;history_clamp();}
static int history_open(void){if(history_load())return -1;history_tab=history_row=history_col=0;memset(history_pages,0,sizeof(history_pages));screen=PORT_FRONT_HISTORY;return 0;}
static void history_leave(void){screen=PORT_FRONT_MODES;build_page(6);}
static void history_keys(unsigned pressed,unsigned repeat){
 if(pressed&PAD_BUTTON_B){history_leave();return;}
 if((repeat&PAD_KEY_UP)&&history_row)history_row--;
 if((repeat&PAD_KEY_DOWN)&&history_row+1<history_rows())history_row++;
 if(repeat&PAD_KEY_LEFT)history_col=(history_col+3)%4;
 if(repeat&PAD_KEY_RIGHT)history_col=(history_col+1)%4;
 if(pressed&PAD_BUTTON_L)history_switch((history_tab+3)%4);
 if(pressed&PAD_BUTTON_R)history_switch((history_tab+1)%4);
 if(pressed&PAD_BUTTON_Y)history_page(-1);
 if(pressed&PAD_BUTTON_X)history_page(1);
}
static void history_click(int x,int y){
 if(x<0||x>=256||y<0||y>=192)return;
 if(y<32){history_switch((unsigned)x/64);return;}
 if(x>=224&&y>=96){if(y>=160)history_leave();else history_page(y>=128?1:-1);return;}
 if(y>=40&&y<184&&x<224){unsigned row=(unsigned)(y-40)/16;if(row<history_rows()){history_row=row;history_col=x<176?0:1+(unsigned)(x-176)/16;}}
}
unsigned port_front_history_tab(void){return history_tab;}
unsigned port_front_history_page(void){return history_pages[history_tab];}
unsigned port_front_history_cell(void){return history_row*4+history_col;}
static void history_blit_map(u32 *pixels,int upper){
 if(!port_text_bg(upper?history_upper_tiles:map_frame_tiles,upper?sizeof(history_upper_tiles):sizeof(map_frame_tiles),history_maps[upper],sizeof(history_maps[upper]),upper?history_upper_pal:ui_palette,upper?sizeof(history_upper_pal):32,4,32,32,0,0,scratch))
 for(unsigned i=0;i<256*192;++i)if(scratch[i])pixels[i]=scratch[i];
}
static void history_fill(u32 *p,int x,int y,int w,int h,u32 c){for(int j=y;j<y+h&&j<192;++j)for(int i=x;i<x+w&&i<256;++i)if(i>=0&&j>=0)p[j*256+i]=c;}
static void history_digit(u32 *p,int x,int y,unsigned digit){sprite(p,x,y,8,16,result_stats_digits+digit*64,ui_palette);}
static void history_draw_value(u32 *p,unsigned i,int y){
 u32 v=history_value(i);
 if(i==0){unsigned sec=v/60,min=(sec/60)%60;
  result_stats_number(p,120,y,sec/3600);
  selector_map_name(p,128,y,8," :",0);
  history_digit(p,136,y,min/10);history_digit(p,144,y,min%10);
  selector_map_name(p,152,y,8," :",0);
  history_digit(p,160,y,(sec%60)/10);history_digit(p,168,y,sec%10);
 }else result_stats_number(p,168,y,v);
}
static int history_draw(u32 *pixels,int upper){
 if(wallpaper(pixels,upper))return -1;
 if(upper){
  history_blit_map(pixels,1);mode_heading(pixels,0x7d000009);
  unsigned earned=history_earned();unsigned level=earned==300?5:earned>=150?4:earned>=100?3:earned>=50?2:earned>=10?1:0;
  sprite(pixels,192,72,16,16,medal_tiles,medal_palettes);selector_map_name(pixels,208,72,48,Text_Get(0x7a000000),0);
  result_stats_number(pixels,208,88,earned);selector_map_name(pixels,216,88,8,"/",0);result_stats_number(pixels,240,88,300);
  if(level){/* Original rank banner is a 128x32 cell group, one per level. */
   sprite(pixels,64,72,64,32,history_upper_obj+(240+(level-1)*64)*32,history_obj_pal+(level+4)*32);
   sprite(pixels,128,72,64,32,history_upper_obj+(272+(level-1)*64)*32,history_obj_pal+(level+4)*32);
   for(unsigned i=0;i<level;++i){const u8 *pal=history_obj_pal+i*32;const u8 *tiles=history_upper_obj+i*48*32;
    sprite(pixels,8+i*48,104,32,64,tiles,pal);sprite(pixels,40+i*48,104,16,32,tiles+32*32,pal);sprite(pixels,40+i*48,136,16,32,tiles+40*32,pal);}
  }
  history_fill(pixels,0,176,256,16,0xff000000);
  unsigned i=history_index();if((i==0||history_value(i))&&(!history_col||history_value(i)>=medal_rules[i].thresholds[history_col-1])){
   const u8 *text=Text_Get(history_entries[i].help[history_col]);char line[80];unsigned n=0;while(n<79&&text[n]&&text[n]>=32){line[n]=(char)text[n];n++;}line[n]=0;port_ui_text(pixels,0,176,line,0xffffffff);
  }
  return 0;
 }
 history_blit_map(pixels,0);
 for(unsigned t=0;t<4;++t){u8 dim[32];memcpy(dim,history_tab_pal,32);if(t!=history_tab)for(unsigned j=1;j<16;++j){unsigned c=dim[j*2]|dim[j*2+1]<<8;c=(c&0x7bde)>>1;dim[j*2]=c;dim[j*2+1]=c>>8;}sprite(pixels,t*64,0,64,32,history_tabs+t*1024,dim);}
 for(unsigned row=0;row<9;++row){int y=40+row*16;unsigned i=history_starts[history_tab]+history_pages[history_tab]*9+row;
  if(row>=history_rows()){history_fill(pixels,176,y,48,16,0xfff8f8f8);continue;}
  if(i==0||history_value(i)){
   const struct HistoryEntry *e=&history_entries[i];int x=8;
   if(e->army){const u8 *tiles=design_unit_icon_tiles(e->unit,e->army);extern u16 gArmyPalettes[][16];if(tiles)sprite(pixels,x,y,16,16,tiles,(const u8 *)gArmyPalettes[e->army-1]);x+=16;}
   if(i>=93&&i<99){sprite(pixels,x,y,16,16,history_item_tiles+(i-93)*128,history_item_palette);x+=16;}
   unsigned width=120; if(i){u32 v=history_value(i);width=168;while(v>=10){width-=8;v/=10;}}
   selector_map_name(pixels,x,y,width-x,(const char *)Text_Get(e->text),0);history_draw_value(pixels,i,y);
   for(unsigned m=0;m<3;++m)if(history_value(i)>=medal_rules[i].thresholds[m])sprite(pixels,176+m*16,y,16,16,medal_tiles,medal_palettes);
  }
 }
 unsigned x=history_col?176+(history_col-1)*16:8,y=40+history_row*16,w=history_col?16:168;
 corner(pixels,x-4,y-4,0,0);corner(pixels,x+w-4,y-4,1,0);corner(pixels,x-4,y+12,0,1);corner(pixels,x+w-4,y+12,1,1);
 selector_number(pixels,200,32,history_pages[history_tab]+1,150);selector_icon(pixels,208,32,162);selector_number(pixels,216,32,history_page_count(),150);
 sprite(pixels,224,96,32,32,map_tp3+512,common_palette);sprite(pixels,224,128,32,32,map_tp3+1024,common_palette);back_button(pixels);
 return 0;
}

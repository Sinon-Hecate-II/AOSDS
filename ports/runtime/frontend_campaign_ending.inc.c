/* Overlay 5 transports for the existing campaign frontend. */
enum CampaignEndingPhase {
 CAMPAIGN_EPILOGUE = 11,
 CAMPAIGN_EPILOGUE_OUT,
 CAMPAIGN_CREDITS,
 CAMPAIGN_CREDITS_OUT,
 CAMPAIGN_END_CARD,
 CAMPAIGN_CLEAR_SPLASH,
 CAMPAIGN_RECAP,
 CAMPAIGN_RECAP_OUT,
 CAMPAIGN_TOTAL_RANK
};

enum {
 ENDING_FADE = 64,
 CREDITS_REVEAL = 128,
 CREDITS_ROW_DELAY = 10,
 CREDITS_TURN = 24,
 CREDITS_COPY_HOLD = 32,
 CREDITS_SLIDE_A = 256,
 CREDITS_SLIDE_B = 384,
 CREDITS_STREAM_STOP = 32,
 CREDITS_PALETTE_FADE = 180,
 END_CARD_HOLD = 300,
 CAMPAIGN_STAFF_STREAM = 0x70000000
};

typedef struct CampaignCreditLine {
 unsigned kind;
 const char *text;
} CampaignCreditLine;

typedef struct CampaignCreditPage {
 unsigned frames;
 CampaignCreditLine lines[6];
} CampaignCreditPage;

static CampaignCreditPage campaign_credit_pages[28];
static char campaign_credit_text[28][6][64];

static int ending_load_credits(void)
{
 FILE *file = port_native_data_open("campaign_credits.bin");
 if (!file) return 0;
 char magic[4];
 int ok = fread(magic, 1, sizeof(magic), file) == sizeof(magic) &&
          memcmp(magic, "AWK1", sizeof(magic)) == 0;
 for (unsigned page = 0; ok && page < ARRAY_COUNT(campaign_credit_pages); ++page) {
  CampaignCreditPage *credit = &campaign_credit_pages[page];
  u8 frames[4];
  ok = fread(frames, 1, sizeof(frames), file) == sizeof(frames);
  if (!ok) break;
  credit->frames = frames[0] | (u32)frames[1] << 8 | (u32)frames[2] << 16 | (u32)frames[3] << 24;
  if (!credit->frames || credit->frames > 3600) { ok = 0; break; }
  for (unsigned index = 0; index < ARRAY_COUNT(credit->lines); ++index) {
   int kind = fgetc(file);
   char *line = campaign_credit_text[page][index];
   if (kind < 0 || kind > 3 || fread(line, 1, 64, file) != 64 || line[63]) {
    ok = 0;
    break;
   }
   credit->lines[index] = (CampaignCreditLine){(unsigned)kind, kind ? line : NULL};
  }
 }
 ok = ok && fgetc(file) == EOF && !ferror(file);
 fclose(file);
 return ok;
}

static unsigned ending_frame, credits_page, credits_age, credits_scroll_frame;
static int credits_skippable;
static unsigned credit_turn_frames(const CampaignCreditPage *page)
{
 unsigned n = 0;
 while (n < ARRAY_COUNT(page->lines) && page->lines[n].text) ++n;
 return CREDITS_TURN + (n ? n-1 : 0)*CREDITS_ROW_DELAY;
}
static unsigned credit_hold_end(const CampaignCreditPage *page)
{
 return credit_turn_frames(page) + page->frames;
}
static unsigned credit_page_frames(const CampaignCreditPage *page)
{
 return credit_hold_end(page) + CREDITS_COPY_HOLD + CREDITS_SLIDE_B;
}
static u8 credits_font[8192], credits_palette[32];
static CampaignPictureLayer ending_layers[4];
static u8 credits_panels[4][8][64];

static int ending_load_layer(unsigned layer, const char *tiles, const char *map,
                             const char *palette, unsigned tile_bytes,
                             unsigned palette_bytes)
{
 CampaignPictureLayer *bg = &ending_layers[layer];
 memset(bg, 0, sizeof(*bg));
 bg->ts = tile_bytes;
 bg->bpp = 4;
 if (load(tiles, bg->tiles, tile_bytes, 1) ||
     load(map, bg->map, 2048, 1) ||
     load(palette, bg->pal, palette_bytes, 0)) return -1;
 return 0;
}

#include "frontend_campaign_recap.inc.c"

static int ending_draw_layer_at(u32 *,unsigned,int,unsigned);
/* Original OV005 ending event-script metadata (only picture and text IDs).
 * Ordered by data_ov005_02368af8; artwork and strings are loaded from the ROM cache. */
typedef struct {u16 picture; u32 text;} EndingDialogue;
static const EndingDialogue ending_dialogue_0[]={
 {21,0x26000089u},
 {21,0x2600008au},
 {279,0x2600008bu},
 {274,0x2600008cu},
 {265,0x2600008du},
 {21,0x2600008eu},
 {280,0x2600008fu},
 {275,0x26000090u},
 {264,0x26000091u},
 {21,0x26000092u},
 {278,0x26000093u},
 {273,0x26000094u},
 {262,0x26000095u},
 {21,0x26000096u},
 {276,0x26000097u},
 {259,0x26000098u},
 {261,0x26000099u},
 {21,0x2600009au},
 {13,0x2600009bu},
 {21,0x2600009cu},
};
static const EndingDialogue ending_dialogue_1[]={
 {21,0x2600009du},
 {1,0x2600009eu},
 {21,0x2600009fu},
 {1,0x260000a0u},
 {21,0x260000a1u},
 {1,0x260000a2u},
 {21,0x260000a3u},
 {1,0x260000a4u},
 {21,0x260000a5u},
 {257,0x260000a6u},
 {21,0x260000a7u},
};
static const EndingDialogue ending_dialogue_2[]={
 {20,0x260000a8u},
 {22,0x260000a9u},
 {20,0x260000aau},
 {22,0x260000abu},
 {20,0x260000acu},
 {22,0x260000adu},
 {20,0x260000aeu},
 {22,0x260000afu},
 {20,0x260000b0u},
 {22,0x260000b1u},
 {20,0x260000b2u},
};
static const EndingDialogue ending_dialogue_3[]={
 {22,0x260000b3u},
 {20,0x260000b4u},
 {22,0x260000b5u},
 {20,0x260000b6u},
 {20,0x260000b7u},
 {278,0x260000b8u},
 {20,0x260000b9u},
 {278,0x260000bau},
 {20,0x260000bbu},
 {278,0x260000bcu},
 {276,0x260000bdu},
};
static const EndingDialogue ending_dialogue_4[]={
 {537,0x260000beu},
 {12,0x260000bfu},
 {25,0x260000c0u},
 {14,0x260000c1u},
 {12,0x260000c2u},
 {25,0x260000c3u},
 {14,0x260000c4u},
 {25,0x260000c5u},
};
static const struct {unsigned art,song,count;const EndingDialogue *lines;} ending_scenes[]={
 {0x2a,56,ARRAY_COUNT(ending_dialogue_0),ending_dialogue_0},
 {0x2d,51,ARRAY_COUNT(ending_dialogue_1),ending_dialogue_1},
 {0x30,57,ARRAY_COUNT(ending_dialogue_2),ending_dialogue_2},
 {0x33,57,ARRAY_COUNT(ending_dialogue_3),ending_dialogue_3},
 {0x36,57,ARRAY_COUNT(ending_dialogue_4),ending_dialogue_4},
};
static unsigned ending_scene,ending_line;
static int ending_scene_out;
int port_front_draw_dialogue_portrait(u32 *,unsigned,int,int);
static void ending_select_line(void)
{
 campaign_text(ending_scenes[ending_scene].lines[ending_line].text);
}
static void ending_begin_epilogue(void)
{
 /* First scene is already faded in by the Clear splash; the later scenes
  * have their own 64-frame lower-screen fade and 32-frame pause. */
 ending_frame=ending_scene?0:96;
 ending_line=0;
 ending_scene_out=0;
 campaign_phase=CAMPAIGN_EPILOGUE;
 campaign_ending_dialogue_active=ending_scene==4?5:1;
 char tiles[32],map[32],palette[32];
 unsigned art=ending_scenes[ending_scene].art;
 snprintf(tiles,sizeof(tiles),"rikiishi/%03x",art);
 snprintf(map,sizeof(map),"rikiishi/%03x",art+1);
 snprintf(palette,sizeof(palette),"rikiishi/%03x",art+2);
 if(ending_load_layer(0,tiles,map,palette,32768,512))
  port_task_fault("campaign ending illustration unavailable");
 ending_select_line();
}
static unsigned ending_text_id(void){
 return campaign_phase==CAMPAIGN_EPILOGUE && !ending_scene_out ? ending_scenes[ending_scene].lines[ending_line].text : 0;
}
static int ending_draw_dialogue(u32 *pixels)
{
 if(ending_draw_layer_at(pixels,0,-8,16))return -1;
 if(ending_frame<96 || ending_scene_out)return 0;
 campaign_fill(pixels,0,144,256,48,0xff000000);
 if(port_front_draw_dialogue_portrait(pixels,ending_scenes[ending_scene].lines[ending_line].picture,144,campaign_ending_dialogue_active==5))return -1;
 campaign_draw_text(pixels,152,0xffffffff);
 if(campaign_visible()>=strlen(campaign_text_pages[campaign_page])){
  extern u8 Ov000_gGlyphWidths[];
  unsigned width=0,row=0;
  for(const u8 *p=(const u8*)campaign_text_pages[campaign_page];*p;++p){if(*p==13){width=0;++row;}else width+=Ov000_gGlyphWidths[*p]+1;}
  if(width)--width;
  unsigned x=(campaign_ending_dialogue_active==5?8:56)+(width/8)*8+8;
  unsigned t=campaign_age%46,step=t<12?0:t<18?1:t<40?2:1;
  if(x<=(campaign_ending_dialogue_active==5?200u:248u)) sprite(pixels,x,160+row*16,8,8,campaign_cursor_tiles+step*32,ui_palette);
 }
 return 0;
}
/* Opening presentation: original Campaign Clear banner and first illustration. */
static void ending_begin(void)
{
 ending_frame=0;
 ending_scene=ending_line=0;ending_scene_out=0;campaign_ending_dialogue_active=0;
 campaign_phase=CAMPAIGN_CLEAR_SPLASH;
 if (ending_load_layer(0,"rikiishi/02a","rikiishi/02b","rikiishi/02c",32768,512) ||
     ending_load_layer(1,"rikiishi/013","rikiishi/014","rikiishi/015",24576,512) ||
     ending_load_layer(2,"rikiishi/016",campaign_hard?"rikiishi/019":"rikiishi/01a","rikiishi/01b",32768,96))
  port_task_fault("campaign clear artwork unavailable");
}

static void ending_begin_credits(void)
{
 if (!ending_load_credits()) {
  port_task_fault("original campaign credits are missing or invalid");
  campaign_phase = 4;
  return;
 }
 port_audio_music_fade(-1,127,0);
 ending_frame = credits_page = credits_age = credits_scroll_frame = 0;
 credits_skippable = GameFlag_IsSet(57);
 campaign_phase = CAMPAIGN_CREDITS;
 if (ending_load_layer(0, "rikiishi/061", "rikiishi/062", "rikiishi/063", 16384, 160) ||
     ending_load_layer(1, "rikiishi/05e", "rikiishi/05f", "rikiishi/060", 10240, 32) ||
     load("rikiishi/064", credits_font, sizeof(credits_font), 1) ||
     load("rikiishi/065", credits_palette, sizeof(credits_palette), 0) ||
     load("rikiishi/066", ending_layers[2].tiles, 32768, 1) ||
     load("rikiishi/067", (u8 *)credits_panels, sizeof(credits_panels), 1) ||
     load("rikiishi/068", ending_layers[2].pal, 128, 0))
  port_task_fault("campaign credits artwork unavailable");
}

static void ending_begin_card(void)
{
 ending_frame = 0;
 campaign_phase = CAMPAIGN_END_CARD;
 if (ending_load_layer(0, "rikiishi/069", "rikiishi/06a", "rikiishi/06b", 4096, 32))
  port_task_fault("campaign end card artwork unavailable");
}

#include "frontend_campaign_rank.inc.c"

static int ending_keys(unsigned pressed)
{
 if(campaign_phase==CAMPAIGN_TOTAL_RANK){
  if(ending_frame>=RANK_SHAKE_END && (pressed&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START))){
   if(!port_campaign_progress_awards(ending_rank_cos,ending_rank_wall_flag)){
    ending_rank_save_failed=1;return 0;
   }
   return 4; /* main Battle Menu, not the completed campaign world map */
  }
  return 0;
 }
 if(campaign_phase==CAMPAIGN_CLEAR_SPLASH && ending_frame>=160 && (pressed&PAD_BUTTON_A)){
  ending_begin_epilogue();return 0;
 }
 if (campaign_phase == CAMPAIGN_EPILOGUE && !ending_scene_out && ending_frame >= 96 &&
     (pressed & PAD_BUTTON_A)) {
  if (campaign_visible() < strlen(campaign_text_pages[campaign_page])) {
   campaign_text_age(campaign_text_end() + 2);
  } else if (campaign_page + 1 < campaign_pages) {
   ++campaign_page;
   campaign_age = 0;
  } else if(ending_line+1<ending_scenes[ending_scene].count){
   ++ending_line;ending_select_line();
  } else {
   ending_frame=0;ending_scene_out=1;
   if(ending_scene+1==ARRAY_COUNT(ending_scenes))port_audio_music_fade(-1,0,ENDING_FADE);
  }
 }
 if (campaign_phase == CAMPAIGN_CREDITS && credits_skippable &&
     ending_frame >= ENDING_FADE && (pressed & (PAD_BUTTON_START | PAD_BUTTON_A))) {
  ending_frame = 0;
  campaign_phase = CAMPAIGN_CREDITS_OUT;
  port_audio_music_fade(-1,0,ENDING_FADE);
 }
 return 0;
}

static unsigned ending_music(void)
{
 if (campaign_phase == CAMPAIGN_CLEAR_SPLASH) return 56;
 if (campaign_phase == CAMPAIGN_RECAP || campaign_phase == CAMPAIGN_RECAP_OUT) return 42;
 if (campaign_phase <= CAMPAIGN_EPILOGUE_OUT) return ending_scenes[ending_scene].song;
 if (campaign_phase == CAMPAIGN_CREDITS ||
     (campaign_phase == CAMPAIGN_CREDITS_OUT && ending_frame < ENDING_FADE))
  return CAMPAIGN_STAFF_STREAM;
 return UINT32_MAX;
}

static void ending_advance(void)
{
 switch (campaign_phase) {
 case CAMPAIGN_CLEAR_SPLASH:
  if(++ending_frame>=160)ending_begin_epilogue();
  break;
 case CAMPAIGN_EPILOGUE:
  if(ending_scene_out){
   if(++ending_frame>=ENDING_FADE){
    if(ending_scene+1<ARRAY_COUNT(ending_scenes)){++ending_scene;ending_begin_epilogue();}
    else {campaign_ending_dialogue_active=0;ending_frame=0;campaign_phase=CAMPAIGN_EPILOGUE_OUT;}
   }
  }else if(ending_frame<96)++ending_frame;
  else campaign_text_age(campaign_age+1);
  break;
 case CAMPAIGN_EPILOGUE_OUT:
  if (++ending_frame >= ENDING_FADE) ending_begin_recap();
  break;
 case CAMPAIGN_RECAP:
  ending_advance_recap();
  break;
 case CAMPAIGN_RECAP_OUT:
  if(++ending_frame>=RECAP_END_FADE){port_map_editor_close();ending_begin_credits();}
  break;
 case CAMPAIGN_CREDITS:
  ++credits_scroll_frame;
  if (++ending_frame <= CREDITS_REVEAL) break;
  if (++credits_age >= credit_page_frames(&campaign_credit_pages[credits_page])) {
   credits_age = 0;
   if (credits_page + 1 == ARRAY_COUNT(campaign_credit_pages)) {
    credits_age = credit_page_frames(&campaign_credit_pages[credits_page]);
    ending_frame = 0;
    campaign_phase = CAMPAIGN_CREDITS_OUT;
    port_audio_music_fade(-1,0,ENDING_FADE);
   } else {
    ++credits_page;
   }
  }
  break;
 case CAMPAIGN_CREDITS_OUT:
  ++credits_scroll_frame;
  if (++ending_frame >= ENDING_FADE + CREDITS_STREAM_STOP) {
   ending_begin_card();
  }
  break;
 case CAMPAIGN_END_CARD:
  if (++ending_frame >= END_CARD_HOLD + ENDING_FADE * 2) {
   if (!port_campaign_progress_credits_seen())
    port_diagnostic("Could not persist campaign credits completion flag");
   port_audio_music_fade(-1,127,0);
   if(port_retail_save_enabled() && data_02290118.records[0].days && ending_begin_rank())break;
   campaign_phase = 4;
   campaign_map_age = CAMPAIGN_MAP_READY;
  }
  break;
 }
}

static void ending_render_lines(u32 *pixels, const CampaignCreditPage *page, int y_offset, int rotating, unsigned age)
{
 int height = 0;
 for (unsigned row = 0; row < ARRAY_COUNT(page->lines) && page->lines[row].text; ++row)
  height += 16 + (row && page->lines[row].kind == 2 ? 8 : 0);

 int y = (192 - height) / 2 + y_offset;
 int Ov005_CharToGlyphIndex(u32 ch);
 for (unsigned row = 0; row < ARRAY_COUNT(page->lines) && page->lines[row].text; ++row) {
  const CampaignCreditLine *line = &page->lines[row];
  const unsigned length = (unsigned)strlen(line->text);
  int x = (256 - (int)length * 8) / 2;
  if (row && line->kind == 2) y += 8;
  for (unsigned col = 0; col < length; ++col, x += 8) {
   unsigned glyph = Ov005_CharToGlyphIndex((u8)line->text[col]);
   if (line->kind == 2 || line->kind == 3) glyph += 64;
   unsigned offset = (glyph & 31) * 32 + (glyph & ~31u) * 64;
   /* Approximate the original per-glyph 3D Y rotation with projected width. */
   unsigned delay = row * CREDITS_ROW_DELAY;
   unsigned elapsed = age > delay ? age - delay : 0;
   if (!rotating || elapsed >= CREDITS_TURN) {
    sprite(pixels,x,y,8,8,credits_font + offset,credits_palette);
    sprite(pixels,x,y+8,8,8,credits_font + offset + 0x400,credits_palette);
   } else {
    /* G3_RotY precedes the translation of each quad, so the entire
     * line turns about screen centre. Cull its back face. */
    static const short cosine[25] = {-1567, -1253, -930, -601, -268, 67, 401, 733, 1060, 1380, 1690, 1989, 2276, 2546, 2800, 3035, 3249, 3442, 3612, 3758, 3879, 3973, 4041, 4082, 4096};
    int c=cosine[elapsed];
    int left=128+((x-128)*c)/4096;
    int right=128+((x+8-128)*c)/4096;
    int width=right-left;
    if (c>0 && width>0) for (int gy=0; gy<16; ++gy) for (int gx=0; gx<width; ++gx) {
     int sx=gx*8/width, px=left+gx, py=y+gy;
     unsigned at=offset+(gy>=8?0x400:0)+(gy&7)*4+sx/2;
     unsigned ink=(credits_font[at]>>((sx&1)*4))&15;
     if (ink && px>=0 && px<256 && py>=0 && py<192) pixels[py*256+px]=colour(credits_palette,ink);
    }
   }
  }
  y += 16;
 }
}

static int ending_draw_layer_at(u32 *pixels, unsigned layer, int scroll_y, unsigned alpha)
{
 const CampaignPictureLayer *art = &ending_layers[layer];
 if (port_text_bg(art->tiles,art->ts,art->map,2048,art->pal,sizeof(art->pal),
                  art->bpp,32,32,0,scroll_y,campaign_overlay)) return -1;
 for (unsigned i = 0; i < 256*192; ++i)
  if (campaign_overlay[i]) {
   if (alpha >= 16) pixels[i] = campaign_overlay[i];
   else if (alpha) {
    u32 src=campaign_overlay[i], dst=pixels[i], out=0xff000000;
    for (unsigned shift=0; shift<=16; shift+=8)
     out |= ((((src>>shift)&255)*alpha+((dst>>shift)&255)*(16-alpha))/16)<<shift;
    pixels[i]=out;
   }
  }
 return 0;
}
static int ending_draw_layer(u32 *pixels, unsigned layer)
{
 return ending_draw_layer_at(pixels,layer,0,16);
}

/* Ov005_ScrollStaffCreditsBackground builds the visible strip from four
 * 32-tile panels and repeats the first panel across the wrap seam. */
static int ending_draw_credit_strip(u32 *pixels)
{
 CampaignPictureLayer *art = &ending_layers[2];
 static u8 window[4096];
 unsigned scroll = 64 + credits_scroll_frame / 10;
 if (scroll >= 0x500) scroll = 0x100 + (scroll - 0x100) % 0x400;
 unsigned column_start = scroll / 8;
 for (unsigned row = 0; row < 8; ++row)
  for (unsigned col = 0; col < 33; ++col) {
   unsigned world_column = column_start + col;
   unsigned panel = world_column / 32;
   unsigned cell = (row + 16) * 32 + (col % 32) + (col / 32) * 1024;
   if (!panel || panel > 5) {
    window[cell * 2] = window[cell * 2 + 1] = 0;
    continue;
   }
   const u8 *source = &credits_panels[(panel - 1) % 4][row][world_column % 32 * 2];
   memcpy(window + cell * 2,source,2);
  }
 if (port_text_bg(art->tiles,32768,window,sizeof(window),art->pal,128,4,64,32,
                  scroll & 7,0,campaign_overlay)) return -1;
 for (unsigned i = 256*128; i < 256*192; ++i)
  if (campaign_overlay[i]) {
   u32 pixel=campaign_overlay[i];
   unsigned a=credits_scroll_frame<CREDITS_PALETTE_FADE?credits_scroll_frame:CREDITS_PALETTE_FADE;
   pixels[i]=0xff000000|(((pixel>>16&255)*a/CREDITS_PALETTE_FADE)<<16)|
    (((pixel>>8&255)*a/CREDITS_PALETTE_FADE)<<8)|((pixel&255)*a/CREDITS_PALETTE_FADE);
  }
 return 0;
}

static int ending_draw(u32 *pixels, int top)
{
 unsigned brightness = ENDING_FADE;
 campaign_fill(pixels,0,0,256,192,0xff000000);
 if(campaign_phase==CAMPAIGN_TOTAL_RANK)return ending_rank_draw(pixels,top);
 if(campaign_phase==CAMPAIGN_RECAP || campaign_phase==CAMPAIGN_RECAP_OUT){
  int result=recap_draw(pixels,top);
  if(!top)ending_advance();
  return result;
 }
 if(campaign_phase==CAMPAIGN_CLEAR_SPLASH){
  if(top){
   if(ending_draw_layer(pixels,1))return -1;
   unsigned reveal=ending_frame>96?ending_frame-96:0;
   if(reveal>64)reveal=64;
   if(ending_draw_layer_at(pixels,2,campaign_hard?-56:-64,reveal/4))return -1;
  }else if(ending_draw_layer_at(pixels,0,-8,16))return -1;
 } else if (campaign_phase <= CAMPAIGN_EPILOGUE_OUT) {
  if(top){if(ending_draw_layer(pixels,1)||ending_draw_layer_at(pixels,2,campaign_hard?-56:-64,16))return -1;}
  else if(ending_draw_dialogue(pixels))return -1;
 } else if (campaign_phase <= CAMPAIGN_CREDITS_OUT) {
  if (top) {
   if (ending_draw_layer(pixels,0)) return -1;
   unsigned reveal=credits_scroll_frame>ENDING_FADE?credits_scroll_frame-ENDING_FADE:0;
   if (reveal>ENDING_FADE) reveal=ENDING_FADE;
   if (reveal) {
    int left=ENDING_FADE-reveal;
    int scroll=-48*left*left/(ENDING_FADE*ENDING_FADE);
    if (ending_draw_layer_at(pixels,1,scroll,reveal*16/ENDING_FADE)) return -1;
   }
  } else if (ending_draw_credit_strip(pixels)) return -1;
  if (credits_scroll_frame >= CREDITS_REVEAL) {
   const CampaignCreditPage *page=&campaign_credit_pages[credits_page];
   unsigned hold=credit_hold_end(page);
   unsigned slide=credits_age>hold+CREDITS_COPY_HOLD?credits_age-hold-CREDITS_COPY_HOLD:0;
   if (slide>CREDITS_SLIDE_B) slide=CREDITS_SLIDE_B;
   if (top) {
    if (credits_age>=hold) ending_render_lines(pixels,page,256-(int)slide,0,0);
    else if (credits_page) ending_render_lines(pixels,&campaign_credit_pages[credits_page-1],-128,0,0);
   } else {
    int shift=slide>CREDITS_SLIDE_A?CREDITS_SLIDE_A:slide;
    ending_render_lines(pixels,page,-shift,credits_age<credit_turn_frames(page),credits_age);
   }
  }
 } else if (!top && ending_draw_layer(pixels,0)) return -1;

 if (campaign_phase == CAMPAIGN_EPILOGUE_OUT || campaign_phase == CAMPAIGN_CREDITS_OUT)
  brightness = ending_frame < ENDING_FADE ? ENDING_FADE - ending_frame : 0;
 else if(campaign_phase==CAMPAIGN_EPILOGUE){
  if(!top){if(ending_scene_out)brightness=ENDING_FADE-ending_frame;else if(ending_frame<ENDING_FADE && ending_scene)brightness=ending_frame;}
 }
 else if (ending_frame < ENDING_FADE)
  brightness = ending_frame;
 else if (campaign_phase == CAMPAIGN_END_CARD && ending_frame > END_CARD_HOLD + ENDING_FADE)
  brightness = END_CARD_HOLD + ENDING_FADE * 2 - ending_frame;

 if (brightness < ENDING_FADE)
  for (unsigned i = 0; i < 256*192; ++i) {
   unsigned pixel = pixels[i];
   unsigned red = (pixel >> 16 & 255) * brightness / ENDING_FADE;
   unsigned green = (pixel >> 8 & 255) * brightness / ENDING_FADE;
   unsigned blue = (pixel & 255) * brightness / ENDING_FADE;
   pixels[i] = 0xff000000 | red << 16 | green << 8 | blue;
  }
 /* The bottom render is the only clock, including in single-screen mode. */
 if (!top) ending_advance();
 return 0;
}

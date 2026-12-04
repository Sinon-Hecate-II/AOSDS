/* Original win/lose artwork and winning-CO quote screen, over the running
 * battle's player records. Only lower-screen drawing advances the clock. */
#include "native_presentation.h"
#include "match_state.h"

enum {
 RESULT_WHITE_FRAMES=32, RESULT_BLEND_FRAMES=64, RESULT_FADE_OUT=64, RESULT_FACE_FRAMES=18,
 RESULT_FACE_STAGGER=6, RESULT_QUOTE_DELAY=8, RESULT_QUOTE_SLIDE=16,
 RESULT_STATS_SLIDE=24, RESULT_SCORE_SLIDE=24, RESULT_DIGIT_STAGGER=4,
 RESULT_DIGIT_POP=8
};

enum ResultPage { RESULT_WIN_LOSE, RESULT_QUOTES, RESULT_STATS, RESULT_SCORE };
static struct {
 int active, winlose_closing, quotes_first;
 enum ResultPage page;
 unsigned age, draw_age, wall_age, wall_draw_age, last_keys, quote_count;
 unsigned winner, score[3], score_max, score_total;
 int score_rank, score_complete;
 unsigned stats_player, stats_page;
 unsigned stats_players[4], stats_player_count;
 unsigned sides[2][8], side_count[2];
 unsigned commanders[2], quotes[2], name_sizes[2];
 u8 portraits[2][0x4000], names[2][512], faces[2][8][1152];
 FrontBg papers[2];
} result_view;

void port_front_result_reset(void)
{
 result_view.active=0;
}

int port_front_result_scorecard(void)
{
 return result_view.active && result_view.page==RESULT_SCORE;
}

static int result_wallpaper_load(FrontBg *paper,unsigned co)
{
 u8 *data=NULL;
 size_t size,written,used;
 if (co>=CO_COUNT) co=0;
 const char *name=transition_wallpaper_paths[co];
 if (*name=='/') ++name;
 if (read_file(name,&data,&size)) return -1;
 paper->width=64;
 paper->height=32;
 paper->bpp=8;
 paper->ps=512;
 int failed=port_lz77(data,size,paper->tiles,sizeof(paper->tiles),&written,&used);
 paper->ts=written;
 unsigned map_offset=transition_wallpaper_maps[co];
 unsigned palette_offset=transition_wallpaper_palettes[co];
 if (!failed && map_offset<size)
  failed=port_lz77(data+map_offset,size-map_offset,paper->map,sizeof(paper->map),&written,&used);
 else failed=1;
 if (palette_offset+512>size) failed=1;
 if (!failed) memcpy(paper->palette,data+palette_offset,512);
 free(data);
 return failed?-1:0;
}

static int result_load_portrait(unsigned slot,unsigned id)
{
 char path[64];
 unsigned co=id&CO_ID_MASK;
 if (!co) return 0;
 snprintf(path,sizeof(path),"syogun/%s",result_portrait_files[co]);
 if (load(path,result_view.portraits[slot],0x3600,1)) return -1;
 memcpy(result_view.names[slot],result_names[co],result_name_sizes[co]);
 result_view.name_sizes[slot]=result_name_sizes[co];
 return 0;
}

static void result_begin_quotes(void);

int port_front_result_start(unsigned winning_player)
{
 if (!loaded && port_front_init()) return -1;
 memset(&result_view,0,sizeof(result_view));
 result_view.last_keys=UINT32_MAX;
 result_view.winner=winning_player;
 unsigned team=winning_player?MAP_STATE->players[winning_player].team:UINT32_MAX;
 for (unsigned player=1;player<=MAP_STATE->unk_1c4->playerCount;++player) {
  const Player *record=&MAP_STATE->players[player];
  if (!record->controller) continue;
  if (result_view.stats_player_count<4)
   result_view.stats_players[result_view.stats_player_count++]=player;
  unsigned side=winning_player && record->team==team?0:1;
  const unsigned co[]={record->front.id,record->back.id};
  for (unsigned i=0;i<2;++i) {
   if (!(co[i]&CO_ID_MASK)) continue;
   unsigned n=result_view.side_count[side]++;
   result_view.sides[side][n]=co[i];
   char path[64];
   snprintf(path,sizeof(path),"syogun/%s",
            (side?result_sad_files:result_happy_files)[co[i]&CO_ID_MASK]);
   if (load(path,result_view.faces[side][n],1152,1)) return -1;
  }
 }
 /* Retail Battle_ShowResult prefers the last surviving human on a winning
  * Versus team (or the last AI if no humans participate). If all humans
  * lost to CPU players, there is no winning-CO quote presentation. */
 unsigned quote_player=winning_player;
 if (MAP_STATE->gameMode==GAME_MODE_VERSUS && winning_player) {
  unsigned humans=0,human_winner=0,ai_winner=0;
  for (unsigned p=1;p<=MAP_STATE->unk_1c4->playerCount;++p) {
   const Player *r=&MAP_STATE->players[p];
   if (r->controller==PLAYER_CONTROLLER_HUMAN) ++humans;
   if (!r->controller || r->defeated || r->team!=team) continue;
   if (r->controller==PLAYER_CONTROLLER_HUMAN) human_winner=p;
   else ai_winner=p;
  }
  quote_player=humans?human_winner:ai_winner;
 }
 if (quote_player) {
  const Player *record=&MAP_STATE->players[quote_player];
  result_view.commanders[0]=record->front.id;
  result_view.commanders[1]=record->back.id;
  result_view.quote_count=record->back.id?2:record->front.id?1:0;
  if (MAP_STATE->gameMode==GAME_MODE_CAMPAIGN && winning_player!=1)
   result_view.quote_count=0;
  for (unsigned i=0;i<result_view.quote_count;++i)
   if (result_load_portrait(i,result_view.commanders[i])) return -1;
  if (result_wallpaper_load(&result_view.papers[0],record->front.id&CO_ID_MASK) ||
      result_wallpaper_load(&result_view.papers[1],(record->back.id?record->back.id:record->front.id)&CO_ID_MASK))
   return -1;
 }
 result_view.active=1;
 result_view.quotes_first=MAP_STATE->gameMode==GAME_MODE_VERSUS;
 if (result_view.quotes_first && result_view.quote_count) result_begin_quotes();
 return 0;
}

static void result_begin_quotes(void)
{
 u32 Co_GetPairWinQuote(int,int,int,int);
 u32 Co_PickWinQuote(int);
 u32 Rng_Next(void);
 unsigned first=result_view.commanders[0]&CO_ID_MASK;
 unsigned second=result_view.commanders[1]&CO_ID_MASK;
 unsigned pick=Rng_Next()%2;
 result_view.quotes[0]=second?Co_GetPairWinQuote(first,second,0,pick):Co_PickWinQuote(first);
 if (second) result_view.quotes[1]=Co_GetPairWinQuote(first,second,1,pick);
 result_view.page=RESULT_QUOTES;
 result_view.age=0;
}

static unsigned result_portrait_duration(void)
{
 unsigned portraits=result_view.side_count[0]>result_view.side_count[1]?
  result_view.side_count[0]:result_view.side_count[1];
 return portraits?RESULT_FACE_FRAMES+(portraits-1)*RESULT_FACE_STAGGER:0;
}

static unsigned result_winlose_ready(void)
{
 return RESULT_WHITE_FRAMES+RESULT_BLEND_FRAMES+result_portrait_duration()+
  (MAP_STATE->gameMode==GAME_MODE_SURVIVAL?13:0);
}

static void result_begin_score(void)
{
 int BattleScore_Speed(int player);
 int BattleScore_Power(int player);
 int BattleScore_Technique(int player);
 int Score_ToRank(int points);
 int Player_GetCurrentOrFirstInGame(void);
 if (result_view.winner==1) {
  int player=Player_GetCurrentOrFirstInGame();
  result_view.score[0]=BattleScore_Speed(player);
  result_view.score[1]=BattleScore_Power(player);
  result_view.score[2]=BattleScore_Technique(player);
 }
 for (unsigned row=0;row<3;++row) {
  unsigned score=result_view.score[row];
  result_view.score_total+=score;
  if (score>result_view.score_max) result_view.score_max=score;
 }
 result_view.score_rank=Score_ToRank(result_view.score_total);
 result_view.score_complete=result_view.winner!=1;
 result_view.page=RESULT_SCORE;
 result_view.age=0;
}

static unsigned result_score_pop_frames(void)
{
 unsigned digits=result_view.score_total>=100?3:result_view.score_total>=10?2:1;
 return RESULT_DIGIT_POP+(digits-1)*RESULT_DIGIT_STAGGER;
}

static void result_tick_score(void)
{
 if (result_view.score_complete) return;
 ++result_view.age;
 unsigned end=RESULT_SCORE_SLIDE+result_view.score_max;
 if (result_view.age>RESULT_SCORE_SLIDE && result_view.age<=end &&
     (result_view.age&1)==0) {
  void Sound_PlaySe(u32 sound);
  Sound_PlaySe(0x1000c);
 }
 if (result_view.age>=end+result_score_pop_frames()) result_view.score_complete=1;
}

int port_front_result_score_ready(void)
{
 return result_view.score_complete;
}

static void result_draw_digit(u32 *pixels,int x,int y,unsigned digit,int phase)
{
 const u8 *tiles=result_point_digits+digit*128;
 if (phase<0 || phase>=RESULT_DIGIT_POP) {
  sprite(pixels,x,y,16,16,tiles,result_point_palette);
  return;
 }
 int size=Math_Ease(4,32,16,phase,RESULT_DIGIT_POP);
 int margin=(size-16)/2;
 for (int row=0;row<size;++row) {
  int py=y+row-margin;
  if (py<0 || py>=192) continue;
  for (int col=0;col<size;++col) {
   int px=x+col-margin,sx=col*16/size,sy=row*16/size;
   if (px<0 || px>=256) continue;
   unsigned at=((sy/8)*2+sx/8)*32+(sy&7)*4+(sx&7)/2;
   unsigned ink=(tiles[at]>>((sx&1)*4))&15;
   if (ink) pixels[py*256+px]=colour(result_point_palette,ink);
  }
 }
}

void port_front_result_draw_score(u32 *pixels)
{
 static const char *const labels[]={"Speed","Power","Technique"};
 static const char *const ranks[]={"C","B","A","S"};
 unsigned age=result_view.age;
 int slide=0;
 if (age<RESULT_SCORE_SLIDE && !result_view.score_complete)
  slide=Math_Ease(4,-168,0,age,RESULT_SCORE_SLIDE);
 unsigned step=age>RESULT_SCORE_SLIDE?age-RESULT_SCORE_SLIDE:0;
 unsigned tally=0;
 for (unsigned row=0;row<ARRAY_COUNT(labels);++row) {
  unsigned points=result_view.score[row];
  unsigned shown=result_view.score_complete || step>=points?points:step;
  tally+=shown;
  int y=60+(int)row*20;
  char value[16];
  snprintf(value,sizeof(value),"%u pts",shown);
  port_ui_text(pixels,16+slide,y,labels[row],0xffc6d3df);
  port_ui_text(pixels,168+slide,y,value,0xfffaf4df);
 }
 port_ui_text(pixels,16+slide,120,"Total",0xffc6d3df);
 char digits[16];
 int count=snprintf(digits,sizeof(digits),"%u",tally);
 int pop=(int)step-(int)result_view.score_max;
 for (int digit=0;digit<count;++digit) {
  int x=200+slide+12*(digit-count+1);
  int phase=result_view.score_complete?-1:pop-digit*RESULT_DIGIT_STAGGER;
  result_draw_digit(pixels,x,117,(unsigned)(digits[digit]-'0'),phase);
 }
 if (result_view.score_complete) {
  port_ui_text(pixels,16,140,"Rank",0xffc6d3df);
  port_ui_text(pixels,168,140,ranks[result_view.score_rank-2],0xfffaf4df);
 }
}

int port_front_result_input(unsigned held)
{
 if (!result_view.active) return 0;
 if (result_view.page==RESULT_SCORE) result_tick_score();
 unsigned pressed=held&~result_view.last_keys;
 result_view.last_keys=held;
 if (result_view.page==RESULT_STATS && result_view.age>=RESULT_STATS_SLIDE) {
  unsigned count=result_view.stats_player_count;
  if (count && (pressed&PAD_KEY_RIGHT)) result_view.stats_player=(result_view.stats_player+1)%count;
  if (count && (pressed&PAD_KEY_LEFT)) result_view.stats_player=(result_view.stats_player+count-1)%count;
  if (pressed&PAD_KEY_DOWN) result_view.stats_page=1;
  if (pressed&PAD_KEY_UP) result_view.stats_page=0;
 }
 if (!(pressed&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START))) return 0;
 if (result_view.page==RESULT_WIN_LOSE) {
  if (!result_view.winlose_closing && result_view.age>=result_winlose_ready()) {
   if (MAP_STATE->gameMode==GAME_MODE_SURVIVAL) return 1;
   result_view.winlose_closing=1;
   result_view.age=0;
  }
  return 0;
 }
 if (result_view.page==RESULT_QUOTES && result_view.age<RESULT_QUOTE_DELAY+RESULT_QUOTE_SLIDE) return 0;
 if (result_view.page==RESULT_STATS && result_view.age<RESULT_STATS_SLIDE) return 0;
 if (result_view.page==RESULT_SCORE && !result_view.score_complete) {
  result_view.score_complete=1;
  return 0;
 }
 if (result_view.page==RESULT_QUOTES) {
  result_view.page=result_view.quotes_first?RESULT_WIN_LOSE:RESULT_STATS;
  result_view.age=0;
  return 0;
 }
 if ((MAP_STATE->gameMode==GAME_MODE_CAMPAIGN || MAP_STATE->gameMode==GAME_MODE_WAR_ROOM) && result_view.page==RESULT_STATS) {
  result_begin_score();
  return 0;
 }
 return 1;
}

static void result_overlay(u32 *pixels,const u32 *overlay,unsigned foreground,unsigned background)
{
 for (unsigned i=0;i<256*192;++i)
  if (overlay[i]) pixels[i]=entry_mix(overlay[i],pixels[i],foreground,background);
}

static void result_next_button(u32 *pixels)
{
 sprite(pixels,224,160,32,32,common_controls+1024,common_palette);
}

/* WinLoseScreen_OpenPanel / ShowSurvivalStats: the original 26x8
 * striped window, map name and two mode-specific budget rows. Native
 * records commit after acknowledgement, so preview the exact original
 * cost subtraction without mutating the run or publishing it twice. */
static void result_stats_number(u32 *pixels,int x,int y,unsigned value);
static void result_survival_number(u32 *pixels,int y,unsigned mode,unsigned value)
{
 if(mode%3==0){
  result_stats_number(pixels,184,y,value/3600);
  selector_map_name(pixels,192,y,8,":",0);
  sprite(pixels,200,y,8,16,result_stats_digits+(value/600%6)*64,ui_palette);
  sprite(pixels,208,y,8,16,result_stats_digits+(value/60%10)*64,ui_palette);
 }else if(mode%3==1){
  result_stats_number(pixels,200,y,value);
  selector_map_name(pixels,208,y,12,Text_Get(0x79000004),0);
 }else result_stats_number(pixels,208,y,value);
}
static void result_survival_panel(u32 *pixels,unsigned age)
{
 unsigned begin=RESULT_WHITE_FRAMES+RESULT_BLEND_FRAMES+result_portrait_duration();
 if(age<begin)return;
 unsigned phase=age-begin;if(phase>12)phase=12;
 design_striped_window(pixels,(14-(int)phase)*8,112,phase*2+2,8);
 if(phase<12)return;
 unsigned mode=port_survival_course_mode();
 int Survival_GetMapCost(int mode);
 unsigned cost=Survival_GetMapCost(mode),left=port_survival_remaining();
 left=result_view.winner==1 && left>cost?left-cost:0;
 unsigned used=mode%3==0?MAP_STATE->players[1].playTimeFrames:
               mode%3==1?MAP_STATE->players[1].unk_04:MAP_STATE->day;
 static const unsigned used_text[]={0x79000006,0x7900000c,0x79000009};
 static const unsigned left_text[]={0x79000007,0x7900000d,0x7900000a};
 const char *Map_GetCurrentName(void);
 selector_map_name(pixels,24,120,88,Map_GetCurrentName(),0);
 selector_map_name(pixels,112,120,56,Text_Get(used_text[mode%3]),0);
 selector_map_name(pixels,112,136,56,Text_Get(left_text[mode%3]),0);
 result_survival_number(pixels,120,mode,used);
 result_survival_number(pixels,136,mode,left);
}

/* The original wallpaper spans both screens, not two copies at the same
 * scroll position. Keep the phase coherent across the two renders. */
static int result_wall_draw(u32 *pixels,int upper)
{
 unsigned scroll=(result_view.wall_draw_age/2+(upper?0:192))%320;
 if(port_text_bg(map_wall.tiles,map_wall.ts,map_wall.map,sizeof(map_wall.map),
                 map_wall.palette,map_wall.ps,4,32,64,0,scroll,pixels))return -1;
 for(unsigned i=0;i<256*192;++i)if(!pixels[i])pixels[i]=colour(map_wall.palette,0);
 return 0;
}

static int result_winlose_draw(u32 *pixels,int upper)
{
 const u8 *map=upper?result_win_map:result_lose_map;
 if (result_view.quotes_first ? result_wall_draw(pixels,upper) :
     port_text_bg(map_wall.tiles,map_wall.ts,map_wall.map,sizeof(map_wall.map),
                  map_wall.palette,map_wall.ps,4,32,64,0,
                  (result_view.age/2)%320,pixels)) return -1;
 if (port_text_bg(result_winlose_tiles,sizeof(result_winlose_tiles),map,sizeof(result_win_map),
                  result_winlose_palette,sizeof(result_winlose_palette),4,
                  32,32,0,0,scratch)) return -1;
 unsigned age=result_view.draw_age;
 int blend=(int)age-RESULT_WHITE_FRAMES;
 if (result_view.winlose_closing) {
  int fade=(int)age-(int)result_portrait_duration();
  if (fade<0) fade=0;
  result_overlay(pixels,scratch,Math_Ease(1,9,0,fade,RESULT_FADE_OUT),
                 Math_Ease(1,9,16,fade,RESULT_FADE_OUT));
 } else if (blend>=RESULT_BLEND_FRAMES) result_overlay(pixels,scratch,9,9);
 else if (blend>0) result_overlay(pixels,scratch,
  blend==1?1:Math_Ease(4,2,9,blend,RESULT_BLEND_FRAMES),
  Math_Ease(4,16,9,blend,RESULT_BLEND_FRAMES));

 unsigned side=upper?0:1;
 for (unsigned i=0;i<result_view.side_count[side];++i) {
  int elapsed=blend-RESULT_BLEND_FRAMES-(int)i*RESULT_FACE_STAGGER;
  int slide=0;
  if (result_view.winlose_closing) {
   elapsed=(int)age-(int)i*RESULT_FACE_STAGGER;
   if (elapsed>=RESULT_FACE_FRAMES) continue;
   if (elapsed>0) slide=-Math_Ease(1,0,upper?240:256,elapsed,RESULT_FACE_FRAMES);
  } else {
   if (elapsed<0) continue;
   if (elapsed<RESULT_FACE_FRAMES) slide=Math_Ease(4,256,0,elapsed,RESULT_FACE_FRAMES);
  }
  int x=upper?24+(int)i*32+slide:232-(int)i*32-slide;
  unsigned co=result_view.sides[side][i];
  const u8 *palette=co&CO_CLONE?campaign_clone_palettes[co&CO_ID_MASK]:port_co_palettes[co&CO_ID_MASK];
  campaign_cells(pixels,result_view.faces[side][i],1152,palette,
                 result_face_cells,0,x,upper?144:0,256,!upper);
 }
 if (!upper && MAP_STATE->gameMode==GAME_MODE_SURVIVAL) result_survival_panel(pixels,age);
 if (!upper && !result_view.winlose_closing && age>=result_winlose_ready()) result_next_button(pixels);
 return 0;
}

/* Presentation-only particles. Derive positions from scene time so drawing
 * another screen cannot advance or consume the battle's RNG. */
static void result_confetti(u32 *pixels,unsigned elapsed)
{
 static const u32 colours[]={0xffeb444e,0xffffd95c,0xff4a83ec,0xff53bc89};
 for (unsigned piece=0;piece<36;++piece) {
  int time=(int)elapsed-(int)(piece*11%48);
  if (time<0 || time>=120) continue;
  int x=(int)(piece*73%248)+((int)(piece%5)-2)*time/4;
  int y=-5+time*(2+(int)(piece%4))/2;
  int width=1+((time/3+(int)piece)%4);
  u32 colour=colours[piece%ARRAY_COUNT(colours)];
  for (int row=0;row<3;++row)
   for (int col=0;col<width;++col)
    if (x+col>=0 && x+col<256 && y+row>=0 && y+row<192)
     pixels[(y+row)*256+x+col]=colour;
 }
}

static int result_victory_draw(u32 *pixels,int upper)
{
 unsigned age=result_view.draw_age;
 unsigned motion=age>RESULT_QUOTE_DELAY?age-RESULT_QUOTE_DELAY:0;
 if (motion>RESULT_QUOTE_SLIDE) motion=RESULT_QUOTE_SLIDE;
 /* Retail keeps the partner wallpaper on top and lead on the touch screen.
  * Matched against the full decoded Jake/Rachel wallpaper maps in melonDS:
  * the visible result crop begins at (0,0), not the native x=64 offset. */
 FrontBg *paper=&result_view.papers[upper?1:0];
 if (port_text_bg(paper->tiles,paper->ts,paper->map,sizeof(paper->map),
                  paper->palette,paper->ps,8,64,32,result_view.quotes_first?0:64,0,pixels)) return -1;
 if (upper) {
  const u8 *maps[]={result_lion_map,result_unicorn_map};
  for (unsigned i=0;i<2;++i) {
   if (port_text_bg(result_lion_tiles,sizeof(result_lion_tiles),maps[i],sizeof(result_lion_map),
                    result_lion_palette,sizeof(result_lion_palette),4,
                    32,32,0,4,scratch)) return -1;
   for (unsigned j=0;j<256*192;++j) if (scratch[j]) pixels[j]=scratch[j];
  }
  if (age>=RESULT_QUOTE_DELAY+RESULT_QUOTE_SLIDE)
   result_confetti(pixels,age-RESULT_QUOTE_DELAY-RESULT_QUOTE_SLIDE);
  /* SpriteFont_QueueChar uses the VICTORY! alphabet and 16-pixel I/!. */
  const char *title="VICTORY!";
  int x=16;
  for (unsigned i=0;i<8;++i) {
   sprite(pixels,x,80,32,32,result_caption_tiles+i*512,result_caption_palette);
   x+=(title[i]=='I' || title[i]=='!')?16:32;
  }
  return 0;
 }
 int slide=Math_Ease(4,256,0,motion,RESULT_QUOTE_SLIDE);
 int panel_slide=Math_Ease(4,168,0,motion,RESULT_QUOTE_SLIDE);
 if (!dual_layout && age>=RESULT_QUOTE_DELAY+RESULT_QUOTE_SLIDE)
  result_confetti(pixels,age-RESULT_QUOTE_DELAY-RESULT_QUOTE_SLIDE);
 for (unsigned i=0;i<result_view.quote_count;++i) {
  unsigned co=result_view.commanders[i];
  const u8 *palette=co&CO_CLONE?campaign_clone_palettes[co&CO_ID_MASK]:port_co_palettes[co&CO_ID_MASK];
  campaign_cells(pixels,result_view.portraits[i],0x3600,palette,
                 result_portrait_cells,0,i?192-slide:64+slide,128,256,i!=0);
 }
 for (unsigned i=0;i<result_view.quote_count;++i) {
  int y=(result_view.quote_count==2?100+(int)i*40:140)+panel_slide;
  if (y>=192) continue;
  campaign_cells(pixels,result_view.names[i],result_view.name_sizes[i],result_name_palette,
                 result_name_cells,0,96,y-12,256,0);
  if (result_view.quotes_first) {
   /* WinQuote_Init draws the original 32x4 tile panel at row 12/17.
    * The visible outline is inset by four pixels inside the frame tiles. */
   selector_window(pixels,0,y-4,32,4);
   if (!panel_slide) {
    const u8 *text=(const u8 *)Text_Get(result_view.quotes[i]);
    char line[128]; unsigned used=0, width=0, row=0;
    extern u8 Ov000_gGlyphWidths[];
    for (unsigned n=0;text && *text && n<256 && row<2;++n) {
     unsigned ch=*text++;
     if(ch==13 || ch==14 || (ch>=32 && (width+Ov000_gGlyphWidths[ch]+1>240 || used==sizeof(line)-1))) {
      line[used]=0;selector_map_name(pixels,8,y+4+(int)row*16,240,line,0);
      ++row;used=width=0;
     }
     if(ch>=32 && row<2){line[used++]=(char)ch;width+=Ov000_gGlyphWidths[ch]+1;}
    }
    if(used && row<2){line[used]=0;selector_map_name(pixels,8,y+4+(int)row*16,240,line,0);}
   }
  } else {
   selector_window(pixels,4,y,31,3);
   if (!panel_slide) clipped_name(pixels,8,y+4,240,Text_Get(result_view.quotes[i]),0xff101010);
  }
 }
 if (!panel_slide) result_next_button(pixels);
 return 0;
}

uint32_t port_front_result_music(void)
{
 BOOL CoExp_IsSpecialMission(void);
 return CoExp_IsSpecialMission()?21:20;
}

/* ResultStats_DrawCount uses icon 193 and the 140–149 OBJ digit set. */
static void result_stats_count(u32 *pixels,int x,int y,unsigned count)
{
 if(count>99)count=99;
 port_front_icon(pixels,193,x+2,y+7);
 if(count>=10){
  unsigned digit=count/10;
  port_front_icon(pixels,140+digit,x+11+(digit>=1 && digit<=3),y+1);
 }
 unsigned digit=count%10;
 port_front_icon(pixels,140+digit,x+19+(digit>=1 && digit<=3),y+1);
}

static void result_stats_units(u32 *pixels,unsigned player,const Player *record)
{
 const u8 *const unit_grid = art_data_0215a51c_u8;
 extern u16 gArmyPalettes[][16];
 u8 *UnitIcons_GetTiles(void);
 int Player_GetUnitIconTile(int,int);
 const u8 *counts=result_view.stats_page?record->unitsLost:record->unitsBuilt;
 unsigned army=record->armyColour;
 port_ui_text(pixels,32,32,Text_Get(0x7a0001c6+result_view.stats_page),0xff101010);
 for(unsigned cell=0;cell<ARRAY_COUNT(art_data_0215a51c_u8);++cell){
  unsigned type=unit_grid[cell];
  if(!type || type>=UNIT_TYPE_COUNT || !counts[type])continue;
  int x=25+(int)(cell%4)*54,y=48+(int)(cell/4)*16;
  int tile=Player_GetUnitIconTile(player,type);
  if(army>=1 && army<=5 && tile>=0 && tile+4<=136)
   sprite(pixels,x,y,16,16,UnitIcons_GetTiles()+tile*32,(const u8 *)gArmyPalettes[army-1]);
  result_stats_count(pixels,x+16,y,counts[type]);
 }
}

/* Number_Draw places digits right-to-left on the 8px BG tile grid. */
static void result_stats_number(u32 *pixels,int x,int y,unsigned value)
{
 do {
  sprite(pixels,x,y,8,16,result_stats_digits+(value%10)*64,ui_palette);
  x-=8;
  value/=10;
 } while(value);
}

static void result_stats_totals(u32 *pixels,unsigned player,const Player *record)
{
 const unsigned commanders[]={record->front.id,record->back.id};
 const u8 *port_co_small_face(unsigned);
 for(unsigned i=0;i<ARRAY_COUNT(commanders);++i){
  unsigned co=commanders[i]&CO_ID_MASK;
  if(!co || co>=CO_COUNT)continue;
  int x=24+(int)i*108;
  const u8 *face=port_co_small_face(co);
  const u8 *palette=commanders[i]&CO_CLONE?campaign_clone_palettes[co]:port_co_palettes[co];
  sprite(pixels,x,40,32,16,face,palette);
  sprite(pixels,x+32,40,16,8,face+256,palette);
  sprite(pixels,x+32,48,16,8,face+320,palette);
  campaign_cells(pixels,result_names[co],result_name_sizes[co],result_name_palette,
                 result_name_cells,0,x+50,41,256,0);
 }
 const unsigned totals[]={record->unitCount,record->unk_04,record->damageTaken};
 for(unsigned row=0;row<ARRAY_COUNT(totals);++row){
  int y=56+(int)row*16;
  port_ui_text(pixels,40,y,Text_Get(0x7a0001c3+row),0xff101010);
  result_stats_number(pixels,208,y,totals[row]);
 }

 /* Original property blocks and positions from ResultStats_DrawSubScreen. */
 static const unsigned terrain[]={TERRAIN_BASE,TERRAIN_AIRPORT,TERRAIN_PORT,TERRAIN_CITY,TERRAIN_COM_TOWER};
 unsigned counts[ARRAY_COUNT(terrain)]={0};
 unsigned width=MAP_STATE->unk_1c4->mapWidth,height=MAP_STATE->unk_1c4->mapHeight;
 for(unsigned y=0;y<height;++y)for(unsigned x=0;x<width;++x){
  unsigned tile=MAP_STATE->mapTiles->tiles[MAP_STATE->mapTiles->rowStart[y]+x];
  if(MAP_TILE_OWNER(tile)!=player)continue;
  for(unsigned i=0;i<ARRAY_COUNT(terrain);++i)counts[i]+=MAP_TILE_TERRAIN(tile)==terrain[i];
 }
 unsigned army=record->armyColour;
 /* property_palettes is a pointer alias, not the palette array. Its
  * sizeof was only 4/8 bytes and suppressed every result property sprite. */
 if(!army || (army+7)*32>sizeof(art_data_0214d19c_u8))return;
 const u8 *palette=property_palettes+(army+6)*32;
 for(unsigned i=0;i<ARRAY_COUNT(terrain);++i){
  int x=40+(int)(i%3)*68,y=i<3?102:136;
  sprite(pixels,x,y,16,32,property_pictures+terrain[i]*256,palette);
  result_stats_count(pixels,x+16,y+16,counts[i]);
 }
}

/* Reuse the blue retail menu arrow for each available direction. */
static void result_stats_arrow(u32 *pixels,int x,int y,unsigned turns)
{
 const u8 *tiles=tp_icons2+52*32;
 for(unsigned row=0;row<16;++row)for(unsigned col=0;col<16;++col){
  unsigned sx=col,sy=row;
  for(unsigned turn=0;turn<turns;++turn){
   unsigned previous_x=sx;
   sx=15-sy;
   sy=previous_x;
  }
  unsigned offset=((sy/8)*2+sx/8)*32+(sy%8)*4+(sx%8)/2;
  unsigned ink=(tiles[offset]>>((sx&1)*4))&15;
  if(ink)pixels[(y+row)*256+x+col]=colour(common_palette,ink);
 }
}

static int result_stats_draw(u32 *pixels,int upper)
{
 static u32 layer[256*192];
 const u8 *map=upper?result_stats_sub_map:result_stats_main_map;
 if((result_view.quotes_first?result_wall_draw(pixels,upper):map_background(pixels,upper)) ||
    port_text_bg(map_frame_tiles,sizeof(map_frame_tiles),map,sizeof(result_stats_main_map),
                 ui_palette,sizeof(ui_palette),4,32,32,0,0,layer))return -1;
 if(!result_view.stats_player_count)return 0;

 unsigned player=result_view.stats_players[result_view.stats_player];
 const Player *record=&MAP_STATE->players[player];
 int y=upper?24:16;
 char day[12];
 snprintf(day,sizeof(day),"%u",(unsigned)MAP_STATE->day);
 const char *Map_GetCurrentName(void);
 clipped_name(layer,64,y,120,Map_GetCurrentName(),0xff101010);
 port_front_icon(layer,record->armyColour+74,24,y);
 port_ui_text(layer,203-8*(int)strlen(day),y,Text_Get(0xc00000ad),0xff101010);
 result_stats_number(layer,224,y,MAP_STATE->day);
 if(upper)result_stats_totals(layer,player,record);
 else result_stats_units(layer,player,record);

 unsigned offset=result_view.draw_age<RESULT_STATS_SLIDE?
  Math_Ease(4,256,0,result_view.draw_age,RESULT_STATS_SLIDE):0;
 for(unsigned row=0;row<192;++row)
  for(unsigned col=0;col+offset<256;++col)
   if(layer[row*256+col])pixels[row*256+col+offset]=layer[row*256+col];
 if(!upper && !offset){
  if(result_view.stats_player>0)result_stats_arrow(pixels,4,88,3);
  if(result_view.stats_player+1<result_view.stats_player_count)
   result_stats_arrow(pixels,236,88,1);
  if(result_view.stats_page)result_stats_arrow(pixels,120,4,2);
  else result_stats_arrow(pixels,120,158,0);
  result_next_button(pixels);
 }
 return 0;
}

int port_front_result_draw(u32 *pixels,int upper)
{
 if (!result_view.active || result_view.page==RESULT_SCORE) return 0;
 if (!upper) {
  if (result_view.winlose_closing &&
      result_view.age>=result_portrait_duration()+RESULT_FADE_OUT) {
   result_view.winlose_closing=0;
   if (result_view.quote_count && !result_view.quotes_first) result_begin_quotes();
   else {
    result_view.page=RESULT_STATS;
    result_view.age=0;
   }
  }
  result_view.draw_age=result_view.age;
  result_view.wall_draw_age=result_view.wall_age++;
 }
 int failed=result_view.page==RESULT_WIN_LOSE?
   result_winlose_draw(pixels,upper):result_view.page==RESULT_QUOTES?
   result_victory_draw(pixels,upper):result_stats_draw(pixels,upper);
 if (failed) {
  port_task_fault("result screen graphics could not be rendered");
  return -1;
 }
 if (result_view.page==RESULT_WIN_LOSE && !result_view.winlose_closing &&
     result_view.draw_age<RESULT_WHITE_FRAMES) {
  unsigned visible=result_view.draw_age/2;
  for (unsigned i=0;i<256*192;++i)
   pixels[i]=entry_mix(pixels[i],0xffffffff,visible,16-visible);
 }
 if (!upper) ++result_view.age;
 return 1;
}

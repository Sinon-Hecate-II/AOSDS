static unsigned campaign_occupied,campaign_slot,campaign_slot_mask;
static unsigned campaign_suspends[SAVE_PROFILE_COUNT];
static int campaign_continue,campaign_new_hard,campaign_difficulty;
static void build_page(unsigned number);

static void campaign_slots_refresh(void)
{
 campaign_occupied=0;
 for(unsigned profile=0;profile<SAVE_PROFILE_COUNT;++profile){
  campaign_suspends[profile]=port_battle_save_map_for_profile(1,profile);
  PortCampaignProfileState state=port_campaign_profile_state(profile);
  if(campaign_suspends[profile] || state!=PORT_CAMPAIGN_PROFILE_EMPTY)
   campaign_occupied|=1u<<profile;
 }
}

static int campaign_slot_confirm(void)
{
 if(!(campaign_slot_mask&(1u<<campaign_slot)))return 0;
 if(campaign_slot!=port_campaign_active_profile() || port_retail_save_enabled()){
  if(!port_play_counters_save())return 0;
  port_retail_progress_load(campaign_slot);
  port_play_counters_load();
  port_campaign_progress_open(campaign_slot);
 }
 if(!campaign_continue){
  data_02290118=(Unk_02290118){0};
  data_02290118.hardMode=campaign_new_hard;
 }
 campaign_hard=data_02290118.hardMode!=0;
 /* Retail checks the Ending header before any suspend record. */
 if(campaign_continue && port_retail_save_enabled() && data_02290118.unk_04==0xff){
  if(campaign_begin())port_task_fault("campaign ending resources unavailable");
  else {screen=PORT_FRONT_CAMPAIGN;ending_begin();}
  return 0;
 }
 if(campaign_continue && campaign_suspends[campaign_slot]){
  port_battle_save_select(1);
  return 2;
 }
 if(campaign_begin())port_task_fault("campaign front resources unavailable");
 else screen=PORT_FRONT_CAMPAIGN;
 return 0;
}

static void campaign_slots_open(int resume,int hard)
{
 campaign_continue=resume;
 campaign_new_hard=hard;
 unsigned all_slots=(1u<<SAVE_PROFILE_COUNT)-1;
 campaign_slot_mask=resume?campaign_occupied:all_slots&~campaign_occupied;
 if(!campaign_slot_mask)return;
 campaign_slot=port_campaign_active_profile();
 while(!(campaign_slot_mask&(1u<<campaign_slot)))
  campaign_slot=(campaign_slot+1)%SAVE_PROFILE_COUNT;
 if(!campaign_occupied){
  launch_pending=campaign_slot_confirm();
  return;
 }
 MainMenu_StartPageFlip(10,1);
}

/* MainMenu_BuildPage10 uses title 1 and entry kinds 31 through 33.
 * Availability comes from the native/retail profile readers already used
 * by Continue. The texture producer receives the original page structure. */
static void campaign_slots_build(void)
{
 MainMenu_BuildPage10();
 for(unsigned slot=0;slot<SAVE_PROFILE_COUNT;++slot){
  page.entries[slot].hidden=!(campaign_slot_mask&(1u<<slot));
 }
 screen=PORT_FRONT_CAMPAIGN_SLOTS;
}

static void campaign_slots_back(void)
{
 screen=PORT_FRONT_MODES;
 MainMenu_StartPageFlip(1,0);
}

static int campaign_slots_keys(u16 pressed,u16 repeat)
{
 if(data_021599d0->flipFrames)return 0;
 if(pressed&PAD_BUTTON_B){campaign_slots_back();return 0;}
 if(repeat&(PAD_KEY_UP|PAD_KEY_DOWN)){
  unsigned step=repeat&PAD_KEY_UP?SAVE_PROFILE_COUNT-1:1;
  do campaign_slot=(campaign_slot+step)%SAVE_PROFILE_COUNT;
  while(!(campaign_slot_mask&(1u<<campaign_slot)));
  port_unit_audio_effect(0x10002);
 }
 return pressed&PAD_BUTTON_A?campaign_slot_confirm():0;
}

static int campaign_slots_click(int x,int y)
{
 if(data_021599d0->flipFrames)return 0;
 if(x>=224 && y>=160){campaign_slots_back();return 0;}
 if(x<32 || x>=224)return 0;
 int first_row=menu_row_y(0);
 if(y<first_row || y>=first_row+SAVE_PROFILE_COUNT*24)return 0;
 unsigned slot=(unsigned)(y-first_row)/24;
 if(!(campaign_slot_mask&(1u<<slot)))return 0;
 campaign_slot=slot;
 return campaign_slot_confirm();
}

static void campaign_slots_help(u32 *pixels)
{
 for(unsigned y=176;y<192;++y)
  for(unsigned x=0;x<256;++x)pixels[y*256+x]=0xff000000;
 /* MainMenu_ShowRecordHelp uses bank 0x80000000 and the profile's mission. */
 const char *mission=Text_Get(0x80000029);
 char message[96];
 if(campaign_continue && port_retail_campaign_profile_ending(campaign_slot)){
  snprintf(message,sizeof(message),"%s %s%s%s",(const char *)Text_Get(0x8000002b),
    (const char *)Text_Get(0x8000002c),(const char *)Text_Get(0x8000002e),(const char *)Text_Get(0x8000002d));
  clipped_name(pixels,0,176,256,message,0xffffffff);
  return;
 }
 unsigned map=campaign_suspends[campaign_slot];
 unsigned number=map>=PORT_CAMPAIGN_FIRST?map-PORT_CAMPAIGN_FIRST+1:0;
 if(!number && campaign_slot==port_campaign_active_profile())
  number=port_campaign_progress_mission()+1;
 if(number)snprintf(message,sizeof(message),"%s %s%s %u%s",
                    (const char *)Text_Get(0x8000002b),
                    (const char *)Text_Get(0x8000002c),
                    mission,number,(const char *)Text_Get(0x8000002d));
 else snprintf(message,sizeof(message),"%s",(const char *)Text_Get(0x8000002b));
 clipped_name(pixels,0,176,256,message,0xffffffff);
}

static int campaign_slots_draw(u32 *pixels,int upper)
{
 if(wallpaper(pixels,upper))return -1;
 if(upper){
  mode_heading(pixels,0x7d00000a);
  front_draw_medals(pixels);
  campaign_slots_help(pixels);
  return 0;
 }
 /* Reuse MainMenu_DrawPage's complete header, save labels, borders and
  * palette. Its native quad transport also owns the 16-frame page fold. */
 draw_pixels=pixels;
 menu_palette_tick();
 MainMenu_DrawPage();
 draw_pixels=NULL;
 if(data_021599d0->flipFrames){
  --data_021599d0->flipFrames;
 }else{
  int row=menu_row_y(campaign_slot);
  corner(pixels,36,row-4,0,0);
  corner(pixels,212,row-4,1,0);
  corner(pixels,36,row+20,0,1);
  corner(pixels,212,row+20,1,1);
 }
 sprite(pixels,224,128,32,32,tp_icons2+1024,common_palette);
 back_button(pixels);
 return draw_failed?-1:0;
}

static void campaign_difficulty_open(void)
{
 campaign_difficulty=0;
 screen=PORT_FRONT_CAMPAIGN_DIFFICULTY;
}

static int campaign_difficulty_keys(u16 pressed)
{
 if(pressed&PAD_BUTTON_B){screen=PORT_FRONT_MODES;return 0;}
 if(pressed&(PAD_KEY_UP|PAD_KEY_DOWN))campaign_difficulty^=1;
 if(pressed&PAD_BUTTON_A){
  screen=PORT_FRONT_MODES;
  campaign_slots_open(0,campaign_difficulty);
 }
 return 0;
}

static int campaign_difficulty_click(int x,int y)
{
 if(x>=224 && y>=160)return campaign_difficulty_keys(PAD_BUTTON_B);
 if(x<32 || x>=224 || y<64 || y>=120)return 0;
 campaign_difficulty=y>=92;
 return campaign_difficulty_keys(PAD_BUTTON_A);
}

static int campaign_difficulty_draw(u32 *pixels,int upper)
{
 if(wallpaper(pixels,upper))return -1;
 if(upper){mode_heading(pixels,0x7d00000a);return 0;}
 selector_window(pixels,32,56,24,9);
 port_ui_text(pixels,52,68,"Normal Campaign",0xff162221);
 port_ui_text(pixels,52,96,Text_Get(0xc0000192),0xff162221);
 sprite(pixels,36,68+campaign_difficulty*28,8,8,campaign_cursor_tiles,ui_palette);
 back_button(pixels);
 return 0;
}

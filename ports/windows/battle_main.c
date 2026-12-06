#include "day_banner.h"
#ifdef AWDS_RETAIL_AI_INTEGRATION
#include "retail_ai/service.h"
#endif
#include "game/visual_mode.h"
#include "game/play_records.h"
void Counter_IncrementCapped(u32 *counter);
#include "game/math.h"
#include "sdl_runtime.h"
#include <stdlib.h>
#include "task_runtime.h"
#include "event_state.h"
#include "battle_state.h"
#include "battle_save.h"
#include "retail_save.h"
#include "game/Unk_02290118.h"
#include "battle_actions.h"
#include "turn_state.h"
#include "two_front.h"
#include "battle_menu.h"
#include "production.h"
#include "match_state.h"
#include "game/unit_stats.h"
#include "host_input.h"
#include "map_view.h"
#include "camera_state.h"
#include "move_route.h"
#include "map_animation.h"
#include "cutscene.h"
#include "retail_ai/capture_view.h"
#include "co_state.h"
#include "power_state.h"
#include "native_audio.h"
#include "unit_audio.h"
#include "frontend.h"
#include "campaign_battle.h"
#include "top_screen.h"
#include "game/co_data.h"
#include "game/menu_button.h"
#include "native_data.h"
#include "native_presentation.h"
#include "native_startup.h"
const void *Text_Get(u32);
#include "native_memory.h"
#include "linked_display.h"
#include <stdio.h>
#include <string.h>
static PortTaskRuntime runtime;
static uint32_t pixels[256*192],upper_pixels[256*192];
int MainLoop_GetFrameCount(void);
static int two_front_views,rendered_front;
/* A DS Battle always routes the current playable world through the lower
 * buffer. The single-screen upper view is a read-only look at the other
 * world (or the original upper information screen), never a turn switch. */
static PortLinkedDisplay linked_display = {.front = -1};
static int single_ds_battle(int frontend)
{
 if(frontend || port_sdl_dual())return 0;
 /* Deployment has two maps before the linked turn scheduler is started. */
 return port_two_front_active() ||
        (MAP_STATE->twoMaps && (port_campaign_setup_active() || port_war_setup_active()));
}
static void follow_ds_battle_front(int frontend)
{
 int enabled=single_ds_battle(frontend);
 /* Original Map_IsThisMapsTurn and Turn_AdvanceToNextPlayer choose the world. */
 if(port_linked_display_follow(&linked_display,enabled,enabled?(int)port_two_front_current():-1))
  port_sdl_show_bottom();
}
static uint16_t ds_battle_visible_input(int frontend,uint16_t held)
{
 return port_linked_display_input(&linked_display,single_ds_battle(frontend),port_sdl_showing_upper(),held);
}

static int prepare_two_front_views(void){
 if(!port_two_front_active()){two_front_views=0;return 0;}
 if(!two_front_views){if(port_map_view_init_pair())return -1;two_front_views=1;rendered_front=(int)port_two_front_current();}
 if(rendered_front!=(int)port_two_front_current()){if(port_map_camera_init())return -1;rendered_front=(int)port_two_front_current();}
 return 0;
}
static int match_results_visible(void){
 return port_match_finished() && !port_campaign_busy() &&
        (!port_two_front_active() || port_two_front_current()==0);
}
enum { BATTLE_WIPE_END=352, BATTLE_WIPE_SPEED=30 };
static unsigned battle_wipe_close,battle_wipe_open=BATTLE_WIPE_END;
static int pending_versus_launch;

/* The DS windows hide graphics. On exit they grow from top left and
 * bottom right. On entry the opposite windows shrink to reveal the map. */
static void apply_battle_wipe(u32 *screen,int closing,unsigned progress)
{
 int curve=closing?4:1;
 int width=Math_Ease(curve,closing?0:256,closing?256:0,progress,BATTLE_WIPE_END);
 int height=Math_Ease(curve,closing?0:192,closing?192:0,progress,BATTLE_WIPE_END);
 for(int y=0;y<192;++y){
  int top=y<height,bottom=y>=192-height;
  for(int x=0;x<256;++x){
   int left=x<width,right=x>=256-width;
   if(closing?((top && left) || (bottom && right)):
              ((top && right) || (bottom && left)))
    screen[y*256+x]=0xff000000;
  }
 }
}

static unsigned advance_battle_wipe(unsigned progress)
{
 progress+=BATTLE_WIPE_SPEED;
 return progress<BATTLE_WIPE_END?progress:BATTLE_WIPE_END;
}

static int present_frame(int front){
 /* Apply the new screen policy before presentation, including the frame
  * that enters or leaves map selection. The next poll uses this same lock. */
 port_sdl_set_swap_allowed(!front || port_front_screen_swap_allowed());
 port_sdl_intro_view(front && port_front_intro_frame());
 follow_ds_battle_front(front);
 int upper_visible=port_sdl_dual() || port_sdl_showing_upper();
 int wiping=front?battle_wipe_close!=0:battle_wipe_open<BATTLE_WIPE_END;
 unsigned progress=front?battle_wipe_close:battle_wipe_open;
 if(port_front_war_picker_active()){
  if(upper_visible){if(port_front_war_picker_draw(upper_pixels,1))return -1;port_sdl_upper(upper_pixels);}
  return port_sdl_present(pixels);
 }
 if(port_front_hard_picker_active()){
  if(upper_visible){
   if(port_front_hard_picker_draw(upper_pixels,1))return -1;
   port_sdl_upper(upper_pixels);
  }
  return port_sdl_present(pixels);
 }
 if(upper_visible){
  if(front){if(port_front_draw_top(upper_pixels))return -1;}
  else if(match_results_visible() && !port_cutscene_active() && !port_power_present_active())port_match_draw_upper(upper_pixels);
  else if(!port_menu_draw_upper(upper_pixels) && !port_power_present_draw_upper(upper_pixels)){
   if((port_campaign_setup_active() || port_war_setup_active()) && MAP_STATE->twoMaps){
    if(!two_front_views){
     if(port_map_view_init_pair())return -1;
     two_front_views=1;rendered_front=0;
    }
    if(port_map_view_draw_other(upper_pixels,(unsigned)MainLoop_GetFrameCount()))return -1;
   }
   else if(!port_battle_selected_unit_slot() && port_two_front_active() && port_two_front_other_open()){if(prepare_two_front_views() || port_map_view_draw_other(upper_pixels,(unsigned)MainLoop_GetFrameCount()))return -1;}
   else{port_battle_draw_top(upper_pixels);port_power_present_capture_upper(upper_pixels);}
  }
  if(!front && port_campaign_draw_upper(upper_pixels)<0)return -1;
  if(wiping)apply_battle_wipe(upper_pixels,front,progress);
  port_sdl_upper(upper_pixels);
 }
 if(!port_sdl_dual() && !front && port_campaign_draw_field_scene(pixels) < 0) {
  return -1;
 }
 if(wiping)apply_battle_wipe(pixels,front,progress);
 if(!front && wiping)battle_wipe_open=advance_battle_wipe(progress);
 return port_sdl_present(pixels);
}
static int initialization_failed;
static int smoke_mode;
static int deployment_mode;
void Map_RebuildUnitTiles(void);
static MapUnit *test_unit;
MapUnit *Unit_Create(int,int,int);
void MapCursor_MoveByKeysFree(void);
static void dump_frame(const char *path) {
  FILE *image=fopen(path,"wb");
  if(image) {
   unsigned at,width=256,height=port_sdl_dual()?384:192;const uint32_t *output=port_sdl_visible_pixels(pixels);
   fprintf(image,"P6\n%u %u\n255\n",width,height);
   for(at=0;at<width*height;++at) {
    unsigned index=at;
    if(port_sdl_dual()){output=at<256*192?upper_pixels:pixels;index=at%(256*192);}
    unsigned char rgb[3]={(unsigned char)(output[index]>>16),(unsigned char)(output[index]>>8),(unsigned char)output[index]};
    fwrite(rgb,1,3,image);
   }
   fclose(image);
  }
 }
static unsigned selected_map=1;
static int design_game,war_game,survival_game;
static int continue_game,campaign_game,two_front_smoke,linked_versus;
static int live_service_init(void){
#ifdef AWDS_RETAIL_AI_INTEGRATION
 return PortRetailAi_ServiceViewInit()?0:-1;
#else
 return 0;
#endif
}
static void initialize(void) {
 if(two_front_smoke){
  port_campaign_reset();if(port_battle_prepare_two_maps(232,252)){initialization_failed=1;return;}
  for(unsigned f=0;f<2;++f){data_027c0284=f;for(unsigned p=1;p<=2;++p)MAP_STATE->players[p].controller=PLAYER_CONTROLLER_HUMAN;}
  if(!port_two_front_begin() || port_map_view_init_pair() || live_service_init()){initialization_failed=1;return;}
  port_input_init();return;
 }

 if (linked_versus) {
  port_campaign_reset();
  if (!port_front_prepare_two_maps() || live_service_init() || !port_two_front_begin()) {
   initialization_failed = 1;
   return;
  }
  two_front_views = 1;
  rendered_front = 0;
  port_cutscene_map_transitions(1);
  port_map_camera_follow(1);
  port_input_init();
  return;
 }

 if(continue_game){
  if(!port_battle_save_load() || port_map_view_init() || live_service_init()){initialization_failed=1;return;}
  port_cutscene_map_transitions(1);port_map_camera_follow(1);port_input_init();return;
 }
 if(design_game){
  port_campaign_reset();
  static const unsigned design_cos[]={CO_ANDY,CO_OLAF,CO_EAGLE,CO_KANBEI};
  if(port_front_prepare_design_battle()){
   port_diagnostic("Design Room: test battle map setup failed");
   initialization_failed=1;
   return;
  }
  for(unsigned player=1;player<=MAP_STATE->unk_1c4->playerCount;++player){
   if(!port_co_select(player,design_cos[player-1])){
    port_diagnostic("Design Room: test battle CO setup failed for player %u",player);
    initialization_failed=1;
    return;
   }
  }
  if(port_map_view_init() || live_service_init()){
   port_diagnostic("Design Room: test battle graphics or service setup failed");
   initialization_failed=1;
   return;
  }
  port_turn_start_battle();
  port_cutscene_map_transitions(1);
  MAP_STATE->cursorX=0;
  MAP_STATE->cursorY=0;
  port_map_camera_follow(1);
  port_input_init();
  return;
 }
 if(survival_game){
  port_campaign_reset();if(port_survival_prepare() || port_map_view_init() || live_service_init()){initialization_failed=1;return;}
  port_cutscene_enable(MAP_STATE->visualMode!=VISUAL_NONE);port_cutscene_map_transitions(1);port_map_camera_follow(1);port_input_init();return;
 }
 if(war_game){
  port_campaign_reset();if(port_war_prepare(selected_map,port_front_war_table()) || port_map_view_init() || live_service_init()){initialization_failed=1;return;}
  port_cutscene_enable(MAP_STATE->visualMode!=VISUAL_NONE);port_cutscene_map_transitions(1);port_map_camera_follow(1);port_input_init();return;
 }
 if(campaign_game){
  if(port_campaign_prepare(selected_map) || port_map_view_init() || live_service_init()){initialization_failed=1;return;}
  port_cutscene_enable(MAP_STATE->visualMode!=VISUAL_NONE);
  port_cutscene_map_transitions(1);port_map_camera_follow(1);port_input_init();return;
 }
 port_campaign_reset();
 if(port_battle_prepare(selected_map)) { initialization_failed=1; return; }
 MAP_STATE->currentPlayer=1;
 test_unit=smoke_mode?Unit_Create(2,2,UNIT_INFANTRY):NULL;
 if(smoke_mode && !test_unit) { initialization_failed=1; return; }
 MAP_STATE->currentPlayer=2;
 if(smoke_mode && !Unit_Create(3,1,UNIT_INFANTRY)) { initialization_failed=1;return; }
 port_battle_no_co_init();
 if(!smoke_mode && !deployment_mode){void Map_LoadPredeployedUnits(void);Map_LoadPredeployedUnits();}
 /* Normal Battle currently uses two local human players. */
 for(unsigned p=2;p<=MAP_STATE->unk_1c4->playerCount;++p)MAP_STATE->players[p].controller=PLAYER_CONTROLLER_HUMAN;
 port_turn_start_battle();
 /* HQ infantry belongs only to explicit route/animation/CO smoke fixtures. */
 if(deployment_mode){unsigned p;for(p=1;p<=2;++p){Player *player=&MAP_STATE->players[p];MapUnit *unit;if(player->hqX&0x80){initialization_failed=1;return;}MAP_STATE->currentPlayer=p;unit=Unit_Create(player->hqX&0x7f,player->hqY&0x7f,UNIT_INFANTRY);if(!unit){initialization_failed=1;return;}if(p==1)test_unit=unit;}MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;Map_RebuildUnitTiles();}
 if(port_map_view_init() || live_service_init()) { initialization_failed=1; return; }
 port_cutscene_map_transitions(1);
 MAP_STATE->cursorX=test_unit?test_unit->x:MAP_STATE->players[1].hqX&0x7f; MAP_STATE->cursorY=test_unit?test_unit->y:MAP_STATE->players[1].hqY&0x7f;
 port_map_camera_follow(1);
 port_input_init();
}
#include "intro_preview.inc.c"
static const BattleSaveRecord *retail_battle;static int retail_battle_ok;
static void import_retail_battle(void){retail_battle_ok=port_battle_save_import_retail(retail_battle);}
#ifdef _WIN32
#include "windows_paths.h"

static void use_game_asset_directory(void)
{
 wchar_t folder[MAX_PATH];
 if(!getenv("AWDS_LAUNCHER_WORKDIR") && port_windows_module_folder(folder) &&
    (port_windows_has_prepared_assets(folder) ||
     (!port_windows_has_assets(L".") && port_windows_find_assets(folder))))
  SetCurrentDirectoryW(folder);
 if(port_windows_has_prepared_assets(L".")){
  if(!getenv("AWDS_DATA"))_putenv_s("AWDS_DATA","awds-data-v15/build/native");
  if(!getenv("AWDS_FILES"))_putenv_s("AWDS_FILES","awds-data-v15/extract/files");
  if(!getenv("AWDS_AUDIO_DRIVER_PACK"))_putenv_s("AWDS_AUDIO_DRIVER_PACK","awds-data-v15/build/native-audio-driver/awds.bin");
 }
 if(!getenv("AWDS_FILES") && !port_windows_has_directory(L".",L"extract\\files") &&
    port_windows_has_directory(L".",L"test-assets\\payload\\extract\\files"))
  _putenv_s("AWDS_FILES","test-assets/payload/extract/files");
 if(!getenv("AWDS_AUDIO_DRIVER_PACK") && !port_windows_has_directory(L".",L"build\\native-audio-driver") &&
    port_windows_has_directory(L".",L"test-assets\\payload\\build\\native-audio-driver"))
  _putenv_s("AWDS_AUDIO_DRIVER_PACK","test-assets/payload/build/native-audio-driver/awds.bin");
}
#endif

int main(int argc,char **argv) {
#ifdef _WIN32
 use_game_asset_directory();
#endif
 const char *retail_path=NULL;unsigned retail_profile=0,retail_record=0,preview_mission=0;
 int arg,kept=1,dual=1,chosen=0,unlock_campaign=0,check_retail_save=0;
 for(arg=1;arg<argc;++arg){
  if(!strcmp(argv[arg],"-ds") || !strcmp(argv[arg],"-s")){
   int next=!strcmp(argv[arg],"-ds");
   if(chosen && dual!=next){fprintf(stderr,"Choose either -ds or -s, not both\n");return 2;}
   dual=next;chosen=1;
  }else if(!strcmp(argv[arg],"--log")){
   if(port_diagnostic_open("awds-debug.log")){
    perror("awds-debug.log");
    return 2;
   }
  }else if(!strcmp(argv[arg],"--unlock-campaign")){
   unlock_campaign=1;
  } else if (!strcmp(argv[arg], "--campaign-preview") && arg + 1 < argc) {
   char *end = NULL;
   const char *value = argv[++arg];
   unsigned long mission = strtoul(value, &end, 10);
   if (!*value || *end || !mission ||
       mission > PORT_CAMPAIGN_LAB_LAST - PORT_CAMPAIGN_FIRST + 1 ||
       !port_campaign_map(PORT_CAMPAIGN_FIRST + (unsigned)mission - 1)) {
    fprintf(stderr, "Campaign preview must be a staged story mission or lab mission 26-28.\n");
    return 2;
   }
   preview_mission = (unsigned)mission;
  } else if (!strcmp(argv[arg], "--import-save") || !strcmp(argv[arg], "--check-retail-save")) {
   if(arg + 1 >= argc){fprintf(stderr,"A retail save path is required.\n");return 2;}
   if(retail_path){fprintf(stderr,"Choose only one retail save operation.\n");return 2;}
   check_retail_save=!strcmp(argv[arg], "--check-retail-save");
   retail_path = argv[++arg];
  }
  else if((!strcmp(argv[arg],"--profile") || !strcmp(argv[arg],"--record")) && arg+1<argc){int profile=!strcmp(argv[arg],"--profile");char *end=NULL;unsigned long value=strtoul(argv[++arg],&end,10);if(!*argv[arg] || *end || (profile?(value<1 || value>3):value>6)){fprintf(stderr,"Invalid retail profile or record number\n");return 2;}if(profile)retail_profile=(unsigned)value-1;else retail_record=(unsigned)value;}
  else argv[kept++]=argv[arg];
 }
 argc=kept;argv[kept]=NULL;
 port_diagnostic("AWDS native startup (%s screen)",dual?"dual":"single");
 if(argc==2 && (!strcmp(argv[1],"--help") || !strcmp(argv[1],"-h"))){
  puts("Usage: awds_battle_live [-ds | -s] [--log] [--unlock-campaign] [--battle]\n--check-data  Validate local startup data without opening a window.\n--log  Write diagnostics to awds-debug.log in the working directory.\n-ds  Dual screen (default), two 256x192 displays\n-s   Single screen, one 256x192 display (Tab / configured binding swaps top/bottom)\n--check-retail-save PATH  Validate a retail save without writing anything.\n--import-save PATH [--profile 1..3] [--record 1..6] imports a retail save and exits.\n--profile N selects an imported profile at startup.\n--unlock-campaign makes all playable missions selectable with Q/E.\n--campaign-preview N opens a staged campaign mission for development.\n--intro-preview plays the original ten-scene intro.\nM toggles mute. Default controls: Z/Space confirm, X back, arrows select, Enter Start. Remap in launcher Options.");return 0;
 }
 if(argc==2 && !strcmp(argv[1],"--check-data")){
  if(!port_native_ui_load() || !port_native_startup_load() || !port_native_presentation_load())return 1;
  if(!port_native_campaign_load() || !port_sdl_check_sound_pack())return 1;
  puts("Native UI, startup, presentation, event and sound data loaded successfully.");return 0;
 }
 if(check_retail_save){
  if(retail_record){fprintf(stderr,"--record requires --import-save.\n");return 2;}
  PortRetailSave *save=malloc(sizeof(*save));char why[192];
  if(!save){fprintf(stderr,"Not enough memory to validate retail save.\n");return 1;}
  int ok=port_retail_save_read(retail_path,save,why,sizeof(why));free(save);
  if(!ok){fprintf(stderr,"%s\n",why);return 1;}
  puts("Retail save is valid.");return 0;
 }
 if(retail_path){
  /* Progress and design records are self-contained cartridge save data. Only
   * restoring a suspended battle needs the runtime presentation and map data. */
  if(retail_record && (!port_native_ui_load() || !port_native_startup_load() || !port_native_presentation_load())){
   fprintf(stderr,"Prepare game data from the ROM before importing a suspended battle.\n");return 1;
  }
  if(retail_record && port_retail_save_enabled()){
   fprintf(stderr,"Use native save mode to import a battle suspend.\n");
   return 2;
  }
  port_task_init(&runtime);port_event_prepare();
  if(!port_retail_save_install(retail_path,retail_profile)){fprintf(stderr,"%s\n",port_retail_save_message());return 1;}
  puts(port_retail_save_message());
  if(retail_record){PortRetailSave *save=malloc(sizeof(*save));char why[192];if(!save)return 1;
   if(!port_retail_save_read(retail_path,save,why,sizeof(why)) || !(save->battle_mask&(1u<<retail_record))){fprintf(stderr,"Progress imported; battle record %u is missing or incomplete.\n",retail_record);free(save);return 1;}
   if(((const u8*)&save->battles[retail_record-1].maps[0].settings)[0]==GAME_MODE_CAMPAIGN && data_02290118.hardMode){fprintf(stderr,"Progress imported; hard campaign battle restore is not supported.\n");free(save);return 1;}
   retail_battle=&save->battles[retail_record-1];retail_battle_ok=0;port_task_start(&runtime,import_retail_battle);free(save);
   if(!retail_battle_ok || runtime.failed){fprintf(stderr,"Progress imported; battle import failed: %s\n",port_battle_save_message());return 1;}puts("Battle imported. Launch normally and choose Continue.");
  }return 0;
 }
 if(retail_record){fprintf(stderr,"--record requires --import-save\n");return 2;}
 if(port_sdl_display_mode(dual))return 2;
 port_front_dual(dual);
 /* Linked campaign support depends on the retail AI build, not the layout. */
 port_campaign_enable_linked(1);
 port_front_campaign_unlock_all(unlock_campaign);
 if(argc==2 && (!strcmp(argv[1],"--intro-preview") || !strcmp(argv[1],"--intro-preview-smoke")))return intro_preview(!strcmp(argv[1],"--intro-preview-smoke"));
 unsigned frame=0,visual_frame=0;
 uint32_t audio_song=UINT32_MAX;int audio_sound_room=0;
 uint16_t keys;
 unsigned campaign_smoke_mission=argc==2 && !strcmp(argv[1],"--campaign-smoke-2")?1:argc==2 && !strcmp(argv[1],"--campaign-smoke-4")?3:argc==2 && !strcmp(argv[1],"--campaign-smoke-5")?4:argc==2 && !strcmp(argv[1],"--campaign-smoke-6")?5:argc==2 && !strcmp(argv[1],"--campaign-smoke-7")?6:argc==2 && !strcmp(argv[1],"--campaign-smoke-8")?7:argc==2 && !strcmp(argv[1],"--campaign-smoke-10")?9:argc==2 && !strcmp(argv[1],"--campaign-smoke-9")?8:0;
 int campaign_smoke=campaign_smoke_mission || (argc==2 && !strcmp(argv[1],"--campaign-smoke"));
 int design_invalid_smoke=argc==2 && !strcmp(argv[1],"--design-invalid-smoke");
 int design_smoke=design_invalid_smoke || (argc==2 && !strcmp(argv[1],"--design-smoke"));
 int boot_smoke=argc==2 && !strcmp(argv[1],"--boot-smoke");
 two_front_smoke=argc==2 && !strcmp(argv[1],"--two-front-smoke");
 int direct=two_front_smoke || (argc==2 && strcmp(argv[1],"--battle")==0);
 int display_smoke=argc==2 && strcmp(argv[1],"--display-smoke")==0;
 int audio_smoke=argc==2 && strcmp(argv[1],"--audio-smoke")==0;
 unsigned smoke_players=argc==2 && strcmp(argv[1],"--three-player-smoke")==0?3:argc==2 && strcmp(argv[1],"--four-player-smoke")==0?4:0;
 int ds_launch_smoke=argc==2 && !strcmp(argv[1],"--ds-launch-smoke");
 int normal_smoke=smoke_players || display_smoke || audio_smoke || (argc==2 && strcmp(argv[1],"--normal-smoke")==0);
 int menu_smoke=ds_launch_smoke || normal_smoke || (argc==2 && strcmp(argv[1],"--menu-smoke")==0);
 int front=1,has_battle=0,battle_release=0;
 unsigned front_frame=0,title_smoke_frame=0;
 s32 menu_funds=0;
 int co_smoke=argc==2 && strcmp(argv[1],"--smoke-co")==0;
 int cutscene_smoke=argc==2 && strcmp(argv[1],"--battle-smoke")==0;
 int animations=argc==2 && strcmp(argv[1],"--animation-smoke")==0;
 int route_smoke=argc==2 && strcmp(argv[1],"--route-smoke")==0;
 unsigned route_dest_x=0,route_dest_y=0;int route_dumped=0;
 int deployment=route_smoke || co_smoke || animations || (argc==2 && strcmp(argv[1],"--smoke-hq")==0);
 int smoke=cutscene_smoke || deployment || (argc==2 && strcmp(argv[1],"--smoke")==0);
 int status=1;
 if(argc>1 && !smoke && !direct && !menu_smoke && !boot_smoke && !campaign_smoke && !design_smoke) { fprintf(stderr,"Usage: awds_battle_live [-ds | -s] [--smoke | --smoke-hq | --animation-smoke | --battle-smoke | --smoke-co | --route-smoke | --menu-smoke | --audio-smoke | --display-smoke | --design-smoke | --design-invalid-smoke | --battle]\n"); return 1; }
 if(!port_native_ui_load() || !port_native_startup_load() || !port_native_presentation_load()){
  fprintf(stderr,"Could not load the local font, text, startup or presentation data. Prepare game data from the ROM first.\n");
  return 1;
 }
 smoke_mode=smoke && !deployment;deployment_mode=deployment;
 port_task_init(&runtime); port_event_prepare();
 if(!port_retail_save_prepare()){
  fprintf(stderr,"Could not open or create the retail save. %s\n",port_retail_save_message());
  return 1;
 }
 (void)port_retail_progress_load(retail_profile);
 port_play_counters_load();
 if(argc==1 && !preview_mission)port_campaign_progress_open(retail_profile);
 port_day_banner_enable(!smoke && !menu_smoke && !two_front_smoke);
#ifdef AWDS_RETAIL_AI_INTEGRATION
 PortRetailAi_DailyEnable(!smoke && !menu_smoke && !two_front_smoke);
#endif
 front=!smoke && !direct;
 port_input_init();
 if(menu_smoke && !ds_launch_smoke)port_front_setup_enable(0);
 port_front_intro_enable(!menu_smoke && !campaign_smoke && !design_smoke && !preview_mission);
 if(front){if(port_front_init())goto done;if(preview_mission && !port_front_campaign_preview(preview_mission))goto done;}
 if(!front && (port_task_start(&runtime,initialize) || initialization_failed)) {
  fprintf(stderr,"Map initialization failed: %s\n",runtime.failed_callback?runtime.failed_callback:"asset load"); goto done;
 }
 if(port_sdl_open("Advanced Orbital Strike DS")) {
  fprintf(stderr,"%s\n",port_sdl_error()); goto done;
 }
 if(display_smoke){
  int x=5,y=dual?192:0;
  if(port_sdl_dual()!=dual || !port_sdl_bottom_point(&x,&y) || x!=5 || y!=0)goto done;
  if(dual){x=5;y=191;if(port_sdl_bottom_point(&x,&y))goto done;}
 }
 if(audio_smoke){
  if(!port_sdl_using_driver()){fprintf(stderr,"SDAT audio driver unavailable\n");goto done;}
   for(unsigned co=1;co<CO_COUNT;++co)port_sdl_music(gCoTable[co].theme);
   static const unsigned tracks[]={20,21,28,29,31,32,46,47,PORT_MUSIC_CO_SELECT,63,64,65,66};
   for(unsigned n=0;n<sizeof(tracks)/sizeof(tracks[0]);++n)port_sdl_music(tracks[n]);
   for(unsigned type=1;type<UNIT_TYPE_COUNT;++type)for(unsigned event=0;event<6;++event){unsigned id=port_unit_audio_sound(type,event);if(id!=0xffff)port_sdl_effect(id);}
   for(unsigned id=88;id<=146;++id)port_sdl_effect(id);
   for(unsigned id=184;id<=187;++id)port_sdl_effect(id);
   if(port_sdl_driver_missing()){fprintf(stderr,"SDAT audio smoke found unresolved requests\n");goto done;}
   puts("PASS: SDAT driver resolves all CO themes and unit/power audio requests");

 }
 if(!front && !two_front_smoke && (!smoke || co_smoke)){if(!port_co_select(1,CO_JAKE) || !port_co_select(2,CO_OLAF))goto done;}
 port_cutscene_enable(!smoke || cutscene_smoke);
 has_battle=!front;
 if(!front && !smoke && !menu_smoke && !two_front_smoke)port_match_start();
 port_power_present_enable(1);port_power_present_dual(dual);
 port_match_result_enable(1);
 port_sdl_intro_view(front && port_front_intro_frame());
 port_sdl_set_swap_allowed(!front || port_front_screen_swap_allowed());
 while(port_sdl_poll(&keys)) {
  keys=ds_battle_visible_input(front,keys);
  Counter_IncrementCapped(&gPlayRecords.playFrames);
  PortPointerEvent pointer;
  int in_sound_room=front&&port_front_screen()==PORT_FRONT_SOUND_ROOM;
  if(in_sound_room){uint8_t levels[16];uint16_t mask=port_sdl_sound_channels(levels);port_front_sound_channels(mask,levels);}
  uint32_t wanted_song=front?port_front_music():(port_campaign_setup_active() || port_war_setup_active())?PORT_MUSIC_CO_SELECT:match_results_visible()?port_front_result_music():port_battle_music();
  if(wanted_song!=audio_song){
   if(!front && match_results_visible())port_audio_music_fade(127,127,0);
   port_sdl_music(wanted_song);
   if(in_sound_room||audio_sound_room)port_audio_music_fade(127,127,0);
   audio_song=wanted_song;
  }
  audio_sound_room=in_sound_room;
  if(front){
   int launch;
   unsigned menu_frame=front_frame<=2?front_frame:front_frame>=75?front_frame-72:0;
   int old_screen=port_front_screen();unsigned old_selection=port_front_selection(),old_map=port_front_map_id();
   if(menu_smoke){
    keys=0;
    if(menu_frame==2 || menu_frame==7 || menu_frame==25 || menu_frame==50 || menu_frame==68 || menu_frame==70 || menu_frame==72)keys=PAD_BUTTON_A;
    if(menu_frame==5 || menu_frame==48 || (normal_smoke && menu_frame==71))keys=PAD_KEY_DOWN;
    if(menu_frame==28 || menu_frame==30)keys=PAD_BUTTON_B;
   }
   if (ds_launch_smoke) {
    if (menu_frame == 69) keys = PAD_KEY_DOWN;
    /* Both layouts must select the same second map, not jump by their
     * different page widths. Alara Range is nine rows after Bean Island. */
    if (menu_frame == 74) {
     if(dual)keys=PAD_KEY_RIGHT;
     else{
      for(unsigned i=0;i<9;++i){port_front_input(0);port_front_input(PAD_KEY_DOWN);}
      keys=0;
     }
    }
    if (menu_frame == 76) keys = PAD_BUTTON_A;
    if (menu_frame == 79 || menu_frame == 81) keys = PAD_BUTTON_START;
   }
   if(menu_smoke && smoke_players){
    if(menu_frame==71 || menu_frame==73 || menu_frame==75 || (smoke_players==4 && menu_frame==77))keys=PAD_BUTTON_R;
    else if(menu_frame==72)keys=0;
    if(menu_frame==(smoke_players==3?77u:79u))keys=PAD_BUTTON_A;
   }
   if(boot_smoke)keys=0;
   if(campaign_smoke){
    if(port_front_screen()==PORT_FRONT_CAMPAIGN && port_front_campaign_phase()==4)while(port_front_campaign_mission()<campaign_smoke_mission)port_front_campaign_return(1);
    keys=(front_frame&1)?PAD_BUTTON_A:0;
   }
   if(design_smoke){
    keys=0;
    if(front_frame==0)keys=PAD_BUTTON_A;
    if(front_frame==196 && port_front_design_intro_active())keys=PAD_BUTTON_B;
    if(front_frame==215)keys=PAD_BUTTON_SELECT;
    if(front_frame==105){
     void MainMenu_StartPageFlip(int,int);
     MainMenu_StartPageFlip(8,1);
    }
    if(front_frame==150){
     if(port_front_page()!=8)goto done;
     launch=port_front_click(100,95);
     if(launch || port_front_screen()!=PORT_FRONT_DESIGN)goto done;
    }
    if(front_frame==245){fprintf(stderr,"Design smoke did not start a draft\n");goto done;}
   }
   if(pending_versus_launch){
    if(battle_wipe_close<BATTLE_WIPE_END){
     battle_wipe_close=advance_battle_wipe(battle_wipe_close);
     if(port_front_draw(pixels) || present_frame(1))goto done;
     continue;
    }
    launch=pending_versus_launch;
    pending_versus_launch=0;
    battle_wipe_close=0;
    battle_wipe_open=0;
    port_audio_music_fade(127,127,0);
   }else{
   launch=port_front_input(keys);
   while(!launch && port_sdl_take_pointer(&pointer))
    launch=port_front_pointer(&pointer);
    if(launch==PORT_FRONT_LAUNCH_VERSUS || launch==PORT_FRONT_LAUNCH_TWO_FRONTS || launch==PORT_FRONT_LAUNCH_WAR_ROOM || launch==PORT_FRONT_LAUNCH_SURVIVAL){
     pending_versus_launch=launch;
     port_sdl_effect(0x10006);
     port_audio_music_fade(-1,0,(BATTLE_WIPE_END+BATTLE_WIPE_SPEED-1)/BATTLE_WIPE_SPEED);
     continue;
    }
   }
   if(design_invalid_smoke && front_frame==220){
    if(launch || port_front_screen()!=PORT_FRONT_DESIGN)goto done;
    puts("PASS: SDL Design Room rejected an invalid draft and stayed open");
    status=0;
    goto done;
   }
   if(launch || port_front_screen()!=old_screen)port_sdl_effect(keys&PAD_BUTTON_B?0x10009:0x10006);
   else if(port_front_selection()!=old_selection || port_front_map_id()!=old_map)port_sdl_effect(0x10002);
   if(launch){
    design_game = launch == PORT_FRONT_LAUNCH_DESIGN;
    war_game = launch == PORT_FRONT_LAUNCH_WAR_ROOM;
    survival_game = launch == PORT_FRONT_LAUNCH_SURVIVAL;
    continue_game = launch == PORT_FRONT_LAUNCH_CONTINUE;
    campaign_game = launch == PORT_FRONT_LAUNCH_CAMPAIGN;
    linked_versus = launch == PORT_FRONT_LAUNCH_TWO_FRONTS;
    selected_map = continue_game ? port_battle_save_map() : port_front_map_id();
    two_front_views = 0;
    if(has_battle){
#ifdef AWDS_RETAIL_AI_INTEGRATION
    {void PortRetailAi_ResetPlayback(void);PortRetailAi_ResetPlayback();}
#endif
    port_cutscene_reset();port_task_destroy_all(&runtime);port_memory_reset();}
    port_event_prepare();initialization_failed=0;
    if(design_game)port_diagnostic("Design Room: launching test battle");
    if (port_task_start(&runtime, initialize) || initialization_failed) {
     fprintf(stderr, "Battle initialization failed: %s\n",
             runtime.failed_callback ? runtime.failed_callback : "map or service setup");
     if(design_game && !runtime.failed && !design_smoke){
      has_battle=1; /* Dispose partial battle tasks before the next attempt. */
      port_front_design_launch_failed();
      port_input_init();
      continue;
     }
     goto done;
    }
    if(design_game)port_diagnostic("Design Room: test battle initialized");
    if (!continue_game && !campaign_game && !linked_versus && !design_game && !war_game && !survival_game) {
     if (!port_co_select(1, CO_JAKE) || !port_co_select(2, CO_OLAF)) goto done;
     port_front_apply_setup();
    }
    if(continue_game && MAP_STATE->gameMode==GAME_MODE_WAR_ROOM)war_game=1;
    if(continue_game && MAP_STATE->gameMode==GAME_MODE_SURVIVAL){survival_game=1;if(!port_survival_events_begin(0))goto done;}
    if (continue_game && MAP_STATE->gameMode == GAME_MODE_CAMPAIGN) {
     if (!port_campaign_resume()) goto done;
    } else if (campaign_game) {
     if (!port_campaign_setup_active() && !port_campaign_begin()) goto done;
    } else if (!menu_smoke && !linked_versus && !continue_game && !war_game && !survival_game) {
     port_match_start();
    }
    has_battle = 1;
    front = 0;
    battle_release = 1;
    frame = 0;
    if (ds_launch_smoke) {
     if (!linked_versus || !port_two_front_active() || !port_two_front_other_open() ||
         MAP_STATE->unk_1c4->mapId != port_front_first_map() ||
         MAP_STATE->secondMapId != port_front_second_map() ||
         port_front_first_map()!=1 || port_front_second_map()!=10) {
      fprintf(stderr, "DS launch smoke did not start the selected map pair\n");
      goto done;
     }
     while (battle_wipe_open<BATTLE_WIPE_END) {
      unsigned progress=battle_wipe_open;
      if (port_map_camera_draw_current(pixels) || present_frame(0)) goto done;
      if (progress==9*BATTLE_WIPE_SPEED) dump_frame("build/native/versus-corner-wipe.ppm");
     }
     if (port_map_camera_draw_current(pixels)) goto done;
     port_feedback_cursor(pixels,visual_frame);
     port_battle_draw_field_hud(pixels,dual);
     if(present_frame(0))goto done;
     dump_frame("build/native/versus-corner-wipe-full.ppm");
     printf("PASS: DS Battle launched from Versus with maps %u and %u\n",
            port_front_first_map(),port_front_second_map());
     if(!dual){
      if(!single_ds_battle(0) || linked_display.front!=0 || port_sdl_showing_upper())goto done;
      if(ds_battle_visible_input(0,0)!=0 || ds_battle_visible_input(0,PAD_KEY_RIGHT)!=PAD_KEY_RIGHT)goto done;
      if(!port_sdl_request_screen_swap() || !port_sdl_showing_upper())goto done;
      int tx=32,ty=32;
      if(port_sdl_bottom_point(&tx,&ty) || ds_battle_visible_input(0,PAD_BUTTON_A|PAD_KEY_RIGHT)!=0)goto done;
      if(present_frame(0) || port_two_front_current()!=0)goto done;
      dump_frame("build/native/ds-single-other-front.ppm");
      if(!port_sdl_request_screen_swap() || port_sdl_showing_upper())goto done;
      if(ds_battle_visible_input(0,PAD_BUTTON_A)!=0 || ds_battle_visible_input(0,0)!=0 ||
         ds_battle_visible_input(0,PAD_BUTTON_A)!=PAD_BUTTON_A)goto done;
      /* Original turn progression: both players on primary, then secondary.
       * Leave upper preview visible at handoff; the active map must take over. */
      if(!port_sdl_request_screen_swap() || !port_turn_end() || port_two_front_current()!=0 ||
         !port_turn_end() || port_two_front_current()!=1 || prepare_two_front_views())goto done;
      if(port_map_camera_draw_current(pixels))goto done;
      port_feedback_cursor(pixels,visual_frame);
      port_battle_draw_field_hud(pixels,0);
      if(present_frame(0) || port_sdl_showing_upper() || linked_display.front!=1)goto done;
      dump_frame("build/native/ds-single-secondary-active.ppm");
      if(ds_battle_visible_input(0,PAD_BUTTON_A)!=0 || ds_battle_visible_input(0,0)!=0 ||
         ds_battle_visible_input(0,PAD_KEY_RIGHT)!=PAD_KEY_RIGHT)goto done;
      puts("PASS: read-only upper preview, input release, and automatic active-front handoff");
     }else if(port_sdl_request_screen_swap())goto done;
     status = 0;
     goto done;
    }
    if(menu_smoke){
     if(normal_smoke && !smoke_players && MAP_STATE->unk_1c4->mapId!=2)goto done;
     {unsigned x,y;int found=0;for(y=0;y<MAP_STATE->unk_1c4->mapHeight && !found;++y)for(x=0;x<MAP_STATE->unk_1c4->mapWidth;++x)if(port_production_open(x,y)){MAP_STATE->cursorX=x;MAP_STATE->cursorY=y;found=1;break;}if(!found){fprintf(stderr,"menu smoke found no owned production tile\n");goto done;}}
     if(smoke_players && MAP_STATE->unk_1c4->playerCount!=smoke_players)goto done;
     menu_funds=MAP_STATE->players[1].funds;
     if(MAP_STATE->day!=1 || MAP_STATE->players[1].unitCount!=0 || MAP_STATE->players[2].unitCount!=0 || MAP_STATE->players[1].funds!=menu_funds)goto done;
    }
    continue;
   }
   /* Keep the same epoch through title flight and delayed song 66. */
   port_front_intro_steps(port_sdl_intro_steps((audio_song==41 && port_front_music()==41) || (port_front_screen()==PORT_FRONT_TITLE && !port_front_intro_active())));
   if(port_front_draw(pixels)){
    port_diagnostic("Front lower-screen draw failed (screen %d)",port_front_screen());
    goto done;
   }
   if(present_frame(1)){
    port_diagnostic("Front presentation failed (screen %d)",port_front_screen());
    goto done;
   }
   if(runtime.failed)goto done;
   if(boot_smoke && !dual && port_sdl_showing_upper()!=!!port_front_intro_frame()){
    fprintf(stderr,"Single-screen intro routed to the wrong display\n");goto done;
   }
   if(boot_smoke && !port_front_intro_active()){
    if(title_smoke_frame==32 || title_smoke_frame==64 || title_smoke_frame==87 || title_smoke_frame==124 || title_smoke_frame==149){char path[96];snprintf(path,sizeof(path),"build/native/title-entry-%s-%03u.ppm",dual?"dual":"single",title_smoke_frame);dump_frame(path);}
    ++title_smoke_frame;
   }
   if(boot_smoke && !port_front_intro_active() && !port_front_title_entry_active()){if(port_front_screen()!=PORT_FRONT_TITLE || port_front_opening())goto done;printf("PASS: live ten-scene boot to title, %s screen and original intro music\n",dual?"dual":"single");status=0;goto done;}
   if(boot_smoke && front_frame>4000)goto done;
   if(menu_smoke && (front_frame==0 || front_frame==4 || front_frame==26)){
    char path[128];snprintf(path,sizeof(path),"build/native/menu-live-%03u.ppm",front_frame);dump_frame(path);
   }
   if(menu_smoke && front_frame>220){fprintf(stderr,"menu smoke did not reach battle\n");goto done;}
   if(campaign_smoke && front_frame>3000){fprintf(stderr,"campaign front smoke exceeded guard: screen %d phase %u\n",port_front_screen(),port_front_campaign_phase());goto done;}
   ++front_frame;continue;
  }
  if(battle_wipe_open<BATTLE_WIPE_END){
   if(port_map_camera_draw_current(pixels) || present_frame(0))goto done;
   while(port_sdl_take_pointer(&pointer)){}
   continue;
  }
  if(port_power_present_active()){port_map_animation_tick(visual_frame++);port_power_present_input(keys);if(port_power_present_active() && port_power_present_draw(pixels)<0)goto done;if(present_frame(0))goto done;if(!port_power_present_active()){port_input_init();battle_release=1;}continue;}
  if(menu_smoke){unsigned at=frame>6?frame-6:0;
   keys=frame==1?PAD_BUTTON_A:frame==3?PAD_KEY_RIGHT:frame==5?PAD_BUTTON_B:at==1?PAD_BUTTON_START:at==7?PAD_KEY_RIGHT:at==9?PAD_BUTTON_B:(at==5 || at==11 || at==13 || at==17 || at==19 || at==21 || at==23 || at==27)?PAD_KEY_DOWN:(at==3 || at==15 || at==25 || at==29)?PAD_BUTTON_A:0;
   if(frame==2 && !port_menu_active())goto done;
   if(frame==6 && (port_menu_active() || MAP_STATE->players[1].funds!=menu_funds || MAP_STATE->players[1].unitCount))goto done;
   if(frame>46){fprintf(stderr,"battle popup return smoke timed out\n");goto done;}
  }
  if(battle_release){if(!(keys&(PAD_BUTTON_A|PAD_BUTTON_B|PAD_BUTTON_START)))battle_release=0;keys=0;}

  if(smoke && !deployment) {
   keys=(frame==0 || frame==2 || frame==4 || frame==18 || frame==20 || frame==22)?PAD_BUTTON_A:0;
   if(frame==8 || frame==12){keys=0;if(!port_turn_end())goto done;}
   if(frame==21)keys=PAD_KEY_DOWN;
   if(frame==2){MAP_STATE->cursorX=3;MAP_STATE->cursorY=1;}
   if(frame==18){MAP_STATE->cursorX=test_unit->x;MAP_STATE->cursorY=test_unit->y;}

  }
  if(two_front_smoke){
   keys=0;
   if(frame<8 && !(frame&1) && !port_turn_end())goto done;
   if(frame==8){data_027c0284=1;port_camera_preset(0);if(!port_match_yield() || !port_two_front_resolve() || port_two_front_current()!=0 || port_match_finished())goto done;}
   if(frame==10 && (!port_match_yield() || !port_match_finished()))goto done;
   port_camera_preset(0);port_map_camera_follow(1);
  }
  if(deployment)keys=0;
  if(route_smoke){
   if(frame==0 || frame==4 || frame==8)keys=PAD_BUTTON_A;
   if(frame==2){
    unsigned at;const unsigned *xs,*ys;
    for(at=0;at<240;++at)if(MAP_STATE->rangeMap[at/16][at%16]==2 && !MAP_STATE->mapTiles->unitAt[at] && port_battle_route(at%16,at/16,&xs,&ys)==3){route_dest_x=at%16;route_dest_y=at/16;break;}
    if(at==240){fprintf(stderr,"route smoke could not find a two-step destination\n");goto done;}
    MAP_STATE->cursorX=route_dest_x;MAP_STATE->cursorY=route_dest_y;
   }
   if(frame==6 && gMenuButtons[2].active)keys=PAD_KEY_DOWN;
  }
  if(campaign_smoke)keys=(frame&1) && port_campaign_busy()?PAD_BUTTON_A:0;
  if(port_front_hard_picker_active()){
   int picked=port_front_hard_picker_input(keys);
   while(!picked && port_sdl_take_pointer(&pointer))
    if(pointer.phase==PORT_POINTER_RELEASE)picked=port_front_hard_picker_click(pointer.x,pointer.y);
   if(picked>0 && !port_campaign_apply_setup())goto done;
   if(picked)port_menu_open_battle();
   else if(port_front_hard_picker_draw(pixels,0) || present_frame(0))goto done;
   continue;
  }
  if(port_front_war_picker_active()){
   int picked=port_front_war_picker_input(keys);
   while(!picked && port_sdl_take_pointer(&pointer))if(pointer.phase==PORT_POINTER_RELEASE)picked=port_front_war_picker_click(pointer.x,pointer.y);
   if(picked){port_menu_open_battle();port_input_init();battle_release=1;}
   else if(port_front_war_picker_draw(pixels,0) || present_frame(0))goto done;
   continue;
  }
  if(survival_game && !port_day_banner_active() && !port_cutscene_active())port_survival_tick();
  if(!port_campaign_setup_active() && !port_war_setup_active())port_match_check();
  if(port_two_front_active())port_two_front_resolve();
  int day_input=port_day_banner_input(keys);
#ifdef AWDS_RETAIL_AI_INTEGRATION
  if(!day_input && !port_day_banner_active() && PortRetailAi_DailyPending()){if(PortRetailAi_DailyTick()<0)goto done;day_input=1;}
#endif
  if(day_input){port_battle_input_ai(0);}
  else if(port_campaign_tick(keys)){port_battle_input_ai(0);}
  else if(port_match_finished()){
   while (port_sdl_take_pointer(&pointer)) {
    if (pointer.phase==PORT_POINTER_RELEASE && pointer.x>=224 && pointer.y>=160)
     keys|=PAD_BUTTON_A;
   }
   if(match_results_visible() && port_match_input(keys)){
    int was_campaign=port_campaign_return();
    if(was_campaign>=0){
     if(MAP_STATE->gameMode==GAME_MODE_WAR_ROOM && !port_war_record_result(port_match_winner())){port_diagnostic("War Room result could not be saved");goto done;}
     int next_survival=survival_game?port_survival_finish(port_match_winner()):0;
     if(next_survival<0){port_diagnostic("Survival result could not be saved; previous checkpoint preserved");goto done;}
     port_match_reset();front=1;
     if(design_game)port_front_return_to_design();
     else if(war_game)port_front_war_return();
     else if(survival_game){port_campaign_reset();if(next_survival)port_front_survival_next();else port_front_survival_summary();}
     else if(!was_campaign)port_front_resume();
     port_sdl_title(design_game?"Advanced Orbital Strike DS | Design Room | Map":"Advanced Orbital Strike DS | Main Menu | Z/Enter confirm, X back, arrows select");
     continue;
    }
   }
  }else
  if(!port_camera_busy() && MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_AI && !port_cutscene_active() && !port_menu_active() && !(keys&PAD_BUTTON_START)){port_battle_input_ai(keys);port_cpu_step();}
  else{
   if(port_camera_busy())port_battle_input_ai(keys);
   else port_battle_input(keys);
   if(!battle_release && MAP_STATE->players[MAP_STATE->currentPlayer].controller==PLAYER_CONTROLLER_HUMAN){
    while(port_sdl_take_pointer(&pointer))port_battle_pointer(&pointer);
   }
  }
  /* Gestures interrupted by transitions, scripted input or a CPU turn end here. */
  if(port_sdl_take_pointer(&pointer))
   port_battle_pointer(&(PortPointerEvent){.phase=PORT_POINTER_CANCEL});
  if(port_power_present_active()){port_map_animation_tick(visual_frame++);if(port_power_present_draw(pixels)<0 || present_frame(0))goto done;continue;}
  if(port_menu_take_return()){
   front = 1;
   if(design_game){port_match_reset();port_front_return_to_design();}
   else if(war_game){port_match_reset();port_front_war_return();}
   else if(survival_game){port_survival_abandon();port_match_reset();port_front_survival_exit();}
   else port_campaign_leave();
   if(menu_smoke){
    if(port_front_page()!=0 || port_front_selection()!=2 || port_front_draw(pixels) || present_frame(1))goto done;
    dump_frame("build/native/menu-live-return.ppm");
    if(display_smoke)printf("PASS: %s display, 256x%u, bottom-screen input coordinates\n",dual?"dual":"single",dual?384u:192u);
    if(audio_smoke){if(port_sdl_driver_missing() || !port_sdl_audio_output() || !port_sdl_effect_output()){fprintf(stderr,"Audio smoke produced no nonzero mixed samples\n");goto done;}printf("PASS: SDL audio callback mixed %u nonzero samples (%u while effects active)\n",port_sdl_audio_output(),port_sdl_effect_output());}
    printf("PASS: SDL %u-player Versus launch, dual production preview/cancel, CO/Options and return to main menu\n",(unsigned)MAP_STATE->unk_1c4->playerCount);status=0;goto done;
   }
   port_sdl_title(design_game?"Advanced Orbital Strike DS | Design Room | Map":"Advanced Orbital Strike DS | Main Menu | Z/Enter confirm, X back, arrows select");continue;
  }
  if(port_player_ui_dirty) {
   char title[192];
   snprintf(title,sizeof(title),"Advanced Orbital Strike DS | Day %u P%u %s Funds %d",(unsigned)MAP_STATE->day,(unsigned)MAP_STATE->currentPlayer,(const char *)Text_Get(gCoTable[MAP_STATE->players[MAP_STATE->currentPlayer].front.id].name.id),(int)MAP_STATE->players[MAP_STATE->currentPlayer].funds);
   port_sdl_title(title);port_player_ui_dirty=0;
  }
  if(runtime.failed || prepare_two_front_views()) goto done;
  if(port_cutscene_active()){
   if(cutscene_smoke && port_cutscene_frame()==120)dump_frame("build/native/live-battle.ppm");
   if(port_cutscene_draw(pixels)<0 || present_frame(0))goto done;
   if(!smoke)++frame;
   continue;
  }
  port_map_camera_follow(0);
#ifdef AWDS_RETAIL_AI_INTEGRATION
  {void PortRetailAi_CargoTick(void);PortRetailAi_CargoTick();}
#endif
  port_map_animation_tick(visual_frame++);
  if(port_map_camera_draw_current(pixels))goto done;
  
  port_feedback_cursor(pixels,visual_frame);
#ifdef AWDS_RETAIL_AI_INTEGRATION
  {int PortRetailAi_ServiceViewDraw(u32*);int PortRetailAi_DiveViewDraw(u32*);int PortRetailAi_HeldDraw(u32*);if(PortRetailAi_ServiceViewDraw(pixels)<0 || PortRetailAi_DiveViewDraw(pixels)<0 || PortRetailAi_HeldDraw(pixels)<0)goto done;}
#endif
  if(PortRetailAi_CaptureViewDraw(pixels)<0)goto done;
  if(!port_survival_intro_active()){port_battle_draw_field_hud(pixels,port_sdl_dual());port_menu_draw(pixels);}
  if(match_results_visible())port_match_draw(pixels);
  if(port_day_banner_draw(pixels)<0)goto done;
  if(!day_input && !port_day_banner_active() && port_campaign_draw(pixels)<0)goto done;
  port_power_present_capture_map(pixels);
  port_cutscene_capture_map(pixels);
  if(campaign_smoke && frame>10 && !port_day_banner_active() && !port_campaign_busy() && !port_camera_busy()){
   if(!port_campaign_active() || MAP_STATE->unk_1c4->mapId!=224+campaign_smoke_mission || (campaign_smoke_mission!=7 && !MAP_STATE->units[1].type) || MAP_STATE->players[2].controller!=PLAYER_CONTROLLER_AI)goto done;
   if(campaign_smoke_mission==8 &&
      (!port_two_front_active() || MAP_STATE->secondMapId!=252 ||
       MAP_STATE->unk_1c4->unk_37!=18 ||
       data_027c027c->unk_48[1]->unk_1c4->unk_37!=18 ||
       data_027c027c->unk_48[1]->players[1].controller!=PLAYER_CONTROLLER_AI ||
       !two_front_views))goto done;
   if(present_frame(0))goto done;
   if(!dual && port_two_front_active()){
    if(!single_ds_battle(0) || linked_display.front!=(int)port_two_front_current() || port_sdl_showing_upper())goto done;
    if(!port_sdl_request_screen_swap() || ds_battle_visible_input(0,PAD_BUTTON_A)!=0)goto done;
    if(present_frame(0) || !port_sdl_request_screen_swap())goto done;
    if(ds_battle_visible_input(0,PAD_BUTTON_A)!=0 || ds_battle_visible_input(0,0)!=0 ||
       ds_battle_visible_input(0,PAD_BUTTON_A)!=PAD_BUTTON_A)goto done;
   }
   char shot[96];snprintf(shot,sizeof(shot),dual?"build/native/campaign-live-%u.ppm":"build/native/campaign-live-single-%u.ppm",campaign_smoke_mission+1);dump_frame(shot);printf("PASS: SDL %s-screen campaign mission %u, original briefing, CO setup, deployment and tutorial completion\n",dual?"dual":"single",campaign_smoke_mission+1);status=0;goto done;
  }
  if(campaign_smoke && frame>6000){fprintf(stderr,"campaign live smoke exceeded frame guard\n");goto done;}
  if(route_smoke && frame==2)dump_frame("build/native/route-preview.ppm");
  if(route_smoke && port_battle_motion_active() && !route_dumped){
   float mx,my;if(port_battle_motion_position((unsigned)(test_unit-MAP_STATE->units),&mx,&my) && (mx!=(float)test_unit->x || my!=(float)test_unit->y)){dump_frame("build/native/route-moving.ppm");route_dumped=1;}
  }
  if(animations && frame%3==0) {
   char path[128];snprintf(path,sizeof(path),"build/native/animation-%03u.ppm",frame);dump_frame(path);
  }
  if(smoke && frame==0) dump_frame("build/native/unit-menu.ppm");
  if(present_frame(0)) goto done;
  if(design_smoke && frame==45){
   if(!port_battle_is_design() || MAP_STATE->unk_1c4->mapWidth!=30 ||
      MAP_STATE->unk_1c4->mapHeight!=20 || MAP_STATE->day!=1)goto done;
   dump_frame("build/native/design-live-test-battle.ppm");
   puts("PASS: SDL Design Room launched and rendered its test battle");
   status=0;
   goto done;
  }
  if(two_front_smoke){
   if(frame==1 || frame==3){char path[96];snprintf(path,sizeof(path),"build/native/two-front-live-%u.ppm",frame);dump_frame(path);}
   if(frame==10){puts("PASS: SDL two-front linked turns, active bottom/other top map handoff, secondary merge and main result");status=0;goto done;}
  }
  if(menu_smoke && (frame==2 || frame==10 || frame==22)){char path[96];snprintf(path,sizeof(path),"build/native/menu-co-options-%02u.ppm",frame);dump_frame(path);}
  if(!smoke || !port_battle_motion_active())++frame;
  if(smoke && frame==(animations?144u:36u)) { if(route_smoke){
    if(!route_dumped || test_unit->x!=route_dest_x || test_unit->y!=route_dest_y || test_unit->fuel!=97 || !(test_unit->flags&MAP_UNIT_WAITED))goto done;
   }else if(deployment) {
    unsigned at=MAP_STATE->mapTiles->rowStart[test_unit->y]+test_unit->x;
    if((MAP_STATE->mapTiles->tiles[at]&0xe0)!=0x20 || test_unit->fuel!=99) goto done;
   } else { if(!(test_unit->flags&MAP_UNIT_WAITED) || test_unit->fuel!=98 || MAP_STATE->day!=2 || MAP_STATE->units[65].hp>=100) goto done; } break; }
 }
 if(smoke) dump_frame("build/native/live-map.ppm");
 status=0;
 if(smoke) printf("PASS: native SDL2 %s, %u frames\n",animations?"map animation integration":route_smoke?"route preview and deferred movement":deployment?"HQ deployment":"move/combat/casualty/turn/sprite/menu-input integration",frame);
done:
 port_survival_abandon();
 if(!status && !smoke && !menu_smoke && !two_front_smoke && !port_play_counters_save())
  port_diagnostic("Could not save play records");
 port_diagnostic("Shutdown started (status %d)",status);
 if(smoke && status && has_battle)fprintf(stderr,"SDL smoke failed at frame %u, phase %u, battle frame %u: %s (day %u, fuel %u, target HP %u)\n",frame,port_cutscene_phase(),port_cutscene_frame(),runtime.failed_callback?runtime.failed_callback:"smoke state assertion",(unsigned)MAP_STATE->day,test_unit?(unsigned)test_unit->fuel:0,(unsigned)MAP_STATE->units[65].hp);
 port_front_close();port_cutscene_reset();

#ifdef AWDS_RETAIL_AI_INTEGRATION
 if(has_battle){void PortRetailAi_ResetPlayback(void);PortRetailAi_ResetPlayback();}
#endif
 port_sdl_close(); port_task_destroy_all(&runtime); port_memory_reset();
 port_diagnostic("Shutdown complete");
 return status;
}

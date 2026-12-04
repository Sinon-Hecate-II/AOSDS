#include "retail_save.h"
#include "game/save_data.h"
#include "game/campaign_map.h"
static void retail_sum(SaveBuffer *slot){
 slot->checksum=0;slot->checksumInv=255;unsigned sum=0;for(unsigned i=0;i<sizeof(*slot);++i)sum+=((u8*)slot)[i];slot->checksum=(u8)sum;slot->checksumInv=(u8)~sum;
}
static void retail_slot(SaveBuffer *s,unsigned id,unsigned counter,unsigned part,unsigned offset,const void *data,unsigned len){
 memset(s,0,sizeof(*s));s->magic=SAVE_MAGIC;s->version=SAVE_VERSION;s->unk_04=0x55;s->endMark=0xaa;s->recordId=id;s->counter=counter;s->part=part;s->destOffset=offset;s->dataLength=len;memcpy(s->data,data,len);memset(s->slotIds,255,sizeof(s->slotIds));
}
static int retail_write_fixture(const char *path,const unsigned char *image){FILE *f=fopen(path,"wb");if(!f)return 0;int ok=fwrite(image,1,0x40000,f)==0x40000;if(fclose(f))ok=0;return ok;}
static BattleSaveRecord *retail_fixture_record;
static int retail_import_ok;
static void retail_import_task(void){retail_import_ok=port_battle_save_import_retail(retail_fixture_record);}
static int retail_design_checks(void)
{
 const char *draft="build/native/awds-design-retail-1.map";
 remove(draft);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_DESIGN_DIR","build/native"));
#else
 CHECK(!setenv("AWDS_DESIGN_DIR","build/native",1));
#endif
 void MainMenu_StartPageFlip(int,int);
 port_front_intro_enable(0);
 port_front_dual(1);
 CHECK(!port_front_init());
 front_tap(PAD_BUTTON_A);
 for(unsigned frame=0;frame<120;++frame)CHECK(!port_front_draw(pixels));
 if(port_front_screen()==PORT_FRONT_TITLE)front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_MODES);
 for(unsigned frame=0;frame<120;++frame)CHECK(!port_front_draw(pixels));
 MainMenu_StartPageFlip(8,1);
 for(unsigned frame=0;frame<24;++frame)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==8);
 MenuButton_Select(1);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_DESIGN);
 front_tap(PAD_BUTTON_L|PAD_BUTTON_R); /* Retail slot 1. */
 front_tap(PAD_BUTTON_START); /* Unit tool. */
 front_tap(PAD_BUTTON_START); /* Terrain tool, default plain. */
 front_tap(PAD_KEY_DOWN);
 front_tap(PAD_BUTTON_R); /* Woods. */
 front_tap(PAD_BUTTON_A);
 front_tap(PAD_BUTTON_X);
 FILE *file=fopen(draft,"rb");
 CHECK(file);
 DesignMapRecord modified;
 size_t bytes=fread(&modified,1,sizeof(modified),file);
 int closed=fclose(file);
 CHECK(bytes==sizeof(modified) && !closed);
 CHECK(modified.width==30 && modified.height==20 && modified.playerCount==4);
 CHECK(modified.tileCodes[30]!=1 && modified.tileCodes[599]==97);
 CHECK(port_retail_design_map(0)->tileCodes[30]==1);
 front_tap(PAD_BUTTON_START); /* Browse. */
 front_tap(PAD_BUTTON_R);
 front_tap(PAD_BUTTON_L); /* Reload slot 1. */
 CHECK(!port_front_draw(pixels));dump("build/native/design-room-retail-lower.ppm");
 CHECK(!port_front_draw_top(pixels));dump("build/native/design-room-retail-upper.ppm");
 CHECK(port_front_input(PAD_BUTTON_SELECT)==PORT_FRONT_LAUNCH_DESIGN);
 CHECK(!port_front_prepare_design_battle());
 CHECK(MAP_STATE->unk_1c4->mapWidth==30 && MAP_STATE->unk_1c4->mapHeight==20);
 CHECK(MAP_STATE->unk_1c4->playerCount==4);
 CHECK(MAP_TILE_TERRAIN(MAP_TILE_AT(0,1))==TERRAIN_WOOD);
 CHECK(MAP_STATE->mapTiles->mapCells[599]==97);
 for(unsigned player=1;player<=4;++player){
  unsigned slot=(player-1)*64+1;
  CHECK(MAP_STATE->players[player].controller==PLAYER_CONTROLLER_HUMAN);
  CHECK(MAP_STATE->units[slot].type==UNIT_INFANTRY);
 }
 front_tap(PAD_BUTTON_L|PAD_BUTTON_R); /* Leave retail browser before closing. */
 port_front_close();
 remove(draft);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_DESIGN_DIR",""));
#else
 CHECK(!setenv("AWDS_DESIGN_DIR",".",1));
#endif
 return 0;
}
static int retail_save_checks(void){
 const char *path="build/native/retail-save-fixture.sav";char why[192];
 unsigned char *image=malloc(0x40000);PortRetailSave *read=calloc(1,sizeof(*read));SaveProgressBlocks *progress=calloc(1,sizeof(*progress));BattleSaveRecord *battle=calloc(1,sizeof(*battle));CHECK(image && read && progress && battle);
 memset(image,255,0x40000);SaveBuffer *slots=(void*)image;
 port_campaign_reset();port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));
 CHECK(port_co_set_pair(1,CO_JAKE,CO_ANDY));CHECK(port_co_set_pair(2,CO_OLAF,CO_GRIT));
 memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));
 MapUnit *u=Unit_Create(5,5,UNIT_TANK);CHECK(u);u->hp=31;u->flags=0;
 u=Unit_Create(4,5,UNIT_MECH);CHECK(u);u->captureProgress=7;u->flags=MAP_UNIT_CARRIED;
 u=Unit_Create(4,5,UNIT_APC);CHECK(u);u->cargo[0]=2;u->flags=MAP_UNIT_CARRYING;
 MAP_STATE->currentPlayer=2;CHECK(Unit_Create(12,12,UNIT_INFANTRY));MAP_STATE->currentPlayer=1;MAP_STATE->currentUnitBase=0;
 MAP_STATE->day=7;MAP_STATE->cursorX=6;MAP_STATE->cursorY=6;MAP_STATE->players[1].funds=12345;MAP_STATE->unk_1c4->fog=1;
 MAP_STATE->unk_1c4->weather=WEATHER_RAIN;MAP_STATE->unk_1c4->nextWeather=WEATHER_SNOW;
 port_match_set_property(5,5,TERRAIN_CITY,1);MAP_STATE->tileHp[6*16+6]=20;Map_RebuildUnitTiles();
 {void BattleSave_StoreMap(BattleSaveMap*);BattleSave_StoreMap(&battle->maps[0]);}
 battle->rngState=0x12345678;battle->gameFlagsLow[2]=0x81;battle->lentSkills[0][1].words[0]=0x400;
 progress->playRecords=gPlayRecords;progress->playRecords.coRecords[CO_SONJA].experience=7000;progress->playRecords.coRecords[CO_SONJA].available=1;
 CampaignMapState map={.playedMission=8,.mission=9};for(unsigned i=0;i<9;++i)map.flags[i]=1;memcpy(&progress->unk_1534[0],&map,sizeof(map));
 /* Cleared profiles can retain recap records with empty world-map flags.
    Include a bonus mission out of order and ignore data after the sentinel. */
 MapRecord *history=progress->profileBlocks[2].progress.records;
 history[0]=(MapRecord){.mapIndex=0,.days=3};
 history[1]=(MapRecord){.mapIndex=25,.days=2};
 history[2]=(MapRecord){.mapIndex=1,.days=4};
 history[4]=(MapRecord){.mapIndex=2,.days=5};
 /* A Hard profile shares the three retail save slots with Normal. */
 progress->playRecords.profiles[1]=(ProfileHeader){.unk_00=1,.hardMode=1,.inUse=1};
 progress->profileBlocks[1].progress.records[0]=(MapRecord){.mapIndex=0,.days=7,.score=280};
 /* A split progress record plus a stale, higher-counter incomplete copy. */
 retail_slot(&slots[0],0,10,1,0,progress,1000);
 retail_slot(&slots[2],0,10,0x11,1000,(u8*)progress+1000,sizeof(*progress)-1000);
 retail_slot(&slots[1],1,11,0,0,battle,sizeof(*battle));
 retail_slot(&slots[3],0,20,1,0,progress,1000);
 DesignMapRecord design={.width=30,.height=20,.name="Test map",.playerCount=4,.armyColours={0,1,2,3,4}};
 for(unsigned cell=0;cell<600;++cell)design.tileCodes[cell]=1;
 for(unsigned army=0;army<4;++army)design.units[army]=(u8)((army<<6)|UNIT_INFANTRY);
 design.tileCodes[599]=97;
 retail_slot(&slots[5],7,12,0,0,&design,sizeof(design));
 retail_sum(&slots[5]);
 design.width=31;
 retail_slot(&slots[6],8,12,0,0,&design,sizeof(design));
 retail_sum(&slots[6]);
 slots[0].slotIds[5]=7;slots[0].slotIds[6]=8;
 slots[0].slotIds[0]=0;slots[0].slotIds[2]=0;slots[0].slotIds[1]=1;
 for(unsigned i=0;i<4;++i)retail_sum(&slots[i]);
 CHECK(retail_write_fixture(path,image));CHECK(port_retail_save_read(path,read,why,sizeof(why)));
 CHECK(read->battle_mask==(1u<<1) && read->progress.playRecords.coRecords[CO_SONJA].experience==7000 && !memcmp(battle,&read->battles[0],sizeof(*battle)));
 CHECK(read->design_mask==1 && read->design_maps[0].tileCodes[599]==97);
 CHECK(read->design_maps[0].playerCount==4 && !strcmp(read->design_maps[0].name,"Test map"));
 /* A DeSmuME export missing the first 164 bytes still has intact
    referenced slots when the newest progress does not use slot zero. */
 {
  static const char notice[] =
   "|<--Snip above here to create a raw sav by excluding this DeSmuME savedata footer:";
  static const unsigned char footer[24]={0,0,4,0,0,0,4,0};
  slots[4]=slots[0];
  slots[4].slotIds[0]=255;
  slots[4].slotIds[4]=0;
  retail_sum(&slots[4]);
  FILE *shortened=fopen(path,"wb");CHECK(shortened);
  CHECK(fwrite(image+164,1,0x40000-164,shortened)==0x40000-164);
  CHECK(fputs(notice,shortened)>=0);
  CHECK(fwrite(footer,1,sizeof(footer),shortened)==sizeof(footer));
  CHECK(fputs("|-DESMUME SAVE-|",shortened)>=0 && !fclose(shortened));
  CHECK(port_retail_save_read(path,read,why,sizeof(why)));
  CHECK(read->battle_mask==(1u<<1) && !memcmp(progress,&read->progress,sizeof(*progress)));
  memset(&slots[4],255,sizeof(slots[4]));
  CHECK(retail_write_fixture(path,image));
 }
 /* Battle restore uses the original pack/load layouts and native save path. */
 retail_fixture_record=&read->battles[0];retail_import_ok=0;CHECK(!port_task_start(&runtime,retail_import_task));CHECK(retail_import_ok && port_battle_save_map()==1);
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,load));
 CHECK(MAP_STATE->day==7 && MAP_STATE->players[1].funds==12345 && MAP_STATE->units[1].hp==31 && MAP_STATE->units[2].captureProgress==7);
 CHECK(MAP_STATE->units[3].cargo[0]==2 && (MAP_STATE->units[2].flags&MAP_UNIT_CARRIED));
 CHECK(MAP_STATE->unk_1c4->fog && MAP_STATE->unk_1c4->weather==WEATHER_RAIN && MAP_STATE->unk_1c4->nextWeather==WEATHER_SNOW);
 CHECK(MAP_TILE_OWNER(MAP_TILE_AT(5,5))==1 && MAP_STATE->tileHp[6*16+6]==20 && gRngState==0x12345678 && gGameFlagsLow[2]==0x81 && data_022a72c8[1][1].words[0]==0x400);
 BattleSaveRecord bad=*battle;bad.maps[0].tiles[0].x=255;retail_fixture_record=&bad;retail_import_ok=1;CHECK(!port_task_start(&runtime,retail_import_task));CHECK(!retail_import_ok && port_battle_save_map()==1);
 bad=*battle;bad.maps[0].settings.secondMapId=252;retail_fixture_record=&bad;CHECK(!port_task_start(&runtime,retail_import_task));CHECK(!retail_import_ok && port_battle_save_map()==1);
 /* Footer accepted; checksums, marker pair, version, gaps/overlap rejected. */
 FILE *f=fopen(path,"ab");CHECK(f);CHECK(fwrite("emulator-footer",1,15,f)==15);CHECK(!fclose(f));CHECK(port_retail_save_read(path,read,why,sizeof(why)));
 slots[2].destOffset=0;retail_sum(&slots[2]);CHECK(retail_write_fixture(path,image));CHECK(!port_retail_save_read(path,read,why,sizeof(why)));slots[2].destOffset=1000;retail_sum(&slots[2]);
 slots[0].endMark=0x55;retail_sum(&slots[0]);CHECK(retail_write_fixture(path,image));CHECK(!port_retail_save_read(path,read,why,sizeof(why)));slots[0].endMark=0xaa;retail_sum(&slots[0]);
 slots[0].version=30;retail_sum(&slots[0]);CHECK(retail_write_fixture(path,image));CHECK(!port_retail_save_read(path,read,why,sizeof(why)));slots[0].version=SAVE_VERSION;retail_sum(&slots[0]);
 image[sizeof(SaveBuffer)+100]^=1;CHECK(retail_write_fixture(path,image));CHECK(!port_retail_save_read(path,read,why,sizeof(why)));image[sizeof(SaveBuffer)+100]^=1;
 CHECK(retail_write_fixture(path,image));
#ifdef _WIN32
 _putenv_s("AWDS_RETAIL_SAVE","build/native/imported-retail-test.sav");
#else
 setenv("AWDS_RETAIL_SAVE","build/native/imported-retail-test.sav",1);
#endif
 CHECK(port_retail_save_install(path,0));CHECK(gPlayRecords.coRecords[CO_SONJA].experience==7000 && port_retail_campaign_mission()==9);
 FILE *unchanged=fopen(path,"rb");CHECK(unchanged);unsigned char chunk[4096];for(unsigned off=0;off<0x40000;off+=sizeof(chunk)){CHECK(fread(chunk,1,sizeof(chunk),unchanged)==sizeof(chunk));CHECK(!memcmp(chunk,image+off,sizeof(chunk)));}CHECK(!fclose(unchanged));
 CHECK(!port_retail_save_install(path,3));
 CHECK(port_retail_progress_load(0));
 CHECK(port_retail_design_map(0) && port_retail_design_map(0)->tileCodes[599]==97);
 CHECK(!port_retail_design_map(1) && !port_retail_design_map(3));
 CHECK(!retail_design_checks());
 CHECK(port_retail_campaign_mission()==9 && port_retail_campaign_done_mask()==0x1ff);
#ifdef _WIN32
 _putenv_s("AWDS_CAMPAIGN_SAVE","build/native/campaign-progress-test");
#else
 setenv("AWDS_CAMPAIGN_SAVE","build/native/campaign-progress-test",1);
#endif
 remove("build/native/campaign-progress-test.1");
 remove("build/native/campaign-progress-test.2");
 port_campaign_progress_open(0);
 CHECK(port_campaign_progress_mission()==9 && port_campaign_progress_done()==0x1ff);
 port_campaign_progress_clear(9);
 port_campaign_progress_open(0);
 CHECK(port_campaign_progress_mission()==10 && port_campaign_progress_done()==0x3ff);
 CHECK(port_retail_progress_load(2));
 CHECK(port_retail_campaign_mission()==2 &&
       port_retail_campaign_done_mask()==(3u | (1u<<25)));
 CHECK(port_retail_progress_load(1));
 CHECK(port_retail_design_map(0) && port_retail_design_map(0)->playerCount==4);
 port_campaign_progress_open(1);
 CHECK(data_02290118.hardMode && port_campaign_progress_done()==1);
 remove("build/native/imported-retail-test.sav");
 CHECK(!port_retail_progress_load(1));
 CHECK(!port_retail_campaign_mission() && !port_retail_campaign_done_mask());
 port_campaign_progress_open(1);
 CHECK(!port_campaign_progress_exists());
 port_front_dual(1);
 CHECK(!port_front_init());
 CHECK(port_front_campaign_preview(1));
 port_front_campaign_return(1);
 port_front_input(0);
 port_front_input(PAD_BUTTON_B);
 port_front_input(0);
 CHECK(port_front_page()==1 && port_front_screen()!=PORT_FRONT_CAMPAIGN);
 front_tap(PAD_KEY_DOWN);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_MODES);
 for(unsigned i=0;i<8;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN_SLOTS);
 CHECK(!port_front_draw(pixels));
 dump("build/native/campaign-save-flip.ppm");
 for(unsigned i=0;i<8;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN_SLOTS);
 dump("build/native/campaign-save-retail-assets.ppm");
 CHECK(!port_front_draw_top(pixels));
 dump("build/native/campaign-save-retail-upper.ppm");
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN && port_front_campaign_mission()==1);
 port_campaign_progress_open(1);
 CHECK(port_campaign_progress_mission()==1 && port_campaign_progress_done()==1);
 port_front_close();
 remove("build/native/campaign-progress-test.1");
 remove("build/native/campaign-progress-test.2");
 puts("PASS: native campaign checkpoint persists across menu re-entry and reload, merges with retail progress and isolates profiles");
 const char *retail_output="build/native/retail-write-check.sav";
 const char *native_output="build/native/native-import-check.save";
 remove(retail_output);
 remove(native_output);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_RETAIL_SAVE",retail_output));
 CHECK(!_putenv_s("AWDS_NATIVE_IMPORT",native_output));
 CHECK(!_putenv_s("AWDS_SAVE_FORMAT","retail"));
#else
 CHECK(!setenv("AWDS_RETAIL_SAVE",retail_output,1));
 CHECK(!setenv("AWDS_NATIVE_IMPORT",native_output,1));
 CHECK(!setenv("AWDS_SAVE_FORMAT","retail",1));
#endif
 CHECK(port_retail_save_prepare());
 CHECK(port_retail_save_read(retail_output,read,why,sizeof(why)) && !read->battle_mask);
 CHECK(port_retail_save_install(path,0));
 CHECK(port_campaign_profile_state(0)==PORT_CAMPAIGN_PROFILE_NORMAL);
 CHECK(port_campaign_profile_state(1)==PORT_CAMPAIGN_PROFILE_HARD);
 CHECK(port_retail_progress_load(0));
 port_campaign_progress_open(0);
 u32 experience[CO_COUNT]={0};
 experience[CO_SONJA]=7100;
 CHECK(port_campaign_progress_finish(9,1,0,260,experience,7,6,260));
 CHECK(port_retail_progress_load(0) && port_retail_campaign_mission()==10);
 CHECK(data_02290118.records[0].days==6 && data_02290118.records[0].score==260);
 CHECK(gPlayRecords.coRecords[CO_SONJA].experience==7100);
 DesignMapRecord edited=*port_retail_design_map(0);
 edited.tileCodes[0]=97;
 CHECK(port_retail_design_save(0,&edited));
 CHECK(port_retail_save_read(retail_output,read,why,sizeof(why)));
 CHECK(read->design_maps[0].tileCodes[0]==97 && read->battle_mask==(1u<<1));
 CHECK(read->progress.playRecords.profiles[1].hardMode &&
       read->progress.profileBlocks[1].progress.records[0].days==7);
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));
 CHECK(port_co_set_pair(1,CO_JAKE,CO_ANDY));CHECK(port_co_set_pair(2,CO_OLAF,CO_GRIT));
 MAP_STATE->day=8;
 CHECK(port_battle_save_write());
 CHECK(port_retail_save_read(retail_output,read,why,sizeof(why)));
 CHECK((read->battle_mask&(1u<<6)) && read->battles[5].maps[0].day==8);
 CHECK(port_battle_save_map()==1);
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,load));
 CHECK(MAP_STATE->day==8);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_SAVE_FORMAT","native"));
#else
 CHECK(!setenv("AWDS_SAVE_FORMAT","native",1));
#endif
 CHECK(port_retail_save_install(path,0));
 CHECK(!port_retail_save_read(native_output,read,why,sizeof(why)));
 CHECK(port_retail_progress_load(0) && port_retail_campaign_mission()==9);
 CHECK(port_retail_design_map(0)->tileCodes[0]==1);
 CHECK(port_retail_save_install(retail_output,0));
 const char *native_suspend="build/native/imported-versus-fallback.save";
 remove(native_suspend);
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_SAVE",native_suspend));
#else
 CHECK(!setenv("AWDS_SAVE",native_suspend,1));
#endif
 CHECK(port_battle_save_map()==1);
 port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,load));
 CHECK(MAP_STATE->day==8 && port_battle_save_write());
 CHECK(!port_retail_save_read(native_suspend,read,why,sizeof(why)));
 remove(native_suspend);
 remove(retail_output);
 remove(native_output);
 puts("PASS: fresh retail image, isolated native import, campaign progress, Design Room records and Versus resume");
 if(!getenv("AWDS_KEEP_RETAIL_FIXTURE"))remove(path);free(image);free(read);free(progress);free(battle);
 puts("PASS: retail slot checksums/markers/version, split newest-complete records, authoritative slot table, footer, corrupt/gapped/overlapping rejection; source-packed battle import preserves 31 HP, cargo, capture, funds, RNG, flags, weather, skills and changed tiles; progress import/reload; unsupported two-map records leave native saves intact");return 0;
}


static int campaign_gallery_checks(void)
{
 const char *wallpaper="build/native/gallery-wallpaper.check";
 const char *progress="build/native/gallery-campaign.check";
 const char *suspend="build/native/gallery-suspend.check";
 remove(wallpaper);
 remove(suspend);
 remove("build/native/gallery-campaign.check.1");
 remove("build/native/gallery-campaign.check.2");
 remove("build/native/gallery-campaign.check.3");
#ifdef _WIN32
 CHECK(!_putenv_s("AWDS_SAVE_FORMAT","native"));
 CHECK(!_putenv_s("AWDS_CAMPAIGN_SAVE",progress));
 CHECK(!_putenv_s("AWDS_SAVE",suspend));
 CHECK(!_putenv_s("AWDS_WALLPAPER_SAVE",wallpaper));
 CHECK(!_putenv_s("AWDS_NATIVE_IMPORT","build/native/gallery-unused-seed.check"));
#else
 CHECK(!setenv("AWDS_SAVE_FORMAT","native",1));
 CHECK(!setenv("AWDS_CAMPAIGN_SAVE",progress,1));
 CHECK(!setenv("AWDS_SAVE",suspend,1));
 CHECK(!setenv("AWDS_WALLPAPER_SAVE",wallpaper,1));
 CHECK(!setenv("AWDS_NATIVE_IMPORT","build/native/gallery-unused-seed.check",1));
#endif
 port_front_intro_enable(0);
 port_front_dual(1);
 port_campaign_progress_open(0);
 CHECK(!port_front_init());
 port_front_resume();
 void MainMenu_StartPageFlip(int,int);
 MainMenu_StartPageFlip(1,1);
 for(unsigned i=0;i<18;++i)CHECK(!port_front_draw(pixels));
 CHECK(gMenuButtons[0].active && !gMenuButtons[1].active);
 port_campaign_progress_open(1);
 port_campaign_progress_started();
 port_campaign_progress_open(0);
 MainMenu_StartPageFlip(1,1);
 for(unsigned i=0;i<18;++i)CHECK(!port_front_draw(pixels));
 CHECK(gMenuButtons[0].active && gMenuButtons[1].active);
 front_tap(PAD_KEY_DOWN);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_MODES);
 for(unsigned i=0;i<8;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN_SLOTS);
 CHECK(!port_front_draw(pixels));
 dump("build/native/campaign-save-flip.ppm");
 for(unsigned i=0;i<8;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN_SLOTS);
 dump("build/native/campaign-save-retail-assets.ppm");
 CHECK(!port_front_draw_top(pixels));
 dump("build/native/campaign-save-retail-upper.ppm");
 CHECK(!port_front_click(80,48) && port_front_screen()==PORT_FRONT_CAMPAIGN_SLOTS);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_CAMPAIGN && port_campaign_active_profile()==1);
 port_front_resume();
 MainMenu_StartPageFlip(6,1);
 for(unsigned i=0;i<18;++i)CHECK(!port_front_draw(pixels));
 CHECK(!gMenuButtons[4].active && gMenuButtons[5].active);
 MenuButton_Select(5);
 front_tap(PAD_BUTTON_A);
 for(unsigned i=0;i<18;++i)CHECK(!port_front_draw(pixels));
 CHECK(port_front_page()==8 && gMenuButtons[2].active);
 MenuButton_Select(2);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_DISPLAY);
 CHECK(!port_front_draw_top(pixels));
 static u32 before[256*192];
 memcpy(before,pixels,sizeof(before));
 front_tap(PAD_KEY_RIGHT);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_wallpaper_load()==CO_JAKE);
 CHECK(!port_front_draw_top(pixels) && memcmp(before,pixels,sizeof(before)));
 front_tap(PAD_BUTTON_B);
 CHECK(port_front_screen()==PORT_FRONT_MODES && port_front_page()==8);
 CHECK(!port_front_init() && port_front_wallpaper_load()==CO_JAKE);
 /* Source layout with every wallpaper unlocked, matching the supplied
  * Classic 1 screenshot. Check the source row coordinates and preview. */
 for(unsigned co=1;co<CO_COUNT;++co)gPlayRecords.coRecords[co].available=1;
 GameFlag_Set(63,1);GameFlag_Set(64,1);GameFlag_Set(65,1);
 CHECK(port_front_wallpaper_store(CO_COUNT));
 CHECK(!port_front_init());
 port_front_resume();
 MainMenu_StartPageFlip(8,1);
 for(unsigned i=0;i<18;++i)CHECK(!port_front_draw(pixels));
 MenuButton_Select(2);
 front_tap(PAD_BUTTON_A);
 CHECK(port_front_screen()==PORT_FRONT_DISPLAY);
 CHECK(!port_front_draw(pixels));
 dump("build/native/display-retail-assets.ppm");
 CHECK(!port_front_draw_top(pixels));
 dump("build/native/display-retail-upper.ppm");
 /* First item in column three is Sasha at (160,8), not Classic 1. */
 CHECK(!port_front_click(170,12) && port_front_wallpaper_load()==CO_SASHA);
 CHECK(!port_front_click(225,140)); /* INFO hides the name/frame layers. */
 CHECK(!port_front_draw(pixels));
 dump("build/native/display-picture-preview.ppm");
 front_tap(PAD_BUTTON_B);
 CHECK(port_front_screen()==PORT_FRONT_DISPLAY);
 CHECK(!port_front_click(170,108) && port_front_wallpaper_load()==CO_COUNT);
 front_tap(PAD_BUTTON_B);
 CHECK(port_front_screen()==PORT_FRONT_MODES && port_front_page()==8);
 port_front_close();
 remove(wallpaper);
 remove("build/native/gallery-campaign.check.2");
 puts("PASS: Campaign Continue finds the occupied profile, and Display changes and persists the menu wallpaper");
 return 0;
}

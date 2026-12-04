#include "native_audio.h"
#include "map_animation.h"
static unsigned dialogue_se_count,dialogue_wrong_se;
static void dialogue_se_sink(uint32_t id,int kind){if(kind==0 && id==0x10003)++dialogue_se_count;else if(kind==0)++dialogue_wrong_se;}
static int selection_dialogue_checks(void){
 u32 port_feedback_range_colour(u32,unsigned,unsigned,unsigned,int);
 port_campaign_reset();port_day_banner_enable(0);port_task_init(&runtime);port_event_prepare();CHECK(!port_task_start(&runtime,prepare));CHECK(!port_map_view_init());
 /* Native MapHeader has wider pointers, so use the logical source member,
  * not the retail byte offset 0x19 on the native struct. */
 unsigned map=MAP_STATE->unk_1c4->mapId,plain=0,sea=0;
 for(unsigned i=0;i<MAP_COUNT;++i){MAP_STATE->unk_1c4->mapId=i;CHECK(port_map_border_kind()==((Ov000_gMapHeaders[i].unk_18>>8)==1));if(port_map_border_kind())++plain;else ++sea;}
 CHECK(plain && sea);MAP_STATE->unk_1c4->mapId=map;
 u32 min=0xffffffff,max=0;for(unsigned frame=0;frame<128;++frame){u32 c=port_feedback_range_colour(0xff303030,frame,8,8,1);if(c<min)min=c;if(c>max)max=c;}CHECK(min!=max);CHECK(port_feedback_range_colour(0xfff8f8f8,0,0,0,0)==0xffb8b8b8);
 memset(MAP_STATE->units,0,MAP_UNIT_COUNT*sizeof(MapUnit));MapUnit *unit=Unit_Create(6,6,UNIT_MECH);CHECK(unit);unit->flags=0;Map_RebuildUnitTiles();unsigned fuel=unit->fuel,hp=unit->hp,dir,clock;
 CHECK(port_battle_select(6,6));CHECK(port_battle_selected_pose(MAP_STATE->actingUnitIndex,&dir,&clock) && dir==1 && clock==0);
 CHECK(!port_task_frame(&runtime));CHECK(port_battle_selected_pose(MAP_STATE->actingUnitIndex,&dir,&clock));CHECK(unit->x==6 && unit->y==6 && unit->fuel==fuel && unit->hp==hp);
 u32 pose[256*192];memset(pixels,0,sizeof(pixels));memset(pose,0,sizeof(pose));unsigned style=MAP_STATE->players[1].armyStyle;
 CHECK(!port_map_moving_draw_retail(pixels,UNIT_MECH,style,1,128,128,0));CHECK(!port_map_moving_draw_retail(pose,UNIT_MECH,style,1,128,128,8));CHECK(memcmp(pixels,pose,sizeof(pose)));
 MAP_STATE->cursorX=6;MAP_STATE->cursorY=6;port_map_camera_follow(1);CHECK(!port_map_camera_draw_current(pixels));dump("build/native/selected-mech-range.ppm");
 port_battle_cancel();CHECK(!port_battle_selected_pose(MAP_STATE->actingUnitIndex,&dir,&clock));
 CHECK(!port_front_init());port_audio_set_sink(dialogue_se_sink);dialogue_se_count=dialogue_wrong_se=0;
 port_front_event_context(0,5);port_front_event_text(32,0x3d000009);
 unsigned before=port_front_campaign_text_visible();for(unsigned i=0;i<40;++i){CHECK(!port_front_event_input(0));unsigned after=port_front_campaign_text_visible();CHECK(dialogue_se_count==after-before);}
 unsigned sounds=dialogue_se_count;CHECK(sounds>0);CHECK(!port_front_event_draw(pixels));CHECK(!port_front_event_draw(pixels));CHECK(dialogue_se_count==sounds);
 CHECK(!port_front_event_input(PAD_BUTTON_A));CHECK(dialogue_se_count>sounds && !dialogue_wrong_se);sounds=dialogue_se_count;
 for(unsigned i=0;i<6;++i)CHECK(!port_front_event_input(0));CHECK(dialogue_se_count==sounds);
 port_front_event_close();port_audio_set_sink(NULL);port_front_close();CHECK(!runtime.failed);
 puts("PASS: source dialogue glyph SE and render-pure sound dispatch, shimmering 3D movement range, stationary selected Mech pose/cancel without movement costs, and source plains/sea border flags across all map headers");return 0;
}

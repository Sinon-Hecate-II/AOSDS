/* The original CO screens are shared by single/dual display. The synthetic
 * fixture deliberately exercises the original Force Rank unlock boundary.
 * --capture PREFIX instead loads a disposable retail profile for comparison. */
#include "frontend.h"
#include "task_runtime.h"
#include "event_state.h"
#include "host_input.h"
#include "native_data.h"
#include "native_startup.h"
#include "native_presentation.h"
#include "retail_save.h"
#include "campaign_skills.h"
#include "game/co_data.h"
#include "game/play_records.h"
#include "game/skills.h"
#include "game/unlocks.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CHECK(c) do { if (!(c)) { fprintf(stderr, "CO layout check line %d: %s\n", __LINE__, #c); return 1; } } while (0)
static PortTaskRuntime runtime;
static u32 lower[256*192], upper[256*192];
static u32 expected[2][2][256*192]; /* [locked/unlocked][lower/upper] */

static void tap(u16 key)
{
    port_front_input(0); port_front_input(key); port_front_input(0);
}
static int tick(unsigned n)
{
    for (unsigned i=0; i<n; ++i) CHECK(!port_front_draw(lower));
    return 0;
}
static int open_cos(int dual)
{
    port_front_dual(dual); port_front_intro_enable(0); port_front_setup_enable(1);
    port_input_init(); CHECK(!port_front_init());
    CHECK(port_front_screen_swap_allowed());
    tap(PAD_BUTTON_A); CHECK(!tick(96));
    tap(PAD_KEY_DOWN); tap(PAD_KEY_DOWN); tap(PAD_BUTTON_A); CHECK(!tick(20));
    tap(PAD_BUTTON_A); CHECK(!tick(20));
    tap(PAD_BUTTON_A); CHECK(!tick(20));
    CHECK(port_front_screen()==PORT_FRONT_MAPS && port_front_map_id()==1);
    CHECK(port_front_screen_swap_allowed()==dual);
    tap(PAD_BUTTON_A); CHECK(!tick(20));
    CHECK(port_front_screen()==PORT_FRONT_CO_SETUP && port_front_screen_swap_allowed());
    CHECK(port_front_setup_co(1,0)==CO_JAKE);
    return 0;
}
static int capture(const char *path, int dual)
{
    CHECK(!port_front_draw(lower)); CHECK(!port_front_draw_top(upper));
    FILE *file=fopen(path,"wb"); CHECK(file);
    fprintf(file,"P6\n256 %u\n255\n",dual?384:192);
    if (dual) for (unsigned i=0;i<256*192;++i) {
        u32 c=upper[i]; u8 rgb[]={c>>16,c>>8,c}; fwrite(rgb,1,3,file);
    }
    for (unsigned i=0;i<256*192;++i) {
        u32 c=lower[i]; u8 rgb[]={c>>16,c>>8,c}; fwrite(rgb,1,3,file);
    }
    CHECK(!fclose(file)); return 0;
}
static int check_layout(int dual)
{
    GameFlag_Set(0x27,0);
    CHECK(!open_cos(dual));
    gPlayRecords.coRecords[CO_JAKE].experience=9000;
    unsigned start=port_front_setup_skill_set(1,0);
    /* Locked profile: L/R and X must not change or open Force Rank. */
    tap(PAD_BUTTON_R); tap(PAD_BUTTON_X);
    CHECK(port_front_setup_skill_set(1,0)==start);
    CHECK(!port_front_draw(lower)); CHECK(!port_front_draw_top(upper));
    if (dual) {
        CHECK(!memcmp(expected[0][0],lower,sizeof(lower)));
        CHECK(!memcmp(expected[0][1],upper,sizeof(upper)));
    } else {
        memcpy(expected[0][0],lower,sizeof(lower));
        memcpy(expected[0][1],upper,sizeof(upper));
    }
    /* Retail first-rank event has happened; all four sets are available. */
    GameFlag_Set(0x27,1);
    CHECK(!port_front_draw(lower)); CHECK(!port_front_draw_top(upper));
    if (dual) {
        CHECK(!memcmp(expected[1][0],lower,sizeof(lower)));
        CHECK(!memcmp(expected[1][1],upper,sizeof(upper)));
    } else {
        memcpy(expected[1][0],lower,sizeof(lower));
        memcpy(expected[1][1],upper,sizeof(upper));
    }
    /* Skill frame appears in both physical screens, not just the upper. */
    CHECK(memcmp(expected[0][0],expected[1][0],sizeof(lower)));
    CHECK(memcmp(expected[0][1],expected[1][1],sizeof(upper)));
    for (unsigned i=1;i<=4;++i) {
        tap(PAD_BUTTON_R); CHECK(port_front_setup_skill_set(1,0)==(start+i)%4);
    }
    CHECK(!port_front_click(72,168)); CHECK(port_front_setup_skill_set(1,0)==(start+3)%4);
    CHECK(!port_front_click(168,168)); CHECK(port_front_setup_skill_set(1,0)==start);
    /* A controller button has no selected CO and must not cycle a set. */
    tap(PAD_KEY_LEFT); tap(PAD_BUTTON_R); CHECK(port_front_setup_skill_set(1,0)==start);
    tap(PAD_KEY_RIGHT);
    /* Rank zero: X cannot open the editor; a ranked CO can open it. */
    gPlayRecords.coRecords[CO_JAKE].experience=0;
    tap(PAD_BUTTON_X); tap(PAD_BUTTON_A); CHECK(port_front_screen()==PORT_FRONT_RULES);
    tap(PAD_BUTTON_B); CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
    gPlayRecords.coRecords[CO_JAKE].experience=9000;
    CHECK(!port_front_click(240,112)); /* X/Skills touch target */
    CHECK(!port_front_draw(lower)); CHECK(!port_front_draw_top(upper));
    /* A confirms a skill rather than advancing to rules. */
    tap(PAD_BUTTON_X); tap(PAD_BUTTON_A); CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
    tap(PAD_BUTTON_B); CHECK(port_front_screen()==PORT_FRONT_CO_SETUP);
    u8 skills[4]; port_skill_read_for(CO_JAKE,start,skills); CHECK(skills[0]==SKILL_RANK_BRUISER);
    /* Restore synthetic state for the next layout. */
    CHECK(port_skill_write_for(CO_JAKE,start,(u8[4]){0}));
    tap(PAD_BUTTON_B); CHECK(port_front_screen()==PORT_FRONT_MAPS);
    CHECK(port_front_screen_swap_allowed()==dual);
    tap(PAD_BUTTON_B); CHECK(port_front_screen()==PORT_FRONT_START_VERSUS);
    CHECK(port_front_screen_swap_allowed());
    port_front_close(); return 0;
}
int main(int argc,char **argv)
{
    CHECK(port_native_ui_load() && port_native_startup_load() && port_native_presentation_load());
    port_task_init(&runtime); port_event_prepare(); port_input_init();
    if (argc==3 && !strcmp(argv[1],"--capture")) {
        CHECK(getenv("AWDS_RETAIL_SAVE") && port_retail_progress_load(0));
        printf("Imported Force Rank flag: %d; Jake rank: %u\n",GameFlag_IsSet(0x27),port_campaign_skill_rank(CO_JAKE));
        CHECK(GameFlag_IsSet(0x27));
        for(int dual=0;dual<2;++dual) {
            char path[1024]; CHECK(!open_cos(dual));
            snprintf(path,sizeof(path),"%s-%s.ppm",argv[2],dual?"dual":"single");
            CHECK(!capture(path,dual)); port_front_close();
        }
    } else {
        CHECK(argc==1);
        CHECK(getenv("AWDS_VERSUS_SKILLS") && getenv("AWDS_SAVE_FORMAT") && !strcmp(getenv("AWDS_SAVE_FORMAT"),"native"));
        /* No user save is read or written by the synthetic fixture. */
        CHECK(!check_layout(0)); CHECK(!check_layout(1));
        puts("PASS: identical locked/unlocked CO screens, L/R and touch skill sets, skill editor, rank gating, map swap policy and return");
    }
    CHECK(!runtime.failed); port_task_destroy_all(&runtime); return 0;
}

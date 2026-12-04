#include "../windows/launcher_changelog.h"
#include "../windows/launcher_ui_layout.h"
#include "../windows/launcher_save_import.h"
#include <stdio.h>
#include <stdlib.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"Failed at line %d: %s\n",__LINE__,#x);return 1;}}while(0)
int main(void)
{
 /* Validate the UI contract; check the current version against CHANGELOG.md
  * in check_contributor_docs.py instead of hard-coding each checkpoint. */
 CHECK(AWDS_CHECKPOINT_VERSION[0]==L'V' && wcslen(AWDS_CHECKPOINT_VERSION)>3);
 CHECK(wcsstr(AWDS_CHECKPOINT_TITLE,AWDS_CHECKPOINT_VERSION));
 size_t history_length=0;
 wchar_t *history=launcher_history_text(&history_length);
 /* The history may be shortened; validate its actual length, not an arbitrary minimum. */
 CHECK(history && history_length==wcslen(history) && history_length>0);
 CHECK(wcsstr(history,AWDS_CHECKPOINT_TITLE)==history);
 const wchar_t *at=history;
 for(size_t i=0;i<LAUNCHER_HISTORY_LINE_COUNT;i++){
  size_t n=wcslen(launcher_history_lines[i]);
  CHECK(wcsncmp(at,launcher_history_lines[i],n)==0 && at[n]==L'\r' && at[n+1]==L'\n');
  at+=n+2;
 }
 CHECK(*at==0 && wcsstr(history,L"V15 / RC8") && wcsstr(history,L"\u2022"));
 free(history);
 CHECK(launcher_control_spec(CHANGELOG_HISTORY)->role==CONTROL_HISTORY);
 CHECK(launcher_control_spec(CHANGELOG_HISTORY)->page==PAGE_CHANGELOG);
 int seen[CONTROL_END-LAUNCH]={0},pages[PAGE_COUNT]={0},nav_count=0;
 CHECK(LAUNCHER_CONTROL_COUNT==CONTROL_END-LAUNCH);
 for(unsigned i=0;i<LAUNCHER_CONTROL_COUNT;++i){
  const LauncherControlSpec *a=&launcher_controls[i];
  CHECK(a->id>=LAUNCH && a->id<CONTROL_END && ++seen[a->id-LAUNCH]==1);
  CHECK(a->page>=PAGE_ALL && a->page<PAGE_COUNT);
  if(a->page==PAGE_ALL){++nav_count;CHECK(a->role==CONTROL_NAV && a->x+a->w<SIDEBAR_WIDTH);}
  else {++pages[a->page];CHECK(a->x>=SIDEBAR_WIDTH);}
  CHECK(a->x>=12 && a->y>=32 && a->w>=70 && a->h>=32 && a->x+a->w<=CLIENT_WIDTH-12 && a->y+a->h<=CLIENT_HEIGHT-12);
  CHECK(launcher_control_spec(a->id)==a);
  if(a->page==PAGE_LAYOUT)CHECK(a->x>PAGE_OFFSET+PREVIEW_X+PREVIEW_WIDTH);
  for(unsigned j=i+1;j<LAUNCHER_CONTROL_COUNT;++j){
   const LauncherControlSpec *b=&launcher_controls[j];
   if(a->page==b->page || a->page==PAGE_ALL || b->page==PAGE_ALL)CHECK(a->x+a->w<=b->x || b->x+b->w<=a->x || a->y+a->h<=b->y || b->y+b->h<=a->y);
  }
 }
 CHECK(nav_count==5 && pages[PAGE_HOME]==5 && pages[PAGE_OPTIONS]==10 && pages[PAGE_LAYOUT]==4 && pages[PAGE_ABOUT]==1 && pages[PAGE_CHANGELOG]==2 && pages[PAGE_MODS]==0 && pages[PAGE_BINDINGS]==29);
 CHECK(launcher_control_spec(NAV_MODS)->page==PAGE_ALL);
 CHECK(wcscmp(launcher_control_spec(NAV_MODS)->caption,L"Mods")==0);
 CHECK(launcher_nav_page(NAV_MODS)==PAGE_MODS);
 CHECK(launcher_nav_page(NAV_HOME)==PAGE_HOME && launcher_nav_page(NAV_PLAY)==PAGE_HOME);
 CHECK(launcher_nav_page(NAV_OPTIONS)==PAGE_OPTIONS && launcher_nav_page(NAV_ABOUT)==PAGE_ABOUT);
 CHECK(wcscmp(AWDS_MODS_NOTICE,L"This feature is currently in development.")==0);
 CHECK(launcher_control_spec(FREE_TRANSPORT)->page==PAGE_OPTIONS);
 /* All Home actions remain in the left Quick Actions card after news removal. */
 const int home_actions[]={LAUNCH,OPTIONS,HOME_CHANGELOG,HOME_UPDATE,HOME_GITHUB};
 for(unsigned i=0;i<sizeof(home_actions)/sizeof(home_actions[0]);++i){
  const LauncherControlSpec *a=launcher_control_spec(home_actions[i]);
  CHECK(a && a->page==PAGE_HOME && a->x>=196 && a->x+a->w<=824);
  CHECK(a->y>=268 && a->y+a->h<=574);
 }
 CHECK(launcher_ui_scale(1920,1080)==100);
 CHECK(launcher_ui_scale(1024,600)==78);
 CHECK(launcher_ui_px(CLIENT_HEIGHT,78)<=600);
 CHECK(launcher_ui_scale(720,660)==60);
 CHECK(launcher_ui_px(CLIENT_WIDTH,60)==720);
 for(int retail=0;retail<=1;++retail){
  CHECK(import_action(IMPORT_DEST_MISSING,0,retail)==IMPORT_NEW);
  CHECK(import_action(IMPORT_DEST_MISSING,1,retail)==IMPORT_NEW);
  CHECK(import_action(IMPORT_DEST_FILE,0,retail)==IMPORT_REPLACE);
  CHECK(import_action(IMPORT_DEST_FILE,1,retail)==(retail?IMPORT_VALIDATE:IMPORT_WRONG_SOURCE));
  CHECK(import_action(IMPORT_DEST_UNAVAILABLE,0,retail)==IMPORT_UNAVAILABLE);
  CHECK(import_action(IMPORT_DEST_UNAVAILABLE,1,retail)==IMPORT_UNAVAILABLE);
  CHECK(wcsstr(import_question(IMPORT_NEW,retail),L"No "));
  CHECK(!wcsstr(import_question(IMPORT_NEW,retail),L"Replace"));
  CHECK(wcsstr(import_question(IMPORT_REPLACE,retail),L"exists"));
 }
 puts("Launcher UI geometry, page membership, scaling and save import decisions passed.");return 0;
}

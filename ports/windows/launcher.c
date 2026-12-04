#include "launcher_changelog.h"
/* Native Windows launcher. No game assets or SDL are needed by this process. */
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <commctrl.h>
#include <shellapi.h>
#include "launcher_artwork.h"
#include "launcher_ui_layout.h"
#include "launcher_setup_progress.h"
#include "launcher_save_import.h"
#include <wchar.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>
#include "launcher_update_config.h"
#include "../common/gameplay_options.h"
#include "launcher_update_schedule.h"
#include "screen_layout.h"
#include "windows_paths.h"
#include "../common/input_bindings.h"
#include "controller_input.h"

enum { SETUP_TIMER=1, GAME_TIMER=2, UPDATE_TIMER=3, CHECK_TIMER=4, INPUT_TIMER=6 };
static const COLORREF background=RGB(39,65,105), card=RGB(24,37,58), edge=RGB(81,105,145);
static const COLORREF ink=RGB(245,248,255), muted=RGB(190,207,229), accent=RGB(48,145,241);
static const COLORREF sidebar=RGB(24,37,58);
static HWND controls[CONTROL_END-LAUNCH];
static int single_screen, retail_format=1, draft_single, draft_retail;
static int free_transport, draft_free_transport;
static InputBindings saved_input,draft_input;
static int capture_id, capture_neutral, controller_available;
static wchar_t controller_status[160];
static HANDLE running_game, running_setup, running_update;
static SetupProgress setup_tracker;
static LONGLONG setup_log_offset;
static int setup_failed;
static wchar_t setup_phase[120]=L"";
static wchar_t setup_log[MAX_PATH]=L"";
static HANDLE install_lock=INVALID_HANDLE_VALUE;
static int update_enabled, update_pending, manual_update;
static long long last_check;
static wchar_t update_dir[MAX_PATH], update_worker[MAX_PATH], update_ini[MAX_PATH];
static wchar_t update_status[120]=L"Updates not configured";
static HFONT regular, heading, small, title_font, button_font, edit_font, play_font, icon_font;
static int ui_scale=100, client_width=CLIENT_WIDTH, client_height=CLIENT_HEIGHT;
static HBRUSH edit_brush;
static LauncherArtwork logo_artwork;
static int page;
static HWND hovered;
static ScreenLayout saved, draft;
static int editing, selected=1, dragging, resizing;
static POINT origin;
static ScreenRect initial;
static wchar_t executable[MAX_PATH], working[MAX_PATH], settings[MAX_PATH];
static wchar_t checkout[MAX_PATH], module_folder[MAX_PATH], worker_temp[MAX_PATH];
static HRSRC worker_resource;
static void prepare_rom(HWND window);
static void check_updates(HWND window,int manual);
static void poll_update(HWND window);
static void setup_controls(HWND window);
static void update_option_buttons(void);

static int is_file(const wchar_t *path)
{
 DWORD attributes=GetFileAttributesW(path);
 return attributes!=INVALID_FILE_ATTRIBUTES && !(attributes&FILE_ATTRIBUTE_DIRECTORY);
}

static int can_launch(void)
{
 return is_file(executable) && (worker_resource ? port_windows_has_prepared_assets(working) :
                                                   port_windows_has_assets(working));
}

static int clamp(int value,int low,int high)
{
 if(value<low)return low;
 if(value>high)return high;
 return value;
}

static void reset_setup_progress(void)
{
 setup_progress_reset(&setup_tracker);setup_log_offset=0;setup_failed=0;
 wcscpy(setup_phase,L"Starting ROM preparation…");
 setup_log[0]=L'\0';
}

static int configure_setup_log_path(void)
{
 int n=-1;
 if(worker_resource)n=swprintf(setup_log,MAX_PATH,L"%ls\\awds-setup.log",module_folder);
 else if(*checkout)n=swprintf(setup_log,MAX_PATH,L"%ls\\build\\launcher-setup.log",checkout);
 if(n<0 || n>=MAX_PATH){setup_log[0]=0;return 0;}
 /* Never read progress from a previous run while the new worker starts. */
 if(!DeleteFileW(setup_log)){
  DWORD error=GetLastError();
  if(error!=ERROR_FILE_NOT_FOUND && error!=ERROR_PATH_NOT_FOUND)return 0;
 }
 return 1;
}

static void poll_setup_progress(HWND window)
{
 if(!*setup_log)return;
 /* Python holds this file open for writing throughout extraction. Explicit
  * Win32 sharing and byte reads work even with UTF-8 diagnostics in the log. */
 HANDLE file=CreateFileW(setup_log,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
                         NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
 if(file==INVALID_HANDLE_VALUE)return;
 LARGE_INTEGER size,pos;pos.QuadPart=setup_log_offset;
 if(!GetFileSizeEx(file,&size)){CloseHandle(file);return;}
 if(size.QuadPart<pos.QuadPart){setup_progress_reset(&setup_tracker);pos.QuadPart=0;setup_log_offset=0;}
 if(!SetFilePointerEx(file,pos,NULL,FILE_BEGIN)){CloseHandle(file);return;}
 char bytes[4096];DWORD got;int changed=0;
 /* Bound work per UI tick; continue from the saved byte offset next time. */
 for(int i=0;i<64;++i){
  if(!ReadFile(file,bytes,sizeof(bytes),&got,NULL)||!got)break;
  setup_log_offset+=got;changed|=setup_progress_feed(&setup_tracker,bytes,got);
 }
 CloseHandle(file);
 if(changed){
  if(!MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,setup_tracker.phase,-1,setup_phase,120))
   wcscpy(setup_phase,L"Preparing game data…");
  InvalidateRect(window,NULL,FALSE);
 }
}

static void fill(HDC dc,RECT rect,COLORREF colour)
{
 HBRUSH brush=CreateSolidBrush(colour);
 FillRect(dc,&rect,brush);
 DeleteObject(brush);
}

static void label(HDC dc,HFONT font,COLORREF colour,int x,int y,const wchar_t *value)
{
 HGDIOBJ previous=SelectObject(dc,font);
 SetTextColor(dc,colour);
 SetBkMode(dc,TRANSPARENT);
 TextOutW(dc,x,y,value,(int)wcslen(value));
 SelectObject(dc,previous);
}

static RECT preview_rect(ScreenRect rect)
{
 return (RECT){PREVIEW_X+rect.x*3/4,PREVIEW_Y+rect.y*3/4,
               PREVIEW_X+(rect.x+rect.w)*3/4,PREVIEW_Y+(rect.y+rect.h)*3/4};
}

static void paint_screen(HDC dc,ScreenRect screen,int is_bottom)
{
 RECT rect=preview_rect(screen);
 COLORREF border=selected==is_bottom?accent:RGB(85,112,142);
 fill(dc,rect,border);
 RECT inside=rect;
 InflateRect(&inside,-2,-2);
 fill(dc,inside,is_bottom?RGB(26,67,65):RGB(36,56,80));
 const wchar_t *name=is_bottom?L"BOTTOM":L"TOP";
 label(dc,small,ink,rect.left+7,rect.top+6,name);
 wchar_t size[32];
 swprintf(size,32,L"%d × %d",screen.w,screen.h);
 if(rect.right-rect.left>=84 && rect.bottom-rect.top>=45)
  label(dc,small,muted,rect.left+7,rect.bottom-24,size);
 if(selected==is_bottom)
  fill(dc,(RECT){rect.right-GRIP,rect.bottom-GRIP,rect.right,rect.bottom},accent);
}

static void panel(HDC dc,RECT r,COLORREF colour,COLORREF outline,int radius)
{
 HBRUSH b=CreateSolidBrush(colour);HPEN p=CreatePen(PS_SOLID,1,outline);
 HGDIOBJ ob=SelectObject(dc,b),op=SelectObject(dc,p);
 RoundRect(dc,r.left,r.top,r.right,r.bottom,radius,radius);
 SelectObject(dc,op);SelectObject(dc,ob);DeleteObject(p);DeleteObject(b);
}
static void text_rect(HDC dc,HFONT font,COLORREF colour,RECT r,const wchar_t *value,UINT flags)
{
 HGDIOBJ old=SelectObject(dc,font);SetTextColor(dc,colour);SetBkMode(dc,TRANSPARENT);
 DrawTextW(dc,value,-1,&r,flags|DT_NOPREFIX);SelectObject(dc,old);
}
static void line(HDC dc,int x,int y,int xx,int yy,COLORREF colour)
{
 HPEN p=CreatePen(PS_SOLID,1,colour);HGDIOBJ old=SelectObject(dc,p);
 MoveToEx(dc,x,y,NULL);LineTo(dc,xx,yy);SelectObject(dc,old);DeleteObject(p);
}

static void progress_bar(HDC dc,RECT outer,int percent,const wchar_t *phase)
{
 int bounded=clamp(percent,0,100);
 panel(dc,outer,RGB(20,28,36),RGB(64,83,94),10);
 RECT inner=outer;
 InflateRect(&inner,-2,-2);
 fill(dc,inner,RGB(17,25,32));
 RECT fill_rect=inner;
 fill_rect.right=inner.left+((inner.right-inner.left)*bounded)/100;
 if(fill_rect.right<inner.left+6 && bounded>0)fill_rect.right=inner.left+6;
 if(bounded>0)fill(dc,fill_rect,accent);
 wchar_t percent_text[16];
 swprintf(percent_text,16,L"%d%%",bounded);
 label(dc,small,ink,outer.right+12,outer.top-2,percent_text);
 if(phase && *phase)text_rect(dc,small,muted,(RECT){outer.left,outer.top-25,outer.right+50,outer.top-3},phase,DT_SINGLELINE|DT_END_ELLIPSIS);
}
static void gradient(HDC dc,RECT r,COLORREF top,COLORREF bottom)
{
 TRIVERTEX v[2]={{r.left,r.top,GetRValue(top)<<8,GetGValue(top)<<8,GetBValue(top)<<8,0},
  {r.right,r.bottom,GetRValue(bottom)<<8,GetGValue(bottom)<<8,GetBValue(bottom)<<8,0}};
 GRADIENT_RECT g={0,1};
 if(!GradientFill(dc,v,2,&g,1,GRADIENT_FILL_RECT_V))fill(dc,r,top);
}
static int draw_art(HDC dc,RECT r,const LauncherArtwork *art)
{
 if(!art->bitmap || art->width<=0 || art->height<=0)return 0;
 HDC image=CreateCompatibleDC(dc);if(!image)return 0;
 HGDIOBJ old=SelectObject(image,art->bitmap);
 int sw=art->width,sh=art->height,w=r.right-r.left,h=r.bottom-r.top;
 int dw=w,dh=h;
 if(sw*h>sh*w)dh=sh*w/sw;else dw=sw*h/sh;
 if(dw<1)dw=1;if(dh<1)dh=1;
 int x=r.left+(w-dw)/2,y=r.top+(h-dh)/2;
 BLENDFUNCTION blend={AC_SRC_OVER,0,255,AC_SRC_ALPHA};
 BOOL ok=AlphaBlend(dc,x,y,dw,dh,image,0,0,sw,sh,blend);
 SelectObject(image,old);DeleteDC(image);return ok!=0;
}
static void paint_artwork(HDC dc,RECT r)
{
 int state=SaveDC(dc);if(!state)return;
 IntersectClipRect(dc,r.left,r.top,r.right,r.bottom);
 gradient(dc,r,RGB(34,95,171),RGB(24,48,89));
 for(int x=r.left-240;x<r.right+240;x+=36)line(dc,x,r.top,x+240,r.bottom,RGB(45,85,136));
 for(int y=r.top;y<r.bottom;y+=36)line(dc,r.left,y,r.right,y,RGB(45,85,136));
 RECT logo={r.left+20,r.top+10,r.left+(r.right-r.left)*57/100,r.bottom-10};
 if(!draw_art(dc,logo,&logo_artwork)){
  text_rect(dc,title_font,ink,(RECT){logo.left+8,logo.top+4,logo.right,logo.top+(logo.bottom-logo.top)/2},L"ADVANCED",DT_SINGLELINE|DT_VCENTER);
  label(dc,heading,RGB(255,211,178),logo.left+8,(r.top+r.bottom)/2,L"ORBITAL STRIKE DS");
 }
 RestoreDC(dc,state);
}
static void paint_sidebar(HDC dc)
{
 gradient(dc,(RECT){0,0,SIDEBAR_WIDTH,CLIENT_HEIGHT},sidebar,RGB(29,45,70));
 line(dc,SIDEBAR_WIDTH-1,0,SIDEBAR_WIDTH-1,CLIENT_HEIGHT,edge);
 line(dc,18,670,166,670,edge);
 text_rect(dc,small,muted,(RECT){18,682,168,721},L"Advanced Orbital Strike DS",DT_WORDBREAK);
 label(dc,small,muted,18,724,AWDS_CHECKPOINT_VERSION);
}
static void paint_home(HDC dc)
{
 paint_artwork(dc,(RECT){SIDEBAR_WIDTH,0,CLIENT_WIDTH,218});
 /* The dashboard now contains only actionable controls and installation status. */
 panel(dc,(RECT){196,218,824,574},card,edge,12);
 label(dc,regular,ink,214,233,L"⚡  Quick Actions");
 panel(dc,(RECT){836,218,1184,341},card,edge,12);
 label(dc,regular,ink,852,230,L"Game Information");
 int ready=can_launch();
 label(dc,small,muted,852,263,L"Version:");
 text_rect(dc,small,ink,(RECT){955,263,1168,283},AWDS_CHECKPOINT_VERSION,DT_RIGHT|DT_SINGLELINE);
 label(dc,small,muted,852,286,L"Build Date:");
 wchar_t build_date[32];MultiByteToWideChar(CP_ACP,0,__DATE__,-1,build_date,32);
 text_rect(dc,small,ink,(RECT){955,286,1168,306},build_date,DT_RIGHT|DT_SINGLELINE);
 label(dc,small,muted,852,309,L"Game Data:");
 text_rect(dc,small,ready?RGB(69,218,132):RGB(250,194,111),(RECT){955,309,1168,329},ready?L"● Ready":L"Not prepared",DT_RIGHT|DT_SINGLELINE);
 panel(dc,(RECT){836,353,1184,574},card,edge,12);
 label(dc,regular,ink,852,365,L"Update Status");
 text_rect(dc,small,muted,(RECT){852,400,1168,558},update_status,DT_WORDBREAK);
 panel(dc,(RECT){196,588,1184,730},card,edge,12);
 const wchar_t *state=running_setup?L"Preparing Your Game":running_update?L"Updating Launcher":update_pending?L"Update Recovery Required":running_game?L"Game Running":setup_failed?L"Preparation Failed":ready?L"Ready to Play":L"Preparing Your Game";
 label(dc,regular,ink,214,601,state);
 if(running_setup)progress_bar(dc,(RECT){214,679,1100,697},setup_tracker.percent,setup_phase);
 else if(setup_failed && !running_update && !update_pending && !running_game)text_rect(dc,regular,muted,(RECT){214,636,1168,705},L"Preparation failed. See the setup log and retry from Play or Options.",DT_WORDBREAK);
 else if(ready && !running_update && !update_pending)progress_bar(dc,(RECT){214,679,1100,697},100,running_game?L"Game data installed — game running":L"Game data installed. Select Play to continue.");
 else text_rect(dc,regular,muted,(RECT){214,636,1168,705},running_update?update_status:update_pending?L"Use Check for Updates to recover the interrupted update.":running_game?L"Close the running game before starting another session.":ready?L"Your game data is installed. Select Play to continue.":L"Select Play to prepare the game from your matching Nintendo DS ROM.",DT_WORDBREAK);
}
static void paint(HWND window)
{
 PAINTSTRUCT ps;HDC output=BeginPaint(window,&ps);
 HDC buffer=CreateCompatibleDC(output);HBITMAP bitmap=buffer?CreateCompatibleBitmap(output,CLIENT_WIDTH,CLIENT_HEIGHT):NULL;
 HDC dc=bitmap?buffer:output;HGDIOBJ previous=bitmap?SelectObject(dc,bitmap):NULL;
 int direct_state=0;
 if(!bitmap && ui_scale!=100){direct_state=SaveDC(output);SetMapMode(output,MM_ANISOTROPIC);SetWindowExtEx(output,CLIENT_WIDTH,CLIENT_HEIGHT,NULL);SetViewportExtEx(output,client_width,client_height,NULL);}
 gradient(dc,(RECT){0,0,CLIENT_WIDTH,CLIENT_HEIGHT},RGB(40,82,142),RGB(35,54,91));
 paint_sidebar(dc);
 if(page==PAGE_HOME)paint_home(dc);
 else{
 int content_state=SaveDC(dc);
 SetWindowOrgEx(dc,-PAGE_OFFSET,0,NULL);
 label(dc,small,muted,34,29,L"ADVANCED ORBITAL STRIKE DS");
 label(dc,heading,ink,32,55,page==PAGE_OPTIONS?L"Options":page==PAGE_LAYOUT?L"Screen layout":page==PAGE_CHANGELOG?L"Changelog":page==PAGE_MODS?L"Mods":page==PAGE_BINDINGS?L"Input bindings":L"About");
 if(page==PAGE_OPTIONS){
  label(dc,small,muted,34,102,L"Manage display, saves, installation and gameplay options.");
  panel(dc,(RECT){32,142,868,255},card,edge,12);
  label(dc,regular,ink,52,159,L"Display");label(dc,small,muted,52,190,L"Single screen: swap displays with your configured key.");
  panel(dc,(RECT){32,267,868,380},card,edge,12);
  label(dc,regular,ink,52,284,L"Save data");label(dc,small,muted,52,315,L"Choose your save format or import existing DS progress.");
  panel(dc,(RECT){32,392,868,505},card,edge,12);
  label(dc,regular,ink,52,409,L"Installation & updates");label(dc,small,muted,52,440,L"Prepare ROM assets or check for a new GitHub release.");
  text_rect(dc,small,muted,(RECT){52,470,495,493},update_status,DT_SINGLELINE|DT_END_ELLIPSIS);
  panel(dc,(RECT){32,517,868,592},card,edge,12);
  label(dc,regular,ink,52,530,L"Gameplay rules");
  label(dc,small,muted,52,558,L"AWBW-style free transport loading and unloading.");
  label(dc,small,muted,32,662,L"Settings apply to the next game launch when you select Save changes.");
 }else if(page==PAGE_BINDINGS){
  label(dc,small,muted,34,102,L"Select a binding, then press a key or controller input. Escape cancels capture.");
  panel(dc,(RECT){32,136,868,600},card,edge,12);
  label(dc,regular,ink,52,143,L"DS control");label(dc,regular,ink,252,143,L"Keyboard");label(dc,regular,ink,544,143,L"Controller");
  for(int i=0;i<INPUT_COUNT;i++){wchar_t name[64];MultiByteToWideChar(CP_UTF8,0,input_action_names[i],-1,name,64);label(dc,regular,ink,52,180+i*32,name);}
  text_rect(dc,small,muted,(RECT){32,672,868,694},controller_status,DT_SINGLELINE|DT_END_ELLIPSIS);
  label(dc,small,muted,32,704,L"Conflicts swap assignments. Save changes in Options to apply on next launch.");
 }else if(page==PAGE_LAYOUT){
  label(dc,small,muted,34,103,L"Drag a screen to move it; drag its corner to resize. Original 4:3 ratio is preserved.");
  fill(dc,(RECT){PREVIEW_X-1,PREVIEW_Y-1,PREVIEW_X+PREVIEW_WIDTH+1,PREVIEW_Y+PREVIEW_HEIGHT+1},edge);
  fill(dc,(RECT){PREVIEW_X,PREVIEW_Y,PREVIEW_X+PREVIEW_WIDTH,PREVIEW_Y+PREVIEW_HEIGHT},RGB(12,18,24));
  for(int y=16;y<PREVIEW_HEIGHT;y+=16)for(int x=16;x<PREVIEW_WIDTH;x+=16)SetPixelV(dc,PREVIEW_X+x,PREVIEW_Y+y,RGB(50,67,77));
  paint_screen(dc,draft.top,0);paint_screen(dc,draft.bottom,1);
  label(dc,regular,ink,636,143,L"Layout presets");
  label(dc,small,muted,636,330,L"Keyboard shortcuts");label(dc,small,muted,636,358,L"1 / 2    Select screen");
  label(dc,small,muted,636,384,L"Arrows    Move");label(dc,small,muted,636,410,L"Shift + arrows    Resize");
  label(dc,small,muted,636,460,L"Changes are kept in Options");label(dc,small,muted,636,482,L"until you select Save changes.");
 }else if(page==PAGE_MODS){
  panel(dc,(RECT){32,142,868,268},card,edge,12);
  label(dc,title_font,ink,52,164,L"Mod support");
  text_rect(dc,regular,muted,(RECT){52,211,840,248},AWDS_MODS_NOTICE,DT_WORDBREAK);
 }else if(page==PAGE_ABOUT){
  panel(dc,(RECT){32,142,868,483},card,edge,12);
  label(dc,title_font,ink,52,164,L"Advanced Orbital Strike DS");
  label(dc,regular,muted,52,213,AWDS_CHECKPOINT_VERSION);
  text_rect(dc,regular,muted,(RECT){52,260,840,410},L"An independent native Windows port of Advance Wars: Dual Strike. Bring your own matching AWRE Nintendo DS ROM; game data is prepared locally. Not affiliated with Nintendo or Intelligent Systems.",DT_WORDBREAK);
 }else if(page==PAGE_CHANGELOG){
  label(dc,small,muted,34,102,L"Full release history — scroll with the mouse wheel or Page Up / Page Down.");
  panel(dc,(RECT){32,142,868,676},card,edge,12);
  label(dc,small,muted,32,705,L"Ctrl+Home / Ctrl+End: first / last entry");
 }
 if(content_state)RestoreDC(dc,content_state);
 }
 if(bitmap){
  if(ui_scale==100)BitBlt(output,ps.rcPaint.left,ps.rcPaint.top,ps.rcPaint.right-ps.rcPaint.left,ps.rcPaint.bottom-ps.rcPaint.top,dc,ps.rcPaint.left,ps.rcPaint.top,SRCCOPY);
  else {SetStretchBltMode(output,HALFTONE);SetBrushOrgEx(output,0,0,NULL);StretchBlt(output,0,0,client_width,client_height,dc,0,0,CLIENT_WIDTH,CLIENT_HEIGHT,SRCCOPY);}
  SelectObject(dc,previous);DeleteObject(bitmap);
 }
 if(direct_state)RestoreDC(output,direct_state);
 if(buffer)DeleteDC(buffer);EndPaint(window,&ps);
}
static int control_page(int id)
{
 const LauncherControlSpec *spec=launcher_control_spec(id);
 return spec?spec->page:-1;
}
/* Set-1 scan codes from Win32 key messages to SDL physical scancodes.
 * High bit 0x100 denotes an extended (E0) scan code. */
typedef struct KeyScan { unsigned win,sdl; } KeyScan;
static const KeyScan key_scans[]={
 {0x1e,4},{0x30,5},{0x2e,6},{0x20,7},{0x12,8},{0x21,9},{0x22,10},{0x23,11},{0x17,12},{0x24,13},{0x25,14},{0x26,15},{0x32,16},{0x31,17},{0x18,18},{0x19,19},{0x10,20},{0x13,21},{0x1f,22},{0x14,23},{0x16,24},{0x2f,25},{0x11,26},{0x2d,27},{0x15,28},{0x2c,29},
 {2,30},{3,31},{4,32},{5,33},{6,34},{7,35},{8,36},{9,37},{10,38},{11,39},
 {0x1c,40},{1,41},{0x0e,42},{0x0f,43},{0x39,44},{0x0c,45},{0x0d,46},{0x1a,47},{0x1b,48},{0x2b,49},{0x27,51},{0x28,52},{0x29,53},{0x33,54},{0x34,55},{0x35,56},{0x56,100},
 {0x3b,58},{0x3c,59},{0x3d,60},{0x3e,61},{0x3f,62},{0x40,63},{0x41,64},{0x42,65},{0x43,66},{0x44,67},{0x57,68},{0x58,69},
 {0x152,73},{0x147,74},{0x149,75},{0x153,76},{0x14f,77},{0x151,78},{0x14d,79},{0x14b,80},{0x150,81},{0x148,82},
 {0x135,84},{0x37,85},{0x4a,86},{0x4e,87},{0x11c,88},{0x4f,89},{0x50,90},{0x51,91},{0x4b,92},{0x4c,93},{0x4d,94},{0x47,95},{0x48,96},{0x49,97},{0x52,98},{0x53,99}
};
static int key_from_message(LPARAM lp){
 unsigned scan=((unsigned long)lp>>16)&0x1ff;
 for(unsigned i=0;i<sizeof key_scans/sizeof *key_scans;i++)if(key_scans[i].win==scan)return (int)key_scans[i].sdl;
 return -1;
}
static void key_caption(int key,wchar_t out[80]){
 for(unsigned i=0;i<sizeof key_scans/sizeof *key_scans;i++)if((int)key_scans[i].sdl==key){
  if(GetKeyNameTextW((LONG)(key_scans[i].win<<16),out,80))return;
 }
 swprintf(out,80,L"Scancode %d",key);
}
static void refresh_bindings(void){
 for(int i=0;i<INPUT_COUNT;i++){
  wchar_t text[80];key_caption(draft_input.key[i],text);
  SetWindowTextW(controls[BIND_KEY_FIRST+i-LAUNCH],capture_id==BIND_KEY_FIRST+i?L"Press a key…":text);
  MultiByteToWideChar(CP_UTF8,0,input_pad_name(draft_input.pad[i]),-1,text,80);
  SetWindowTextW(controls[BIND_PAD_FIRST+i-LAUNCH],capture_id==BIND_PAD_FIRST+i?L"Press a controller input…":text);
 }
 SetWindowTextW(controls[BIND_ENABLE-LAUNCH],draft_input.controller_enabled?L"Controller: On":L"Controller: Off");
}
static void finish_binding(HWND window,int value){
 int pad=capture_id>=BIND_PAD_FIRST;
 int action=capture_id-(pad?BIND_PAD_FIRST:BIND_KEY_FIRST);
 if(value>=0 && !input_rebind(&draft_input,action,pad,value))return;
 capture_id=0;capture_neutral=0;refresh_bindings();InvalidateRect(window,NULL,FALSE);
}
static void poll_bindings(HWND window){
 uint32_t state=controller_poll();
 const char *name=controller_name();wchar_t status[160]=L"";
 if(name){wchar_t wide[112]=L"Mapped controller";MultiByteToWideChar(CP_UTF8,0,name,-1,wide,112);swprintf(status,160,L"Connected: %ls",wide);}
 else wcscpy(status,!controller_available?L"SDL2 controller service unavailable (keyboard works).":controller_count()?L"No mapped controller — SDL mapping required.":L"No controller connected. Connect one to bind buttons.");
 if(wcscmp(status,controller_status)){wcscpy(controller_status,status);InvalidateRect(window,NULL,FALSE);}
 if(capture_id>=BIND_PAD_FIRST && capture_id<=BIND_PAD_LAST && GetForegroundWindow()==window){
  if(!state)capture_neutral=1;
  else if(capture_neutral){
   capture_neutral=0;
   /* Only capture a single input; a diagonal or chord is ambiguous. */
   if(!(state&(state-1)))for(int i=0;i<INPUT_PAD_COUNT;i++)if(state&(UINT32_C(1)<<i)){finish_binding(window,i);break;}
  }
 }else capture_neutral=0;
}
static void show_page(HWND window,int next)
{
 if(page==PAGE_BINDINGS && next!=PAGE_BINDINGS){KillTimer(window,INPUT_TIMER);controller_close();capture_id=0;capture_neutral=0;}
 int opening_history=next==PAGE_CHANGELOG && page!=PAGE_CHANGELOG;
 page=next;editing=page==PAGE_OPTIONS || page==PAGE_LAYOUT || page==PAGE_BINDINGS;
 if(page==PAGE_BINDINGS){controller_available=controller_open(1);controller_status[0]=0;refresh_bindings();poll_bindings(window);SetTimer(window,INPUT_TIMER,50,NULL);}
 for(int id=LAUNCH;id<CONTROL_END;++id)ShowWindow(controls[id-LAUNCH],(control_page(id)==page || control_page(id)==PAGE_ALL)?SW_SHOW:SW_HIDE);
 int first=page==PAGE_HOME?LAUNCH:page==PAGE_OPTIONS?DISPLAY_MODE:page==PAGE_LAYOUT?STACKED:page==PAGE_BINDINGS?BIND_KEY_FIRST:page==PAGE_ABOUT?NAV_ABOUT:page==PAGE_MODS?NAV_MODS:CHANGELOG_HISTORY;
 if(!IsWindowEnabled(controls[first-LAUNCH]))first=page==PAGE_HOME?OPTIONS:page==PAGE_LAYOUT?LAYOUT_BACK:page==PAGE_OPTIONS?BACK:NAV_HOME;
 SetFocus(controls[first-LAUNCH]);
 if(opening_history){
  HWND history=controls[CHANGELOG_HISTORY-LAUNCH];
  SendMessageW(history,EM_SETSEL,0,0);
  SendMessageW(history,EM_SCROLLCARET,0,0);
 }
 for(unsigned i=0;i<LAUNCHER_CONTROL_COUNT;++i)
  if(launcher_controls[i].role==CONTROL_NAV)InvalidateRect(controls[launcher_controls[i].id-LAUNCH],NULL,FALSE);
 InvalidateRect(window,NULL,FALSE);
}
static void back_page(HWND window)
{
 show_page(window,page==PAGE_LAYOUT || page==PAGE_BINDINGS?PAGE_OPTIONS:PAGE_HOME);
}
static void find_checkout(wchar_t folder[MAX_PATH])
{
 while(wcslen(folder)>=3){
  wchar_t script[MAX_PATH];
  if(swprintf(script,MAX_PATH,L"%ls\\ports\\tools\\setup_launcher_game.py",folder)>=0 &&
     is_file(script)){
   wcscpy(checkout,folder);
   return;
  }
  wchar_t *slash=wcsrchr(folder,L'\\');
  if(!slash || (slash==folder+2 && !slash[1]))break;
  if(slash==folder+2)++slash;
  *slash=L'\0';
 }
}

/* Release archives put both executables at the root of the matching source. */
static int has_prebuilt_game(void)
{
 wchar_t path[MAX_PATH];
 return *checkout && !_wcsicmp(checkout,module_folder) &&
        swprintf(path,MAX_PATH,L"%ls\\awds_battle_live.exe",module_folder)>=0 &&
        is_file(path);
}

static void refresh_game_paths(void)
{
 if(worker_resource){
  swprintf(executable,MAX_PATH,L"%ls\\awds_battle_live.exe",module_folder);
  wcscpy(working,module_folder);
  return;
 }
 wchar_t local_game[MAX_PATH];
 if(*checkout && !has_prebuilt_game() &&
    swprintf(local_game,MAX_PATH,L"%ls\\build\\launcher-play\\awds_battle_live.exe",checkout)>=0 &&
    is_file(local_game)){
  wcscpy(executable,local_game);
  wcscpy(working,checkout);
  return;
 }
 swprintf(executable,MAX_PATH,L"%ls\\awds_battle_live.exe",module_folder);
 wcscpy(working,module_folder);
 wchar_t folder[MAX_PATH];
 wcscpy(folder,module_folder);
 if(port_windows_find_assets(folder))wcscpy(working,folder);
}

static void init_paths(void)
{
 wchar_t folder[MAX_PATH];
 if(!port_windows_module_folder(module_folder) || wcslen(module_folder)+32>=MAX_PATH)return;
 wcscpy(folder,module_folder);
 worker_resource=FindResourceW(NULL,MAKEINTRESOURCEW(101),MAKEINTRESOURCEW(10));
 find_checkout(folder);
 refresh_game_paths();
 DWORD length=GetEnvironmentVariableW(L"LOCALAPPDATA",folder,MAX_PATH);
 if(length && length<MAX_PATH-40){
  wcscat(folder,L"\\AWDS Native Port");
  CreateDirectoryW(folder,NULL);
  swprintf(settings,MAX_PATH,L"%ls\\launcher.ini",folder);
 }
}

static int save_options(HWND window)
{
 char value[SCREEN_LAYOUT_TEXT_SIZE];
 wchar_t wide[SCREEN_LAYOUT_TEXT_SIZE];
 screen_layout_format(value,draft);
 MultiByteToWideChar(CP_ACP,0,value,-1,wide,SCREEN_LAYOUT_TEXT_SIZE);
 if(!*settings || !WritePrivateProfileStringW(L"Display",L"Layout",wide,settings)){
  MessageBoxW(window,L"The screen layout could not be saved.",L"Screen layout",MB_OK|MB_ICONERROR);
  return 0;
 }
 char bindings[AWDS_INPUT_TEXT_SIZE];wchar_t wide_bindings[AWDS_INPUT_TEXT_SIZE];
 input_format(bindings,&draft_input);
 MultiByteToWideChar(CP_UTF8,0,bindings,-1,wide_bindings,AWDS_INPUT_TEXT_SIZE);
 if(!WritePrivateProfileStringW(L"Input",L"Bindings",wide_bindings,settings) ||
    !WritePrivateProfileStringW(L"Display",L"SingleScreen",draft_single?L"1":L"0",settings) ||
    !WritePrivateProfileStringW(L"Save",L"RetailFormat",draft_retail?L"1":L"0",settings) ||
    !WritePrivateProfileStringW(L"Gameplay",L"FreeTransport",draft_free_transport?L"1":L"0",settings)){
  MessageBoxW(window,L"The launcher settings could not be saved.",L"Options",MB_OK|MB_ICONERROR);
  return 0;
 }
 saved=draft;
 single_screen=draft_single;
 retail_format=draft_retail;
 free_transport=draft_free_transport;
 saved_input=draft_input;
 return 1;
}

static int game_idle(HWND window)
{
 if(running_update || update_pending){
  MessageBoxW(window,L"Finish the launcher update first.",L"Advanced Orbital Strike DS",MB_OK|MB_ICONINFORMATION);
  return 0;
 }
 if(running_setup){
  MessageBoxW(window,L"Wait for ROM setup to finish.",L"Advanced Orbital Strike DS",MB_OK|MB_ICONINFORMATION);
  return 0;
 }
 if(!running_game)return 1;
 if(WaitForSingleObject(running_game,0)==WAIT_TIMEOUT){
  MessageBoxW(window,L"Close the running game first.",L"Advanced Orbital Strike DS",MB_OK|MB_ICONINFORMATION);
  return 0;
 }
 CloseHandle(running_game);
 running_game=NULL;
 KillTimer(window,GAME_TIMER);
 return 1;
}

static HANDLE start_game_process(HWND window,wchar_t *command,ScreenLayout layout,int retail,const wchar_t *log_name)
{
 STARTUPINFOW startup={0};
 PROCESS_INFORMATION process;
 char value[SCREEN_LAYOUT_TEXT_SIZE];
 startup.cb=sizeof(startup);
 screen_layout_format(value,layout);
 char bindings[AWDS_INPUT_TEXT_SIZE];input_format(bindings,&saved_input);
 if(!SetEnvironmentVariableA(AWDS_INPUT_ENV,bindings) ||
    !SetEnvironmentVariableA(SCREEN_LAYOUT_ENV,value) ||
    !SetEnvironmentVariableA("AWDS_SAVE_FORMAT",retail?"retail":"native") ||
    !SetEnvironmentVariableA(AWDS_FREE_TRANSPORT_ENV,free_transport?"1":"0") ||
    !SetEnvironmentVariableA("AWDS_LAUNCHER_WORKDIR","1")){
  SetEnvironmentVariableA(AWDS_INPUT_ENV,NULL);
 SetEnvironmentVariableA(SCREEN_LAYOUT_ENV,NULL);
  SetEnvironmentVariableA("AWDS_SAVE_FORMAT",NULL);
 SetEnvironmentVariableA(AWDS_FREE_TRANSPORT_ENV,NULL);
  SetEnvironmentVariableA("AWDS_LAUNCHER_WORKDIR",NULL);
  MessageBoxW(window,L"Could not apply the launcher settings.",L"Launch",MB_OK|MB_ICONERROR);
  return NULL;
 }
 wchar_t log_path[MAX_PATH];
 SECURITY_ATTRIBUTES inherit={sizeof(inherit),NULL,TRUE};
 HANDLE log=INVALID_HANDLE_VALUE,input=INVALID_HANDLE_VALUE;
 if(swprintf(log_path,MAX_PATH,L"%ls\\%ls",working,log_name)>=0)
  log=CreateFileW(log_path,GENERIC_WRITE,FILE_SHARE_READ,&inherit,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
 input=CreateFileW(L"NUL",GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,&inherit,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
 BOOL started=FALSE;
 if(log!=INVALID_HANDLE_VALUE && input!=INVALID_HANDLE_VALUE){
  startup.dwFlags|=STARTF_USESTDHANDLES;
  startup.hStdOutput=startup.hStdError=log;startup.hStdInput=input;
  started=CreateProcessW(executable,command,NULL,NULL,TRUE,CREATE_NO_WINDOW,NULL,working,&startup,&process);
 }
 if(log!=INVALID_HANDLE_VALUE)CloseHandle(log);
 if(input!=INVALID_HANDLE_VALUE)CloseHandle(input);
 SetEnvironmentVariableA(AWDS_INPUT_ENV,NULL);
 SetEnvironmentVariableA(SCREEN_LAYOUT_ENV,NULL);
 SetEnvironmentVariableA("AWDS_SAVE_FORMAT",NULL);
 SetEnvironmentVariableA(AWDS_FREE_TRANSPORT_ENV,NULL);
  SetEnvironmentVariableA("AWDS_LAUNCHER_WORKDIR",NULL);
 if(!started){
  MessageBoxW(window,L"Windows could not start the game. Check that SDL2.dll is in the same folder as the game executable.",L"Launch",MB_OK|MB_ICONERROR);
  return NULL;
 }
 CloseHandle(process.hThread);
 return process.hProcess;
}

static void launch_game(HWND window)
{
 if(!game_idle(window))return;
 refresh_game_paths();
 if(!can_launch()){
  prepare_rom(window);
  return;
 }
 wchar_t command[MAX_PATH+32];
 swprintf(command,MAX_PATH+32,L"\"%ls\" %ls --log",executable,single_screen?L"-s":L"-ds");
 running_game=start_game_process(window,command,saved,retail_format,L"awds-launch.log");
 if(running_game)SetTimer(window,GAME_TIMER,250,NULL);
 setup_controls(window);
}

static void update_option_buttons(void)
{
 SetWindowTextW(controls[DISPLAY_MODE-LAUNCH],draft_single?L"Display: Single screen":L"Display: Two screens");
 SetWindowTextW(controls[SAVE_MODE-LAUNCH],draft_retail?L"Save format: Retail":L"Save format: Native");
 SetWindowTextW(controls[FREE_TRANSPORT-LAUNCH],draft_free_transport?L"Free transport: On":L"Free transport: Off");
}

/* Compare actual file identities, so an alias or junction to the active
 * save does not cause an unnecessary rewrite. */
static int same_save_file(const wchar_t *source,const wchar_t *destination)
{
 HANDLE a=CreateFileW(source,0,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
 HANDLE b=CreateFileW(destination,0,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
 BY_HANDLE_FILE_INFORMATION x,y;
 int same=a!=INVALID_HANDLE_VALUE && b!=INVALID_HANDLE_VALUE &&
  GetFileInformationByHandle(a,&x) && GetFileInformationByHandle(b,&y) &&
  x.dwVolumeSerialNumber==y.dwVolumeSerialNumber && x.nFileIndexHigh==y.nFileIndexHigh && x.nFileIndexLow==y.nFileIndexLow;
 if(a!=INVALID_HANDLE_VALUE)CloseHandle(a);
 if(b!=INVALID_HANDLE_VALUE)CloseHandle(b);
 return same;
}

/* Resolve the same filename as retail_save.c, including developer overrides.
 * Relative overrides are interpreted from the child's game working directory. */
static int import_destination_path(wchar_t path[MAX_PATH],int retail)
{
 wchar_t value[MAX_PATH],joined[MAX_PATH];
 if(!*working)return 0;
 DWORD n=GetEnvironmentVariableW(retail?L"AWDS_RETAIL_SAVE":L"AWDS_NATIVE_IMPORT",value,MAX_PATH);
 if(n>=MAX_PATH)return 0;
 if(!n)wcscpy(value,retail?L"awds-retail.sav":L"awds-imported.save");
 int drive=value[0] && value[1]==L':';
 int rooted=value[0]==L'\\' || value[0]==L'/';
 int unc=rooted && (value[1]==L'\\' || value[1]==L'/');
 if(drive && value[2]!=L'\\' && value[2]!=L'/')return 0; /* ambiguous per-drive relative path */
 if(drive || unc){wcscpy(joined,value);}
 else if(rooted){
  if(working[1]!=L':')return 0;
  if(swprintf(joined,MAX_PATH,L"%lc:%ls",working[0],value)<0)return 0;
 }else if(swprintf(joined,MAX_PATH,L"%ls\\%ls",working,value)<0)return 0;
 n=GetFullPathNameW(joined,MAX_PATH,path,NULL);
 return n && n<MAX_PATH;
}
static ImportDestination import_destination_state(const wchar_t *path)
{
 DWORD attributes=GetFileAttributesW(path);
 if(attributes!=INVALID_FILE_ATTRIBUTES)
  return attributes&FILE_ATTRIBUTE_DIRECTORY?IMPORT_DEST_UNAVAILABLE:IMPORT_DEST_FILE;
 DWORD error=GetLastError();
 return error==ERROR_FILE_NOT_FOUND?IMPORT_DEST_MISSING:IMPORT_DEST_UNAVAILABLE;
}

static void show_import_error(HWND window,DWORD status,const wchar_t *destination)
{
 wchar_t log_path[MAX_PATH],detail[640]=L"",message[1600];
 if(swprintf(log_path,MAX_PATH,L"%ls\\awds-import.log",working)>=0){
  HANDLE log=CreateFileW(log_path,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
  if(log!=INVALID_HANDLE_VALUE){
   char bytes[639];DWORD n=0;
   if(ReadFile(log,bytes,sizeof(bytes),&n,NULL) && n){
    if(!MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,bytes,(int)n,detail,639))
     MultiByteToWideChar(CP_ACP,0,bytes,(int)n,detail,639);
   }
   CloseHandle(log);
  }
 }
 swprintf(message,1600,L"Import failed (exit %lu). Your source save was not modified.\n\n%ls\n\nDestination: %ls\n\nSee awds-import.log in:\n%ls",(unsigned long)status,*detail?detail:L"The game returned no diagnostic text.",destination,working);
 MessageBoxW(window,message,L"Import retail save",MB_OK|MB_ICONERROR);
}

static void import_game_save(HWND window)
{
 if(!game_idle(window))return;
 refresh_game_paths();
 if(!is_file(executable)){
  MessageBoxW(window,L"Keep awds_battle_live.exe beside the launcher before importing a retail save.",L"Import retail save",MB_OK|MB_ICONINFORMATION);
  return;
 }
 wchar_t source[MAX_PATH]=L"";
 OPENFILENAMEW picker={0};
 picker.lStructSize=sizeof(picker);
 picker.hwndOwner=window;
 picker.lpstrFilter=L"Retail DS save (*.sav;*.dsv)\0*.sav;*.dsv\0All files\0*.*\0";
 picker.lpstrFile=source;
 picker.nMaxFile=MAX_PATH;
 picker.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
 if(!GetOpenFileNameW(&picker))return;
 wchar_t path[MAX_PATH];
 if(!import_destination_path(path,draft_retail)){
  MessageBoxW(window,L"Could not resolve the save destination. Check the game folder and any AWDS save-path environment overrides.",L"Import retail save",MB_OK|MB_ICONERROR);return;
 }
 ImportDestination destination=import_destination_state(path);
 ImportAction action=import_action(destination,destination==IMPORT_DEST_FILE && same_save_file(source,path),draft_retail);
 if(action==IMPORT_UNAVAILABLE){
  wchar_t message[640];swprintf(message,640,L"Cannot access the save destination. Check that its parent folder exists, is writable and that the destination is not a directory.\n\n%ls",path);
  MessageBoxW(window,message,L"Import retail save",MB_OK|MB_ICONERROR);return;
 }
 if(action==IMPORT_WRONG_SOURCE){
  MessageBoxW(window,L"Choose the original retail .sav or .dsv, not the converted native destination.",L"Import retail save",MB_OK|MB_ICONINFORMATION);return;
 }
 int already_active=action==IMPORT_VALIDATE;
 wchar_t prompt[1400];
 swprintf(prompt,1400,L"%ls\n\nSource: %ls\nDestination: %ls\n\nSave format: %ls. %ls",
  import_question(action,draft_retail),source,path,draft_retail?L"Retail DS":L"Native",
  draft_retail!=retail_format?L"This format will become active if the import succeeds.":L"The active format will remain unchanged.");
 if(MessageBoxW(window,prompt,L"Import retail save",MB_OKCANCEL|MB_ICONQUESTION|(action==IMPORT_REPLACE?MB_DEFBUTTON2:MB_DEFBUTTON1))!=IDOK)return;
 /* Avoid silently replacing a file that appeared while the confirmation was open. */
 if(action==IMPORT_NEW && import_destination_state(path)!=IMPORT_DEST_MISSING){
  MessageBoxW(window,L"The destination changed during confirmation. Select Import retail save again to review it.",L"Import retail save",MB_OK|MB_ICONWARNING);return;
 }
 /* Stage under an ASCII filename so Unicode source paths work with the
  * game's existing portable command-line importer. */
 wchar_t temp[MAX_PATH];
 if(!GetTempFileNameW(working,L"aws",0,temp))goto copy_error;
 if(!CopyFileW(source,temp,FALSE)){
  DeleteFileW(temp);
  goto copy_error;
 }
 DWORD staged_attributes=GetFileAttributesW(temp);
 if(staged_attributes!=INVALID_FILE_ATTRIBUTES && (staged_attributes&FILE_ATTRIBUTE_READONLY))
  SetFileAttributesW(temp,staged_attributes&~FILE_ATTRIBUTE_READONLY);
 wchar_t command[2*MAX_PATH+32];
 const wchar_t *name=wcsrchr(temp,L'\\');
 swprintf(command,2*MAX_PATH+32,L"\"%ls\" %ls \"%ls\"",executable,already_active?L"--check-retail-save":L"--import-save",name?name+1:temp);
 HANDLE child=start_game_process(window,command,draft,draft_retail,L"awds-import.log");
 if(child){
  DWORD status=1;
  if(WaitForSingleObject(child,INFINITE)==WAIT_OBJECT_0)GetExitCodeProcess(child,&status);
  CloseHandle(child);
  if(status)show_import_error(window,status,path);
  else{
   /* Only commit the chosen save format, not unrelated draft display settings. */
   if(draft_retail!=retail_format && (!*settings || !WritePrivateProfileStringW(L"Save",L"RetailFormat",draft_retail?L"1":L"0",settings))){
    MessageBoxW(window,L"The save is ready, but the selected format could not be saved. Use Save changes or select the format again before playing.",L"Import retail save",MB_OK|MB_ICONWARNING);
   }else{
    retail_format=draft_retail;
    update_option_buttons();setup_controls(window);
    wchar_t message[640];
    swprintf(message,640,L"%ls\n\nActive save: %ls",already_active?L"Retail save verified. No replacement was needed.":L"Retail progress and maps imported successfully.",path);
    MessageBoxW(window,message,L"Import retail save",MB_OK|MB_ICONINFORMATION);
   }
  }
 }
 DeleteFileW(temp);
 return;
copy_error:
 MessageBoxW(window,L"Could not stage the save in the game folder.",L"Import retail save",MB_OK|MB_ICONERROR);
}

static void setup_controls(HWND window)
{
 int idle=!running_setup && !running_update && !update_pending && !running_game;
 EnableWindow(controls[LAUNCH-LAUNCH],idle);
 EnableWindow(controls[OPTIONS-LAUNCH],!running_update);
 EnableWindow(controls[NAV_PLAY-LAUNCH],idle);EnableWindow(controls[NAV_OPTIONS-LAUNCH],!running_update);
 EnableWindow(controls[HOME_UPDATE-LAUNCH],!running_setup && !running_update && !running_game && (update_enabled || update_pending));
 EnableWindow(controls[HOME_GITHUB-LAUNCH],AWDS_UPDATE_REPO[0]!=0);
 SetWindowTextW(controls[LAUNCH-LAUNCH],running_setup?L"Preparing game…":running_update?L"Updating…":running_game?L"Game running":update_pending?L"Update required":can_launch()?L"Play":L"Set up game");
 for(int id=LAUNCH;id<CONTROL_END;++id){
  if(id==STACKED||id==SIDE_BY_SIDE||id==BOTTOM_FOCUS||id==SAVE||id==DISPLAY_MODE||id==SAVE_MODE||id==FREE_TRANSPORT||id==EDIT_LAYOUT||id==EDIT_BINDINGS|| (id>=BIND_KEY_FIRST && id<=BIND_RESET))
   EnableWindow(controls[id-LAUNCH],!running_update);
 }
 EnableWindow(controls[IMPORT_SAVE-LAUNCH],idle);
 EnableWindow(controls[PREPARE_ROM-LAUNCH],idle);
 EnableWindow(controls[CHECK_UPDATES-LAUNCH],!running_setup && !running_update && !running_game && (update_enabled || update_pending));
 SetWindowTextW(controls[CHECK_UPDATES-LAUNCH],running_update?L"Updating…":update_pending?L"Retry update":L"Check for updates");
 SetWindowTextW(controls[HOME_UPDATE-LAUNCH],running_update?L"Updating…":update_pending?L"Retry update":L"Check for Updates");
 SetWindowTextW(controls[PREPARE_ROM-LAUNCH],running_setup?L"Preparing game…":L"Prepare from ROM…");
 if(GetParent(GetFocus())==window && !IsWindowEnabled(GetFocus())){
  HWND fallback=controls[(page==PAGE_HOME?OPTIONS:page==PAGE_OPTIONS?BACK:page==PAGE_LAYOUT?LAYOUT_BACK:NAV_HOME)-LAUNCH];
  if(IsWindowEnabled(fallback))SetFocus(fallback);
 }
 InvalidateRect(window,NULL,FALSE);
}

/* Updates are available only in embedded, explicitly configured builds.
 * Hold an exclusive per-install lock across checks and hand off to the worker
 * before replacing the running launcher. No network request in the UI thread. */
static int safe_update_path(const wchar_t *path)
{
 DWORD a=GetFileAttributesW(path);
 return a==INVALID_FILE_ATTRIBUTES || !(a&FILE_ATTRIBUTE_REPARSE_POINT);
}

static int init_updates(void)
{
 if(!worker_resource || !*module_folder || wcslen(module_folder)+48>=MAX_PATH)return 1;
 wchar_t self[MAX_PATH], lock[MAX_PATH], pending[MAX_PATH], stamp[32];
 DWORD length=GetModuleFileNameW(NULL,self,MAX_PATH);
 if(!length || length>=MAX_PATH)return 1;
 const wchar_t *base=wcsrchr(self,L'\\');
 if(!base || _wcsicmp(base+1,L"awds_launcher.exe"))return 1;
 swprintf(update_dir,MAX_PATH,L"%ls\\.awds-update",module_folder);
 swprintf(update_worker,MAX_PATH,L"%ls\\worker.exe",update_dir);
 swprintf(update_ini,MAX_PATH,L"%ls\\.awds-update.ini",module_folder);
 swprintf(pending,MAX_PATH,L"%ls\\pending.json",update_dir);
 update_pending=is_file(pending);
 update_enabled=AWDS_UPDATE_REPO[0]!=L'\0';
 if(!update_enabled && !update_pending)return 1;
 swprintf(lock,MAX_PATH,L"%ls\\.awds-launcher.lock",module_folder);
 if(!safe_update_path(update_dir) || !safe_update_path(update_worker) ||
    !safe_update_path(update_ini) || !safe_update_path(pending) || !safe_update_path(lock))return 0;
 install_lock=CreateFileW(lock,GENERIC_READ|GENERIC_WRITE,0,NULL,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
 if(install_lock==INVALID_HANDLE_VALUE)return 0;
 GetPrivateProfileStringW(L"Update",L"LastAttempt",L"0",stamp,32,update_ini);
 last_check=wcstoll(stamp,NULL,10);
 wcscpy(update_status,update_pending?L"Interrupted update — recovery required":L"Automatic updates: once every 24 hours");
 if(!update_pending){DeleteFileW(update_worker);RemoveDirectoryW(update_dir);} /* retry cleanup later */
 return 1;
}

static int stage_update_worker(void)
{
 if(!safe_update_path(update_dir) || !safe_update_path(update_worker))return 0;
 if(!CreateDirectoryW(update_dir,NULL) && GetLastError()!=ERROR_ALREADY_EXISTS)return 0;
 if(update_pending && is_file(update_worker))return 1;
 HGLOBAL resource=LoadResource(NULL,worker_resource);
 const void *data=resource?LockResource(resource):NULL;
 DWORD size=SizeofResource(NULL,worker_resource), written=0;
 if(!data || !size)return 0;
 HANDLE file=CreateFileW(update_worker,GENERIC_WRITE,0,NULL,CREATE_ALWAYS,FILE_ATTRIBUTE_NORMAL,NULL);
 if(file==INVALID_HANDLE_VALUE)return 0;
 BOOL ok=WriteFile(file,data,size,&written,NULL);
 CloseHandle(file);
 if(!ok || written!=size){DeleteFileW(update_worker);return 0;}
 return 1;
}

static HANDLE start_update_worker(int apply)
{
 wchar_t command[3*MAX_PATH+256];
 /* Pass a relative install path to avoid Windows trailing-slash quoting. */
 if(apply)swprintf(command,3*MAX_PATH+256,L"\"%ls\" --update-apply . %lu",update_worker,(unsigned long)GetCurrentProcessId());
 else swprintf(command,3*MAX_PATH+256,L"\"%ls\" --update-check . %ls %ls",update_worker,AWDS_UPDATE_REPO,AWDS_RELEASE_VERSION);
 STARTUPINFOW startup={0};PROCESS_INFORMATION process;
 startup.cb=sizeof(startup);
 if(!CreateProcessW(update_worker,command,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,module_folder,&startup,&process))return NULL;
 CloseHandle(process.hThread);
 return process.hProcess;
}

static void handoff_update(HWND window)
{
 if(!stage_update_worker())goto failed;
 HANDLE worker=start_update_worker(1);
 if(!worker)goto failed;
 CloseHandle(worker);
 DestroyWindow(window); /* releases the installation lock on exit */
 return;
failed:
 wcscpy(update_status,L"Update staged — use Options to retry");
 setup_controls(window);
 MessageBoxW(window,L"Could not start the updater. Use Check for updates to retry.",L"AOSDS update",MB_OK|MB_ICONERROR);
}

static void check_updates(HWND window,int manual)
{
 if(running_update || running_setup || running_game){
  if(manual)MessageBoxW(window,L"Close the game and wait for setup to finish before checking for updates.",L"AOSDS update",MB_OK|MB_ICONINFORMATION);
  return;
 }
 if(!update_pending && *update_dir){
  wchar_t pending[MAX_PATH];swprintf(pending,MAX_PATH,L"%ls\\pending.json",update_dir);
  if(is_file(pending)){update_pending=1;setup_controls(window);}
 }
 if(update_pending){if(manual || !editing)handoff_update(window);return;}
 if(!update_enabled)return;
 DeleteFileW(update_worker);RemoveDirectoryW(update_dir); /* previous helper may have just exited */
 if(!manual && editing)return;
 if(manual && editing){
  char old_layout[SCREEN_LAYOUT_TEXT_SIZE], new_layout[SCREEN_LAYOUT_TEXT_SIZE];
  screen_layout_format(old_layout,saved);screen_layout_format(new_layout,draft);
  if(strcmp(old_layout,new_layout) || draft_single!=single_screen || draft_retail!=retail_format || draft_free_transport!=free_transport || !input_equal(&draft_input,&saved_input)){
   MessageBoxW(window,L"Save or cancel your pending options changes before checking for updates.",L"AOSDS update",MB_OK|MB_ICONINFORMATION);
   return;
  }
 }
 long long now=(long long)time(NULL);
 if(!awds_update_due(now,last_check,manual))return;
 if(!stage_update_worker()){
  wcscpy(update_status,L"Could not prepare update worker");
  InvalidateRect(window,NULL,FALSE);
  if(manual)MessageBoxW(window,L"Could not prepare the update worker.",L"AOSDS update",MB_OK|MB_ICONERROR);
  return;
 }
 /* Persist attempts (including offline failures) to prevent retry storms. */
 wchar_t stamp[32];swprintf(stamp,32,L"%lld",now);
 if(!WritePrivateProfileStringW(L"Update",L"LastAttempt",stamp,update_ini)){
  DeleteFileW(update_worker);
  wcscpy(update_status,L"Could not save update schedule");
  InvalidateRect(window,NULL,FALSE);
  last_check=now;
  if(manual)MessageBoxW(window,L"Could not save update schedule.",L"AOSDS update",MB_OK|MB_ICONERROR);
  return;
 }
 last_check=now;
 manual_update=manual;
 if(!SetTimer(window,UPDATE_TIMER,250,NULL)){DeleteFileW(update_worker);return;}
 running_update=start_update_worker(0);
 if(!running_update){
  KillTimer(window,UPDATE_TIMER);DeleteFileW(update_worker);
  wcscpy(update_status,L"Could not start update check");
  InvalidateRect(window,NULL,FALSE);
  if(manual)MessageBoxW(window,L"Could not start update check.",L"AOSDS update",MB_OK|MB_ICONERROR);
  return;
 }
 wcscpy(update_status,L"Checking GitHub / downloading update…");
 setup_controls(window);
}

static void poll_update(HWND window)
{
 if(!running_update || WaitForSingleObject(running_update,0)==WAIT_TIMEOUT)return;
 DWORD result=1;GetExitCodeProcess(running_update,&result);
 CloseHandle(running_update);running_update=NULL;KillTimer(window,UPDATE_TIMER);
 if(result==10){
  update_pending=1;
  wcscpy(update_status,L"Installing verified update…");
  setup_controls(window);
  handoff_update(window);
  return;
 }
 DeleteFileW(update_worker);RemoveDirectoryW(update_dir);
 const wchar_t *message=result==0?L"You are up to date.":result==2?L"No accessible stable release yet.":L"Update check failed — see awds-update.log";
 wcscpy(update_status,message);
 setup_controls(window);
 if(manual_update)MessageBoxW(window,message,L"AOSDS update",MB_OK|(result==1?MB_ICONWARNING:MB_ICONINFORMATION));
}

static void remove_worker_file(void)
{
 if(*worker_temp){
  DeleteFileW(worker_temp);
  worker_temp[0]=L'\0';
 }
}

static int stage_worker(void)
{
 HGLOBAL handle=LoadResource(NULL,worker_resource);
 const void *data=handle?LockResource(handle):NULL;
 DWORD size=SizeofResource(NULL,worker_resource);
 wchar_t temp_directory[MAX_PATH], reservation[MAX_PATH];
 DWORD length=GetTempPathW(MAX_PATH,temp_directory);
 if(!size || !data || !length || length>=MAX_PATH ||
    !GetTempFileNameW(temp_directory,L"aws",0,reservation))return 0;
 if(swprintf(worker_temp,MAX_PATH,L"%ls.exe",reservation)<0 ||
    !MoveFileW(reservation,worker_temp)){
  DeleteFileW(reservation);
  worker_temp[0]=L'\0';
  return 0;
 }
 HANDLE file=CreateFileW(worker_temp,GENERIC_WRITE,0,NULL,TRUNCATE_EXISTING,
                         FILE_ATTRIBUTE_TEMPORARY,NULL);
 DWORD written=0;
 if(file!=INVALID_HANDLE_VALUE){
  WriteFile(file,data,size,&written,NULL);
  CloseHandle(file);
 }
 if(written==size)return 1;
 remove_worker_file();
 return 0;
}

static void prepare_rom(HWND window)
{
 if(!game_idle(window))return;
 if(worker_resource && !is_file(executable)){
  MessageBoxW(window,L"Keep awds_battle_live.exe beside the launcher.",L"ROM setup",MB_OK|MB_ICONERROR);
  return;
 }
 if(!worker_resource && !*checkout){
  MessageBoxW(window,L"Open the launcher from inside the source checkout so it can find the setup scripts.",L"ROM setup",MB_OK|MB_ICONINFORMATION);
  return;
 }
 wchar_t python[MAX_PATH];
 if(!worker_resource){
  DWORD length=SearchPathW(NULL,L"python.exe",NULL,MAX_PATH,python,NULL);
  if(!length || length>=MAX_PATH){
   MessageBoxW(window,L"Add Python 3.11 or newer to PATH, then reopen the launcher. See docs/setup.md.",L"ROM setup",MB_OK|MB_ICONERROR);
   return;
  }
 }

 wchar_t rom[MAX_PATH]=L"";
 OPENFILENAMEW picker={0};
 picker.lStructSize=sizeof(picker);
 picker.hwndOwner=window;
 picker.lpstrFilter=L"Nintendo DS ROM (*.nds)\0*.nds\0";
 picker.lpstrFile=rom;
 picker.nMaxFile=MAX_PATH;
 picker.Flags=OFN_FILEMUSTEXIST|OFN_PATHMUSTEXIST|OFN_NOCHANGEDIR;
 if(!GetOpenFileNameW(&picker))return;

 reset_setup_progress();
 if(!configure_setup_log_path()){
  MessageBoxW(window,L"Could not clear the previous setup log. Close any program using it and retry.",L"ROM setup",MB_OK|MB_ICONERROR);
  return;
 }
 wchar_t command[3*MAX_PATH+64];
 const wchar_t *program=python;
 const wchar_t *directory=checkout;
 if(worker_resource){
  if(!stage_worker()){
   MessageBoxW(window,L"Could not unpack the embedded setup tool.",L"ROM setup",MB_OK|MB_ICONERROR);
   return;
  }
  program=worker_temp;
  directory=module_folder;
  // Use a relative install path to avoid quoting a trailing drive-root slash.
  swprintf(command,3*MAX_PATH+64,L"\"%ls\" \"%ls\" .",program,rom);
 }else{
  swprintf(command,3*MAX_PATH+64,L"\"%ls\" \"%ls\\ports\\tools\\setup_launcher_game.py\" \"%ls\"%ls",
           program,checkout,rom,has_prebuilt_game()?L" --prebuilt":L"");
 }
 STARTUPINFOW startup={0};
 PROCESS_INFORMATION process;
 startup.cb=sizeof(startup);
 if(!SetTimer(window,SETUP_TIMER,250,NULL)){
  remove_worker_file();
  MessageBoxW(window,L"Could not start monitoring ROM setup.",L"ROM setup",MB_OK|MB_ICONERROR);
  return;
 }
 if(!CreateProcessW(program,command,NULL,NULL,FALSE,CREATE_NO_WINDOW,NULL,
                    directory,&startup,&process)){
  KillTimer(window,SETUP_TIMER);
  remove_worker_file();
  MessageBoxW(window,L"Could not start the ROM setup tool.",L"ROM setup",MB_OK|MB_ICONERROR);
  return;
 }
 CloseHandle(process.hThread);
 running_setup=process.hProcess;
 setup_controls(window);
 InvalidateRect(window,NULL,FALSE);
}


static void poll_setup(HWND window)
{
 if(!running_setup)return;
 poll_setup_progress(window);
 if(WaitForSingleObject(running_setup,0)==WAIT_TIMEOUT)return;
 DWORD status=1;
 GetExitCodeProcess(running_setup,&status);
 CloseHandle(running_setup);
 running_setup=NULL;
 remove_worker_file();
 KillTimer(window,SETUP_TIMER);
 refresh_game_paths();
 setup_controls(window);
 if(status==0 && can_launch()){
  setup_tracker.percent=100;
  show_page(window,PAGE_HOME);
  if(worker_resource)launch_game(window);
  else MessageBoxW(window,L"The game is ready. Select Launch to play.",L"ROM setup",MB_OK|MB_ICONINFORMATION);
 }else{
  setup_failed=1;InvalidateRect(window,NULL,FALSE);
  MessageBoxW(window,worker_resource?L"Setup failed. See awds-setup.log beside the launcher.":
              L"Setup failed. See build\\launcher-setup.log for details and docs/setup.md for requirements.",
              L"ROM setup",MB_OK|MB_ICONERROR);
 }
}

static void start_drag(HWND window,int x,int y)
{
 RECT rect=preview_rect(selected?draft.bottom:draft.top);
 POINT point={x,y};
 RECT grip={rect.right-GRIP,rect.bottom-GRIP,rect.right,rect.bottom};
 resizing=PtInRect(&grip,point)!=0;
 if(!resizing){
  RECT bottom=preview_rect(draft.bottom),top=preview_rect(draft.top);
  if(PtInRect(&bottom,point))selected=1;
  else if(PtInRect(&top,point))selected=0;
  else return;
 }
 initial=selected?draft.bottom:draft.top;
 origin=point;
 dragging=1;
 SetCapture(window);
 InvalidateRect(window,NULL,FALSE);
}

static void resize_screen(ScreenRect *rect,int scale)
{
 int max_width=(SCREEN_LAYOUT_WIDTH-rect->x)/4;
 int max_height=(SCREEN_LAYOUT_HEIGHT-rect->y)/3;
 scale=clamp(scale,SCREEN_LAYOUT_MIN_SCALE,max_width<max_height?max_width:max_height);
 rect->w=scale*4;
 rect->h=scale*3;
}

static void update_drag(HWND window,int x,int y)
{
 int dx=(x-origin.x)*4/3,dy=(y-origin.y)*4/3;
 ScreenRect rect=initial;
 if(resizing){
  resize_screen(&rect,rect.w/4+(4*dx+3*dy)/25);
 }else{
  rect.x=clamp(rect.x+dx,0,SCREEN_LAYOUT_WIDTH-rect.w);
  rect.y=clamp(rect.y+dy,0,SCREEN_LAYOUT_HEIGHT-rect.h);
 }
 if(selected)draft.bottom=rect;
 else draft.top=rect;
 InvalidateRect(window,NULL,FALSE);
}

static int edit_key(HWND window,WPARAM key)
{
 if(key=='1' || key=='2'){
  selected=key=='2';
 }else if(key>=VK_LEFT && key<=VK_DOWN){
  ScreenRect *rect=selected?&draft.bottom:&draft.top;
  int dx=(key==VK_RIGHT)-(key==VK_LEFT);
  int dy=(key==VK_DOWN)-(key==VK_UP);
  if(GetKeyState(VK_SHIFT)<0){
   resize_screen(rect,rect->w/4+dx+dy);
  }else{
   rect->x=clamp(rect->x+4*dx,0,SCREEN_LAYOUT_WIDTH-rect->w);
   rect->y=clamp(rect->y+4*dy,0,SCREEN_LAYOUT_HEIGHT-rect->h);
  }
 }else return 0;
 InvalidateRect(window,NULL,FALSE);
 return 1;
}

static LRESULT CALLBACK button_hover(HWND control,UINT message,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR data)
{
 (void)id;(void)data;
 if(message==WM_MOUSEMOVE && hovered!=control){
  HWND old=hovered;hovered=control;if(old)InvalidateRect(old,NULL,FALSE);
  TRACKMOUSEEVENT tracking={sizeof(tracking),TME_LEAVE,control,0};TrackMouseEvent(&tracking);InvalidateRect(control,NULL,FALSE);
 }else if(message==WM_MOUSELEAVE || message==WM_NCDESTROY){if(hovered==control){hovered=NULL;InvalidateRect(control,NULL,FALSE);}}
 return DefSubclassProc(control,message,wp,lp);
}
static int create_control(HWND window,const LauncherControlSpec *spec)
{
 int history=spec->role==CONTROL_HISTORY;
 int x=launcher_ui_px(spec->x,ui_scale), y=launcher_ui_px(spec->y,ui_scale);
 int w=launcher_ui_px(spec->x+spec->w,ui_scale)-x,h=launcher_ui_px(spec->y+spec->h,ui_scale)-y;
 HWND control=CreateWindowExW(0,history?L"EDIT":L"BUTTON",spec->caption,
  WS_CHILD|WS_TABSTOP|(history?(ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL|WS_VSCROLL):BS_OWNERDRAW),x,y,w,h,window,(HMENU)(INT_PTR)spec->id,GetModuleHandleW(NULL),NULL);
 if(!control)return 0;
 controls[spec->id-LAUNCH]=control;
 SendMessageW(control,WM_SETFONT,(WPARAM)(history?edit_font:button_font),FALSE);
 if(history){
  size_t length=0;
  wchar_t *text=launcher_history_text(&length);
  if(!text)return 0;
  /* Do not truncate at the EDIT control's default 32K input limit. */
  SendMessageW(control,EM_SETLIMITTEXT,(WPARAM)length,0);
  SendMessageW(control,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(6,10));
  int loaded=SetWindowTextW(control,text) && (size_t)GetWindowTextLengthW(control)==length;
  free(text);
  if(!loaded)return 0;
 }else SetWindowSubclass(control,button_hover,1,0);
 return 1;
}

static LRESULT CALLBACK window_proc(HWND window,UINT message,WPARAM wparam,LPARAM lparam)
{
 switch(message){
 case WM_CREATE:
  for(unsigned i=0;i<LAUNCHER_CONTROL_COUNT;++i)if(!create_control(window,&launcher_controls[i]))return -1;
  update_option_buttons();setup_controls(window);show_page(window,PAGE_HOME);
  launcher_artwork_load(&logo_artwork);
  if(update_enabled || update_pending)SetTimer(window,CHECK_TIMER,1000,NULL);
  return 0;
 case WM_DRAWITEM:{
  const DRAWITEMSTRUCT *item=(const DRAWITEMSTRUCT *)lparam;
  const LauncherControlSpec *spec=launcher_control_spec(item->CtlID);
  if(!spec)return FALSE;
  int nav=spec->role==CONTROL_NAV;
  int active=nav && ((spec->id==NAV_HOME && page==PAGE_HOME)||(spec->id==NAV_OPTIONS && editing)||(spec->id==NAV_MODS && page==PAGE_MODS)||(spec->id==NAV_ABOUT && (page==PAGE_ABOUT||page==PAGE_CHANGELOG)));
  int primary=spec->role==CONTROL_PRIMARY || active;
  int disabled=(item->itemState&ODS_DISABLED)!=0;
  COLORREF surface=disabled?RGB(38,49,68):primary?accent:nav?sidebar:RGB(42,55,79);
  if(!disabled && (item->itemState&ODS_SELECTED))surface=primary?RGB(28,102,200):RGB(57,75,105);
  else if(!disabled && hovered==item->hwndItem)surface=primary?RGB(69,160,255):RGB(49,70,101);
  RECT rect=item->rcItem;
  fill(item->hDC,rect,nav?sidebar:spec->in_card?card:background);
  panel(item->hDC,rect,surface,primary&&!disabled?surface:nav?surface:edge,8);
  if(primary && !disabled && !(item->itemState&ODS_SELECTED)){
   int saved_dc=SaveDC(item->hDC);HRGN clip=CreateRoundRectRgn(rect.left+1,rect.top+1,rect.right-1,rect.bottom-1,8,8);
   if(saved_dc && clip){ExtSelectClipRgn(item->hDC,clip,RGN_AND);gradient(item->hDC,rect,surface,RGB(28,94,197));}
   if(saved_dc)RestoreDC(item->hDC,saved_dc);if(clip)DeleteObject(clip);
  }
  wchar_t value[80];GetWindowTextW(item->hwndItem,value,80);
  InflateRect(&rect,-8,-3);
  int action=spec->id==LAUNCH||spec->id==OPTIONS||spec->id==HOME_CHANGELOG||spec->id==HOME_UPDATE||spec->id==HOME_GITHUB;
  if(nav || action){
   const wchar_t *symbol=spec->id==NAV_HOME?L"⌂":spec->id==NAV_PLAY||spec->id==LAUNCH?L"▶":spec->id==NAV_OPTIONS||spec->id==OPTIONS?L"⚙":spec->id==NAV_MODS?L"⊞":spec->id==HOME_CHANGELOG?L"▤":spec->id==HOME_UPDATE?L"↻":spec->id==HOME_GITHUB?L"↗":L"ⓘ";
   RECT icon=rect;
   if(nav){icon.right=icon.left+launcher_ui_px(36,ui_scale);rect.left+=launcher_ui_px(43,ui_scale);}
   else{icon.left+=launcher_ui_px(10,ui_scale);icon.right=icon.left+launcher_ui_px(42,ui_scale);rect.left+=launcher_ui_px(46,ui_scale);}
   text_rect(item->hDC,icon_font,disabled?muted:ink,icon,symbol,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
  }
  text_rect(item->hDC,spec->id==LAUNCH?play_font:button_font,disabled?muted:ink,rect,value,(nav?DT_LEFT:DT_CENTER)|DT_VCENTER|DT_SINGLELINE|DT_END_ELLIPSIS);
  if((item->itemState&ODS_FOCUS) && !disabled){RECT focus=item->rcItem;InflateRect(&focus,-4,-4);DrawFocusRect(item->hDC,&focus);}
  return TRUE;
 }
 case WM_PAINT: paint(window);return 0;
 case WM_ERASEBKGND: return 1;
 case WM_CTLCOLORSTATIC:
  if((HWND)lparam!=controls[CHANGELOG_HISTORY-LAUNCH])break;
  /* Read-only EDIT controls request static-control colours. */
  /* fall through */
 case WM_CTLCOLOREDIT: SetTextColor((HDC)wparam,ink);SetBkColor((HDC)wparam,card);return (LRESULT)edit_brush;
 case WM_MOUSEWHEEL:
  if(page==PAGE_CHANGELOG && GetFocus()!=controls[CHANGELOG_HISTORY-LAUNCH]){
   HWND history=controls[CHANGELOG_HISTORY-LAUNCH];
   RECT rect;POINT point={GET_X_LPARAM(lparam),GET_Y_LPARAM(lparam)};
   if(GetWindowRect(history,&rect) && PtInRect(&rect,point)){
    SetFocus(history);SendMessageW(history,message,wparam,lparam);return 0;
   }
  }
  break;
 case WM_COMMAND:
  if(LOWORD(wparam)==CHANGELOG_HISTORY || HIWORD(wparam)!=BN_CLICKED)return 0;
  int id=LOWORD(wparam);
  if(page==PAGE_BINDINGS && ((id>=BIND_KEY_FIRST && id<=BIND_KEY_LAST)||(id>=BIND_PAD_FIRST && id<=BIND_PAD_LAST))){
   capture_id=id;capture_neutral=0;refresh_bindings();return 0;
  }
  switch(id){
  case EDIT_BINDINGS:show_page(window,PAGE_BINDINGS);break;
  case BIND_BACK:back_page(window);break;
  case BIND_ENABLE:draft_input.controller_enabled=!draft_input.controller_enabled;capture_id=0;refresh_bindings();break;
  case BIND_RESET:draft_input=input_defaults();capture_id=0;refresh_bindings();break;
  case NAV_HOME: case NAV_ABOUT: case NAV_PLAY: case NAV_MODS:
   if(editing){
    char a[SCREEN_LAYOUT_TEXT_SIZE],b[SCREEN_LAYOUT_TEXT_SIZE];screen_layout_format(a,saved);screen_layout_format(b,draft);
    if((strcmp(a,b)||draft_single!=single_screen||draft_retail!=retail_format||draft_free_transport!=free_transport || !input_equal(&draft_input,&saved_input)) && MessageBoxW(window,L"Leave Options? Unsaved changes will be discarded.",L"AOSDS Options",MB_OKCANCEL|MB_ICONQUESTION)!=IDOK)break;
   }
   show_page(window,launcher_nav_page(LOWORD(wparam)));
   if(LOWORD(wparam)==NAV_PLAY)launch_game(window);
   break;
  case LAUNCH: launch_game(window);break;
  case HOME_CHANGELOG:show_page(window,PAGE_CHANGELOG);break;
  case ABOUT_BACK:show_page(window,PAGE_HOME);break;
  case HOME_UPDATE:check_updates(window,1);break;
  case HOME_GITHUB:{wchar_t url[300];if(AWDS_UPDATE_REPO[0]){swprintf(url,300,L"https://github.com/%ls",AWDS_UPDATE_REPO);if((INT_PTR)ShellExecuteW(window,L"open",url,NULL,NULL,SW_SHOWNORMAL)<=32)MessageBoxW(window,L"Could not open the project page.",L"AOSDS",MB_OK|MB_ICONWARNING);}break;}
  case NAV_OPTIONS:case OPTIONS:
   if(running_update)break;
   if(editing){show_page(window,PAGE_OPTIONS);break;}
   draft=saved;
   draft_single=single_screen;
   draft_retail=retail_format;
   draft_free_transport=free_transport;
   draft_input=saved_input;
   update_option_buttons();
   show_page(window,PAGE_OPTIONS);
   break;
  case DISPLAY_MODE: draft_single=!draft_single;update_option_buttons();break;
  case SAVE_MODE: draft_retail=!draft_retail;update_option_buttons();break;
  case FREE_TRANSPORT: draft_free_transport=!draft_free_transport;update_option_buttons();break;
  case IMPORT_SAVE: import_game_save(window);break;
  case PREPARE_ROM: prepare_rom(window);break;
  case CHECK_UPDATES: check_updates(window,1);break;
  case EXIT: SendMessageW(window,WM_CLOSE,0,0);break;
  case STACKED: case SIDE_BY_SIDE: case BOTTOM_FOCUS:
   draft=screen_layout_preset(LOWORD(wparam)-STACKED);
   InvalidateRect(window,NULL,FALSE);
   break;
  case SAVE: if(save_options(window))show_page(window,PAGE_HOME);break;
  case BACK: back_page(window);break;
  case EDIT_LAYOUT:show_page(window,PAGE_LAYOUT);break;
  case LAYOUT_BACK:back_page(window);break;
  }
  return 0;
 case WM_LBUTTONDOWN:
  if(page==PAGE_LAYOUT && !running_update)start_drag(window,MulDiv(GET_X_LPARAM(lparam),100,ui_scale)-PAGE_OFFSET,MulDiv(GET_Y_LPARAM(lparam),100,ui_scale));
  return 0;
 case WM_MOUSEMOVE:
  if(dragging)update_drag(window,MulDiv(GET_X_LPARAM(lparam),100,ui_scale)-PAGE_OFFSET,MulDiv(GET_Y_LPARAM(lparam),100,ui_scale));
  return 0;
 case WM_LBUTTONUP:
  if(dragging)ReleaseCapture();
  return 0;
 case WM_CAPTURECHANGED: dragging=0;return 0;
 case WM_TIMER:
  if(wparam==INPUT_TIMER && page==PAGE_BINDINGS)poll_bindings(window);
  if(wparam==SETUP_TIMER)poll_setup(window);
  if(wparam==UPDATE_TIMER)poll_update(window);
  if(wparam==CHECK_TIMER){
   KillTimer(window,CHECK_TIMER);
   SetTimer(window,CHECK_TIMER,300000,NULL); /* local scheduling only */
   check_updates(window,0);
  }
 if(wparam==GAME_TIMER && running_game && WaitForSingleObject(running_game,0)==WAIT_OBJECT_0){
  DWORD status=1;GetExitCodeProcess(running_game,&status);
  CloseHandle(running_game);running_game=NULL;KillTimer(window,GAME_TIMER);setup_controls(window);
  if(status){wchar_t message[512];swprintf(message,512,L"The game exited with code %lu (0x%08lx). See awds-launch.log and awds-debug.log beside the game for details.", (unsigned long)status,(unsigned long)status);MessageBoxW(window,message,L"Launch failed",MB_OK|MB_ICONERROR);}
 }
  return 0;
 case WM_CLOSE:
  if(running_update){
   MessageBoxW(window,L"Wait for the update check or download to finish.",L"AOSDS update",MB_OK|MB_ICONINFORMATION);
   return 0;
  }
  if(running_setup){
   MessageBoxW(window,L"Wait for ROM setup to finish before closing the launcher.",L"ROM setup",MB_OK|MB_ICONINFORMATION);
   return 0;
  }
  DestroyWindow(window);
  return 0;
 case WM_DESTROY: controller_close();PostQuitMessage(0);return 0;
 }
 return DefWindowProcW(window,message,wparam,lparam);
}

int WINAPI WinMain(HINSTANCE instance,HINSTANCE previous,LPSTR args,int show)
{
 (void)previous;
 (void)args;
 init_paths();
 if(!init_updates()){
  MessageBoxW(NULL,L"Another launcher or updater is active, or the install folder is not writable.",L"AOSDS update",MB_OK|MB_ICONINFORMATION);
  return 1;
 }
 saved=screen_layout_preset(0);
 saved_input=input_defaults();
 if(*settings){
  wchar_t stored[AWDS_INPUT_TEXT_SIZE];char encoded[AWDS_INPUT_TEXT_SIZE];
  GetPrivateProfileStringW(L"Input",L"Bindings",L"",stored,AWDS_INPUT_TEXT_SIZE,settings);
  if(WideCharToMultiByte(CP_UTF8,0,stored,-1,encoded,AWDS_INPUT_TEXT_SIZE,NULL,NULL))input_parse(encoded,&saved_input);
  single_screen=GetPrivateProfileIntW(L"Display",L"SingleScreen",0,settings)!=0;
  retail_format=GetPrivateProfileIntW(L"Save",L"RetailFormat",1,settings)!=0;
  free_transport=GetPrivateProfileIntW(L"Gameplay",L"FreeTransport",0,settings)==1;
  char value[SCREEN_LAYOUT_TEXT_SIZE];
  wchar_t wide[SCREEN_LAYOUT_TEXT_SIZE];
  GetPrivateProfileStringW(L"Display",L"Layout",L"",wide,SCREEN_LAYOUT_TEXT_SIZE,settings);
  if(WideCharToMultiByte(CP_ACP,0,wide,-1,value,SCREEN_LAYOUT_TEXT_SIZE,NULL,NULL))
   screen_layout_parse(value,&saved);
 }
 DWORD style=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX|WS_CLIPCHILDREN;
 RECT frame={0,0,0,0},work;
 if(AdjustWindowRect(&frame,style,FALSE) && SystemParametersInfoW(SPI_GETWORKAREA,0,&work,0))
  ui_scale=launcher_ui_scale(work.right-work.left-(frame.right-frame.left)-12,work.bottom-work.top-(frame.bottom-frame.top)-12);
 client_width=launcher_ui_px(CLIENT_WIDTH,ui_scale);client_height=launcher_ui_px(CLIENT_HEIGHT,ui_scale);
 regular=CreateFontW(-16,0,0,0,FW_MEDIUM,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 heading=CreateFontW(-32,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 small=CreateFontW(-14,0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 title_font=CreateFontW(-29,0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 button_font=CreateFontW(-launcher_ui_px(15,ui_scale),0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 play_font=CreateFontW(-launcher_ui_px(28,ui_scale),0,0,0,FW_SEMIBOLD,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 icon_font=CreateFontW(-launcher_ui_px(25,ui_scale),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI Symbol");
 edit_font=CreateFontW(-launcher_ui_px(14,ui_scale),0,0,0,FW_NORMAL,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI");
 edit_brush=CreateSolidBrush(card);
 WNDCLASSW cls={0};
 cls.lpfnWndProc=window_proc;
 cls.hInstance=instance;
 cls.hCursor=LoadCursor(NULL,IDC_ARROW);
 cls.lpszClassName=L"AWDSNativeLauncher";
 RECT size={0,0,client_width,client_height};
 AdjustWindowRect(&size,style,FALSE);
 HWND window=NULL;
 if(RegisterClassW(&cls))
  window=CreateWindowW(cls.lpszClassName,L"Advanced Orbital Strike DS Launcher",style,CW_USEDEFAULT,
          CW_USEDEFAULT,size.right-size.left,size.bottom-size.top,NULL,NULL,instance,NULL);
 if(!window){if(install_lock!=INVALID_HANDLE_VALUE)CloseHandle(install_lock);return 1;}
 ShowWindow(window,show);
 MSG message;
 int result;
 while((result=GetMessageW(&message,NULL,0,0))>0){
  if(page==PAGE_BINDINGS && capture_id && (message.message==WM_KEYDOWN || message.message==WM_SYSKEYDOWN)){
   if(message.wParam==VK_ESCAPE)finish_binding(window,-1);
   else if(capture_id>=BIND_KEY_FIRST && capture_id<=BIND_KEY_LAST && !(message.lParam&(1L<<30))){
    int key=key_from_message(message.lParam);
    if(input_key_valid(key))finish_binding(window,key);
    else MessageBeep(MB_ICONWARNING);
   }
   continue;
  }else if(page==PAGE_BINDINGS && message.message==WM_KEYDOWN && (message.lParam&(1L<<30)))continue;
  else if(message.message==WM_KEYDOWN && message.wParam==VK_ESCAPE){
   if(page!=PAGE_HOME)back_page(window);
   else SendMessageW(window,WM_CLOSE,0,0);
  }else if(page==PAGE_CHANGELOG && message.message==WM_KEYDOWN && GetFocus()==controls[CHANGELOG_HISTORY-LAUNCH] && message.wParam!=VK_TAB){
   if(message.wParam=='A' && GetKeyState(VK_CONTROL)<0)SendMessageW(GetFocus(),EM_SETSEL,0,-1);
   else if(message.wParam!=VK_RETURN){TranslateMessage(&message);DispatchMessageW(&message);}
  }else if(message.message==WM_KEYDOWN && message.wParam==VK_RETURN &&
           GetParent(GetFocus())==window){
   SendMessageW(GetFocus(),BM_CLICK,0,0);
  }else if(page==PAGE_LAYOUT && !running_update && message.message==WM_KEYDOWN && edit_key(window,message.wParam)){
   continue;
  }else if(!IsDialogMessageW(window,&message)){
   TranslateMessage(&message);
   DispatchMessageW(&message);
  }
 }
 if(running_game)CloseHandle(running_game);
 if(install_lock!=INVALID_HANDLE_VALUE)CloseHandle(install_lock);
 launcher_artwork_clear(&logo_artwork);
 DeleteObject(play_font);DeleteObject(icon_font);DeleteObject(edit_font);DeleteObject(edit_brush);DeleteObject(title_font);DeleteObject(button_font);
 DeleteObject(small);
 DeleteObject(heading);
 DeleteObject(regular);
 return result<0?1:0;
}

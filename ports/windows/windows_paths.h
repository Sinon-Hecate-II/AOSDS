#ifndef PORT_WINDOWS_PATHS_H
#define PORT_WINDOWS_PATHS_H

#include <windows.h>
#include <wchar.h>

static inline int port_windows_module_folder(wchar_t folder[MAX_PATH])
{
 DWORD length=GetModuleFileNameW(NULL,folder,MAX_PATH);
 if(!length || length>=MAX_PATH)return 0;
 wchar_t *slash=wcsrchr(folder,L'\\');
 if(!slash)return 0;
 if(slash==folder+2)++slash;
 *slash=L'\0';
 return 1;
}

static inline int port_windows_has_directory(const wchar_t *folder,const wchar_t *relative)
{
 wchar_t path[MAX_PATH];
 if(swprintf(path,MAX_PATH,L"%ls\\%ls",folder,relative)<0)return 0;
 DWORD attributes=GetFileAttributesW(path);
 return attributes!=INVALID_FILE_ATTRIBUTES && (attributes&FILE_ATTRIBUTE_DIRECTORY);
}

static inline int port_windows_has_file(const wchar_t *folder,const wchar_t *relative)
{
 wchar_t path[MAX_PATH];
 if(swprintf(path,MAX_PATH,L"%ls\\%ls",folder,relative)<0)return 0;
 DWORD attributes=GetFileAttributesW(path);
 return attributes!=INVALID_FILE_ATTRIBUTES && !(attributes&FILE_ATTRIBUTE_DIRECTORY);
}

static inline int port_windows_has_prepared_assets(const wchar_t *folder)
{
 return port_windows_has_file(folder,L"awds-data-v15\\ready") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native-audio-driver\\awds.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\ui_data.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\campaign_events.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\campaign_credits.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\map_catalog.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\presentation.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\commander_rules.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\startup.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\survival.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\combat_arena.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\intro_data_v2.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\land.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\cutscene.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\factory.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\corner.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\field_v3.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\cpu.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\day.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\tilefx.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\capture.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\objectfx.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\blastfx.bin") &&
  port_windows_has_file(folder,L"awds-data-v15\\build\\native\\cargo.bin") &&
  port_windows_has_directory(folder,L"awds-data-v15\\extract\\files");
}

static inline int port_windows_has_assets(const wchar_t *folder)
{
 return port_windows_has_prepared_assets(folder) ||
  port_windows_has_directory(folder,L"extract\\files") ||
  port_windows_has_directory(folder,L"test-assets\\payload\\extract\\files");
}

/* An installed copy can keep assets beside the EXEs. A checkout keeps them
 * at its root, above the MinGW or IDE output directory. */
static inline int port_windows_find_assets(wchar_t folder[MAX_PATH])
{
 while(wcslen(folder)>=3){
  if(port_windows_has_assets(folder))return 1;
  if(wcslen(folder)==3 && folder[1]==L':')break;
  wchar_t *slash=wcsrchr(folder,L'\\');
  if(!slash)break;
  if(slash==folder+2)++slash;
  *slash=L'\0';
 }
 return 0;
}
#endif

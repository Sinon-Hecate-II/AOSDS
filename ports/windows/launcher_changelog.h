#ifndef AWDS_LAUNCHER_CHANGELOG_H
#define AWDS_LAUNCHER_CHANGELOG_H
#include <stdlib.h>
#include <wchar.h>
/* Default updater release tag follows the visible checkpoint. */
#define AWDS_CHECKPOINT_VERSION L"V2.68"
#define AWDS_CHECKPOINT_TITLE L"Advanced Orbital Strike DS " AWDS_CHECKPOINT_VERSION
#include "launcher_changelog_history.h"
#define LAUNCHER_HISTORY_LINE_COUNT (sizeof(launcher_history_lines)/sizeof(launcher_history_lines[0]))
/* Assemble a Win32 multiline EDIT string. Each source line stays separate in
 * the generated header to avoid compiler limits on a single long literal.
 * The caller owns the returned buffer; length excludes its terminating NUL. */
static inline wchar_t *launcher_history_text(size_t *length)
{
 size_t total=0;
 for(size_t i=0;i<LAUNCHER_HISTORY_LINE_COUNT;i++)total+=wcslen(launcher_history_lines[i])+2;
 wchar_t *text=malloc((total+1)*sizeof(*text));
 if(!text)return NULL;
 wchar_t *at=text;
 for(size_t i=0;i<LAUNCHER_HISTORY_LINE_COUNT;i++){
  size_t n=wcslen(launcher_history_lines[i]);
  wmemcpy(at,launcher_history_lines[i],n);at+=n;
  *at++=L'\r';*at++=L'\n';
 }
 *at=0;
 if(length)*length=total;
 return text;
}
#endif

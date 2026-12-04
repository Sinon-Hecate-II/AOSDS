#ifndef AWDS_LAUNCHER_SAVE_IMPORT_H
#define AWDS_LAUNCHER_SAVE_IMPORT_H
#include <wchar.h>

/* A missing destination is a new import, not a replacement. A source that
 * is the same file as the target is only valid in retail mode. */
typedef enum ImportDestination {
 IMPORT_DEST_MISSING, IMPORT_DEST_FILE, IMPORT_DEST_UNAVAILABLE
} ImportDestination;
typedef enum ImportAction {
 IMPORT_NEW, IMPORT_REPLACE, IMPORT_VALIDATE, IMPORT_WRONG_SOURCE, IMPORT_UNAVAILABLE
} ImportAction;
static inline ImportAction import_action(ImportDestination destination,int same,int retail)
{
 if(destination==IMPORT_DEST_UNAVAILABLE)return IMPORT_UNAVAILABLE;
 if(destination==IMPORT_DEST_MISSING)return IMPORT_NEW;
 if(same)return retail?IMPORT_VALIDATE:IMPORT_WRONG_SOURCE;
 return IMPORT_REPLACE;
}
static inline const wchar_t *import_question(ImportAction action,int retail)
{
 switch(action){
 case IMPORT_NEW:return retail?L"Import this as your new retail save? No retail save exists at the destination.":
  L"Import this retail save into native format? No previous native import exists at the destination.";
 case IMPORT_REPLACE:return retail?L"A retail save exists at the destination. Replace it with the selected save?":
  L"A previous native import exists at the destination. Replace that import? Native progress and drafts are kept.";
 case IMPORT_VALIDATE:return L"Use this retail save directly? It is already at the active retail save path and will only be validated, not replaced.";
 default:return L"";
 }
}
#endif

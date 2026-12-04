#include "task_runtime.h"
#include "host_files.h"
#include "video.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Region { void *pointer; size_t size; } Region;
/* Two map contexts, CPU effects, information panels and all CO transitions
 * can coexist for the lifetime of a match. Each entry still bounds one
 * destination, and re-registering that address reuses its existing entry. */
enum { REGION_CAPACITY = 128 };
static Region regions[REGION_CAPACITY];
static unsigned region_count;
static char directory[256];
void port_file_clear_regions(void) { region_count = 0; directory[0] = 0; }
void port_file_register(void *pointer, size_t size) {
  unsigned i;
  for(i=0;i<region_count;++i)if(regions[i].pointer==pointer){regions[i].size=size;return;}
  if (region_count < REGION_CAPACITY) regions[region_count++] = (Region){pointer, size};
  else port_task_fault("native file destination registry full");
}
BOOL FS_ChangeDir(const char *path) {
  size_t length;
  if (!path || strstr(path,"..") || strchr(path,':') || strchr(path,'\\')) {
    port_task_fault("invalid asset directory"); return FALSE;
  }
  while (*path == '/') ++path;
  length = strlen(path);
  if (length >= sizeof(directory)) { port_task_fault("asset directory too long"); return FALSE; }
  memcpy(directory, path, length + 1);
  return TRUE;
}
u32 File_UnpackTo(void *destination, const char *name) {
  char path[1024];
  const char *root = getenv("AWDS_FILES");
  FILE *file;
  long length;
  unsigned i;
  size_t capacity = 0, written, consumed;
  unsigned char *packed;
  if (!root) root = "extract/files";
  if (!name || strstr(name,"..") || strchr(name,':') || strchr(name,'\\')) {
    port_task_fault("invalid asset path"); return 0;
  }
  for (i=0;i<region_count;++i) if (regions[i].pointer==destination) capacity=regions[i].size;
  if (!capacity) { port_task_fault("unregistered native file destination"); return 0; }
  if ((name[0] == '/' ? snprintf(path,sizeof(path),"%s/%s",root,name+1) : snprintf(path,sizeof(path),"%s/%s/%s",root,directory,name))>=(int)sizeof(path)) {
    port_task_fault("asset path too long"); return 0;
  }
  file=fopen(path,"rb");
  if (!file) { port_task_fault("asset file could not be opened"); return 0; }
  if (fseek(file,0,SEEK_END) || (length=ftell(file))<4 || length>33554432 || fseek(file,0,SEEK_SET)) {
    fclose(file); port_task_fault("invalid asset length"); return 0;
  }
  packed=malloc((size_t)length);
  if (!packed || fread(packed,1,(size_t)length,file)!=(size_t)length) {
    free(packed); fclose(file); port_task_fault("asset read failed"); return 0;
  }
  fclose(file);
  if (port_lz77(packed,(size_t)length,destination,capacity,&written,&consumed)) {
    free(packed); port_task_fault("unsupported or invalid compressed asset"); return 0;
  }
  free(packed);
  return (u32)((written+15)&~(size_t)15);
}
int Save_LoadRecord(int record, void *buffer) {
  (void)record; (void)buffer;
  port_task_fault("Save_LoadRecord backend not implemented");
  return 0;
}

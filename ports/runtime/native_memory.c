/* Bounded host heap and decompression bridge. No DS address dereferences. */
#include "task_runtime.h"
#include "native_memory.h"
#include "video.h"
#include <stdlib.h>
#include <stdint.h>
typedef struct Block { void *pointer; size_t size; } Block;
static Block blocks[128];
static struct { const void *pointer; size_t size; } blobs[16];
static size_t blob_count;
void port_memory_reset(void) {
  unsigned i;
  for (i=0;i<128;++i) { free(blocks[i].pointer); blocks[i]=(Block){0}; }
  blob_count=0;
}
void port_memory_blob(const void *pointer, size_t size) {
  if (!pointer || !size || blob_count==16) { port_task_fault("invalid native memory blob"); return; }
  blobs[blob_count].pointer=pointer; blobs[blob_count++].size=size;
}
void *Mem_Alloc(u32 size) {
  unsigned i;
  if (!size || size>33554432) { port_task_fault("invalid native allocation size"); return NULL; }
  for(i=0;i<128;++i) if (!blocks[i].pointer) {
    blocks[i]=(Block){malloc(size),size};
    if (!blocks[i].pointer) port_task_fault("native allocation failed");
    return blocks[i].pointer;
  }
  port_task_fault("native allocation registry exhausted"); return NULL;
}
void Mem_Free(void *pointer) {
  unsigned i;
  if (!pointer) return;
  for(i=0;i<128;++i) if(blocks[i].pointer==pointer) {
    free(pointer); blocks[i]=(Block){0}; return;
  }
  port_task_fault("free of unowned native memory");
}
void Unpack_Lz77ByHalfwords(const void *source, void *destination) {
  size_t i, available=0, capacity=0, written, consumed;
  uintptr_t address=(uintptr_t)source;
  for(i=0;i<blob_count;++i) {
    uintptr_t first=(uintptr_t)blobs[i].pointer;
    if(address>=first && address-first<blobs[i].size) available=blobs[i].size-(address-first);
  }
  for(i=0;i<128;++i) if(blocks[i].pointer==destination) capacity=blocks[i].size;
  if(!available || !capacity || port_lz77(source,available,destination,capacity,&written,&consumed))
    port_task_fault("unregistered or invalid native map decompression");
}

#include "boot_assets.h"
#include "video.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int port_boot_read_resource(const char *name, unsigned char *out, size_t capacity, int packed){
 const char *root=getenv("AWDS_FILES");char path[1024];FILE *file;long length;
 unsigned char *bytes;size_t written=0,consumed=0;int result=-1;
 if(!root)root="extract/files";
 if(snprintf(path,sizeof(path),"%s/rikiishi/%s",root,name)>=(int)sizeof(path))return -1;
 file=fopen(path,"rb");if(!file)return -1;
 if(fseek(file,0,SEEK_END) || (length=ftell(file))<=0 || length>65536 || fseek(file,0,SEEK_SET)){fclose(file);return -1;}
 bytes=malloc((size_t)length);if(!bytes){fclose(file);return -1;}
 if(fread(bytes,1,(size_t)length,file)==(size_t)length){
  if(packed){if(!port_lz77(bytes,(size_t)length,out,capacity,&written,&consumed) && written==capacity)result=0;}
  else if((size_t)length==capacity){memcpy(out,bytes,capacity);result=0;}
 }
 fclose(file);free(bytes);return result;
}

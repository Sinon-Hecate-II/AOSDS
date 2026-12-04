#ifndef AWDS_LAUNCHER_SETUP_PROGRESS_H
#define AWDS_LAUNCHER_SETUP_PROGRESS_H
#include <stddef.h>
#include <string.h>

/* Workers write UTF-8, newline-terminated progress records amid diagnostics.
 * Parse bytes, not locale-dependent wide CRT scans. Ignore partial/long lines. */
enum { SETUP_PHASE_CAPACITY=120, SETUP_LINE_CAPACITY=512 };
typedef struct SetupProgress {
 int percent;
 char phase[SETUP_PHASE_CAPACITY];
 char line[SETUP_LINE_CAPACITY];
 size_t used;
 int overflow;
} SetupProgress;
static inline void setup_progress_reset(SetupProgress *p)
{
 memset(p,0,sizeof(*p));
}
static inline int setup_progress_record(SetupProgress *p)
{
 const char prefix[]="@@AWDS_PROGRESS@@ ";
 const char *s=p->line;
 if(strncmp(s,prefix,sizeof(prefix)-1))return 0;
 s+=sizeof(prefix)-1;
 if(*s<'0'||*s>'9')return 0;
 int n=0;
 while(*s>='0'&&*s<='9'){
  n=n*10+(*s++-'0');if(n>100)return 0;
 }
 if(*s++!=' '||!*s||n<p->percent)return 0;
 size_t len=strlen(s);
 if(len>=sizeof(p->phase))return 0;
 if(n==p->percent&&!strcmp(s,p->phase))return 0;
 p->percent=n;memcpy(p->phase,s,len+1);return 1;
}
static inline int setup_progress_feed(SetupProgress *p,const char *bytes,size_t count)
{
 int changed=0;
 for(size_t i=0;i<count;++i){
  char c=bytes[i];
  if(c=='\n'){
   if(!p->overflow){
    if(p->used&&p->line[p->used-1]=='\r')--p->used;
    p->line[p->used]=0;changed|=setup_progress_record(p);
   }
   p->used=0;p->overflow=0;
  }else if(!p->overflow){
   if(c==0||p->used>=sizeof(p->line)-1)p->overflow=1;
   else p->line[p->used++]=c;
  }
 }
 return changed;
}
#endif

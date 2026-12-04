#include "../windows/launcher_setup_progress.h"
#include <stdio.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"Failed at line %d: %s\n",__LINE__,#x);return 1;}}while(0)
#define FEED(s) setup_progress_feed(&p,s,sizeof(s)-1)
int main(void)
{
 SetupProgress p;setup_progress_reset(&p);
 CHECK(p.percent==0&&!p.phase[0]);
 CHECK(!FEED("UTF-8 diagnostic \xe2\x80\x94 OK\r\n@@AWDS_PROG"));
 CHECK(!FEED("RESS@@ 5 Verifying ROM\r"));
 CHECK(FEED("\n"));CHECK(p.percent==5&&!strcmp(p.phase,"Verifying ROM"));
 CHECK(FEED("@@AWDS_PROGRESS@@ 70 Rendering audio\n@@AWDS_PROGRESS@@ 70 Rendering audio: 1/354 clips\r\n"));
 CHECK(p.percent==70&&!strcmp(p.phase,"Rendering audio: 1/354 clips"));
 CHECK(!FEED("@@AWDS_PROGRESS@@ 3 stale\n@@AWDS_PROGRESS@@ 101 invalid\n@@AWDS_PROGRESS@@ -1 invalid\n@@AWDS_PROGRESS@@ 80oops\n@@AWDS_PROGRESS@@ 80 \n"));
 CHECK(!FEED("diagnostic @@AWDS_PROGRESS@@ 99 false\n"));
 char long_line[800];memset(long_line,'x',sizeof(long_line));
 CHECK(!setup_progress_feed(&p,long_line,sizeof(long_line)));
 CHECK(!FEED("@@AWDS_PROGRESS@@ 99 false\n"));
 CHECK(FEED("@@AWDS_PROGRESS@@ 91 Rendering audio: 354/354 clips\n"));
 CHECK(p.percent==91);CHECK(!FEED("@@AWDS_PROGRESS@@ 100 Setup completed"));
 CHECK(FEED("\n"));CHECK(p.percent==100);
 setup_progress_reset(&p);CHECK(p.percent==0&&!p.phase[0]&&!p.used);
 CHECK(FEED("@@AWDS_PROGRESS@@ 5 Verifying ROM\n"));
 puts("Launcher progress: UTF-8, CRLF, chunked records, malformed/stale lines and completion passed.");return 0;
}

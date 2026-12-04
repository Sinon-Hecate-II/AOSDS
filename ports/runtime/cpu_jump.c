/* Host libc jump buffer stays separate from the ARM SDK jmp_buf. */
#include <setjmp.h>
static jmp_buf plan_return;
static int result[5],pending;
int port_cpu_run_plan(void (*plan)(void),int *out){
 pending=0;
 if(setjmp(plan_return)==0)plan();
 for(int i=0;i<5;++i)out[i]=result[i];
 return pending;
}
void port_cpu_emit_action(int x,int y,int action,int target,int arg){
 result[0]=x;result[1]=y;result[2]=action;result[3]=target;result[4]=arg;pending=1;
 longjmp(plan_return,1);
}

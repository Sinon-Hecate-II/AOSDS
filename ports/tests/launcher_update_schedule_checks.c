#include "../windows/launcher_update_schedule.h"
#include <stdio.h>
int main(void)
{
 if(!awds_update_due(100000,0,0) || awds_update_due(100000,100000,0) ||
    awds_update_due(186399,100000,0) || !awds_update_due(186400,100000,0) ||
    !awds_update_due(100001,100000,1) || !awds_update_due(99999,100000,0) ||
    awds_update_due(-1,0,1))return 1;
 puts("Daily update cooldown and manual override passed.");
 return 0;
}

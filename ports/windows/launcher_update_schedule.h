#ifndef AWDS_LAUNCHER_UPDATE_SCHEDULE_H
#define AWDS_LAUNCHER_UPDATE_SCHEDULE_H
/* CC0. UTC seconds; manual checks bypass the persisted automatic cooldown. */
static inline int awds_update_due(long long now,long long last,int manual)
{
 return now>0 && (manual || last<=0 || now<last || now-last>=86400);
}
#endif

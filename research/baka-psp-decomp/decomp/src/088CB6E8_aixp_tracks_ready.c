typedef struct {u8 pad;u8 state;char gap[6];s32 count; s32 unused; s32 handles[1];} Obj;
extern s32 aix_demux_get_track_count(s32); extern s32 adxt_GetStat(s32);
s32 aixp_tracks_ready(Obj*p){s32 i=0,n=aix_demux_get_track_count(p->count);for(;i<n;i++){s32 state=adxt_GetStat(p->handles[i]);if(state==6)p->state=4;if(state!=3)break;}return i==n;}
typedef struct {u8 pad[3];s8 count;u32 p4;void*a;void*b;void*items[33];} Obj;
extern s32 aix_demux_get_state(void*),adxt_GetStat(void*);
s32 aixp_playback_finished(Obj*p){s32 i,n;n=aix_demux_get_state(p->a);if(n==3){for(i=0;i<p->count;i++){n=adxt_GetStat(p->items[i]);if((n!=5)&(n!=0))break;}if(i==p->count)return 1;}return 0;}
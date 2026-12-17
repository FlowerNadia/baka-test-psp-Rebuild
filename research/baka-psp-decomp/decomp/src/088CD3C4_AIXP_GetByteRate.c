typedef struct {u8 pad,state;u8 pad2[6];void*data;} Aix;
extern char D_0894EFA4[];
extern void aixp_report_error(void*);
extern s32 aix_demux_get_track_count(void*),aix_demux_get_track_sample_rate(void*,s32),aix_demux_get_track_channels(void*,s32);
static inline s32 rate(void*d,s32 i){s32 a=aix_demux_get_track_sample_rate(d,i);s32 b=aix_demux_get_track_channels(d,i);return a*b*18/32;}
s32 AIXP_GetByteRate(Aix*p){s32 total,i,count;void*data;if(!p){aixp_report_error(D_0894EFA4);return -1;}if((u8)(p->state-2)>=2)return 0;data=p->data;total=0;count=aix_demux_get_track_count(data);for(i=0;i<count;i++)total+=rate(data,i);return total;}
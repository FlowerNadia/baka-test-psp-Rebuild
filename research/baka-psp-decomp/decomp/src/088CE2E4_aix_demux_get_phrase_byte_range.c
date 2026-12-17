typedef struct {s8 v; char pad[3];s32 value; s32 x,y;} RecE;
typedef struct {char pad[0x218];RecE *rec;} SubE;
s32 aix_demux_get_track_channels(void*a,s32 i){return ((RecE*)a)[i+11].v;}
s32 aix_demux_get_track_sample_rate(void*a,s32 i){s32 r=0;if(*(s8*)((char*)a+1)>=2)r=((RecE*)a)[i+11].value;return r;}
void aix_demux_get_phrase_samples_and_rate(void*a,s32 i,s32*x,s32*y){SubE *p=(SubE*)((char*)a+0xA0);if(x)*x=p->rec[i].x;if(y)*y=p->rec[i].y;}
void aix_demux_get_phrase_byte_range(void*a,s32 i,s32*x,s32*y){SubE *p=(SubE*)((char*)a+0xA0);if(x)*x=*(s32*)&p->rec[i].v;if(y)*y=p->rec[i].value;}
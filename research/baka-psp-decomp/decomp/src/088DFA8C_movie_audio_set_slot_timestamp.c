extern s32 adxstmf_close_async(s32);
extern s32 adxstmf_open_range_async(s32,s32,s32,s32,s64);
extern s32 adxstmf_set_boundary_sector(s32,s32);
static __inline s64 widen_mul(s32 a,s32 b){return (s64)a*b;}
void movie_reader_open_range(s32 a,s32 b,s32 c,s32 d,s32 e){adxstmf_close_async(a);adxstmf_open_range_async(a,b,c,d,widen_mul(e,0x800));adxstmf_set_boundary_sector(a,e);}
typedef struct {s32 v0,sema,event,vC,v10; s32 *data; s32 v18; s32 *stamps; s32 idx,v24,consumed,v2c,produced,v34,stamp;} Obj5;
extern s32 movie_audio_timestamp_step;
extern s32 sceKernelDeleteSema(s32);
extern s32 sceKernelDeleteEventFlag(s32);
s32 movie_audio_set_slot_timestamp(Obj5 *p,s32 v){if(v==-1)v=p->stamp+movie_audio_timestamp_step;p->stamp=v;p->stamps[p->idx]=v;return 0;}
s32 movie_audio_get_write_buffer(Obj5 *p,s32 *out){s32 n=p->produced-p->consumed;if(n<=0)*out=0;else *out=p->data[p->idx];return n;}
s32 movie_audio_destroy_sync(Obj5 *p){sceKernelDeleteSema(p->sema);sceKernelDeleteEventFlag(p->event);return 0;}

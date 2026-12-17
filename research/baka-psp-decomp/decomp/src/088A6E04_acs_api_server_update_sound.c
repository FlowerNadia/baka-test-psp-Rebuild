/* identical to acs_destroy_sound (matched), with its names changed by decompdecomp */
extern void acssnd_set_fade_curve(s32,s32);
void acs_api_sound_set_fade_curve(s32 a,s32 b){acssnd_set_fade_curve(a,(s8)b);}
extern void acs_api_enter_stub(void),acs_api_leave_stub(void),acssvr_update_sound(s32,s32);
extern s32 acssvr_calc_sound_work_size(s32,s32),acs_default_server;
s32 acs_calc_sound_work_size(s32 a){s32 r;acs_api_enter_stub();r=acssvr_calc_sound_work_size(acs_default_server,a);acs_api_leave_stub();return r;}
void acs_api_server_update_sound(s32 a){acs_api_enter_stub();acssvr_update_sound(acs_default_server,a);acs_api_leave_stub();}
#define F(p,o) (*(s32*)((char*)(p)+(o)))
void ahx_stream_split_pcm_chunk(void*a,s32 b,void*c,void*d){s32 x,y;F(c,0)=F(a,0);x=F(a,4);F(c,4)=x;F(d,4)=x;x=F(c,4);if(b<x){F(c,4)=b;x=b;}y=F(d,4)-x;F(d,4)=y;if(!y){F(d,0)=0;return;}F(d,0)=F(c,0)+F(c,4);}
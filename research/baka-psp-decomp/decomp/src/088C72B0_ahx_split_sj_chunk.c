/* identical to ahx_stream_split_pcm_chunk (matched), with its names changed by decompdecomp */
extern void acssnd_set_fade_curve(s32,s32);
void acs_api_sound_set_fade_curve(s32 a,s32 b){acssnd_set_fade_curve(a,(s8)b);}
extern void acs_api_enter_stub(void),acs_api_leave_stub(void),acssvr_destroy_sound(s32,s32);
extern s32 acssvr_calc_sound_work_size(s32,s32),acs_default_server;
s32 acs_calc_sound_work_size(s32 a){s32 r;acs_api_enter_stub();r=acssvr_calc_sound_work_size(acs_default_server,a);acs_api_leave_stub();return r;}
void acs_destroy_sound(s32 a){acs_api_enter_stub();acssvr_destroy_sound(acs_default_server,a);acs_api_leave_stub();}
#define F(p,o) (*(s32*)((char*)(p)+(o)))
void ahx_split_sj_chunk(void*a,s32 b,void*c,void*d){s32 temp_3,temp_4,var_3;F(c,0)=(s32)F(a,0);temp_3=F(a,4);F(c,4)=temp_3;F(d,4)=temp_3;var_3=F(c,4);if(b<var_3){F(c,4)=b;var_3=b;}temp_4=F(d,4)-var_3;F(d,4)=temp_4;if(temp_4==0){F(d,0)=0;return;}*(char**)d=*(char**)c+F(c,4);}
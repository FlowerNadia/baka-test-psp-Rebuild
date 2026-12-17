/* identical to adx_decode_job_prepare_mono (matched), with its names changed by decompdecomp */
s32 adx_decode_job_prepare_mono_alt(s32*p,s32 a,s32 b,s32 c,s32 d){s32 r=0;if(!p[3]){p[5]=1;p[6]=a;p[7]=b;p[8]=c;p[9]=d;r=1;}return r;}
s32 adx_decode_job_prepare_stereo(s32*p,s32 a,s32 b,s32 c,s32 d){s32 r=0;if(!p[3]){p[5]=2;p[6]=a;p[7]=b;p[8]=c;p[9]=d;r=1;}return r;}
void *memset(void*,s32,u32);
void adx_decode_job_free(s32*p){if(p){*p=0;memset(p,0,0x3c);}}
void adx_decode_job_set_key(s16*p,s32 a,s32 b,s32 c){p[26]=a;p[27]=b;p[28]=c;}
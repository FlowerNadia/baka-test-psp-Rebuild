#define I(p,o) (*(s32*)((u8*)(p)+(o)))
#define B(p,o) (*(s8*)((u8*)(p)+(o)))
#define H(p,o) (*(s16*)((u8*)(p)+(o)))
void adxb_set_input_chunk(void *p,s32 a,s32 b){if(!H(p,0x98)){I(p,0x48)=a;I(p,0x4c)=b/B(p,0xf);I(p,0x74)=0;}else{I(p,0x48)=a;I(p,0x4c)=b/((B(p,0xd)/8)*B(p,0xe));I(p,0x74)=0;}I(p,0x90)=0;I(p,0x94)=0;I(p,0xe8)=0;I(p,0xe4)=0;}
extern void adx_decode_job_prepare_mono(s32,s32,s32,s32,s32),adx_decode_job_prepare_stereo(s32,s32,s32,s32,s32),adx_decode_job_submit(s32);
void adxb_submit_mono_blocks(void*p,s32 a){s32 n=I(p,0x68),b=I(p,0x5c),h=I(p,8),v=I(p,0x48),q=b+n*2;adx_decode_job_prepare_mono(h,v,a,q,0);adx_decode_job_submit(h);}
void adxb_submit_stereo_blocks(void*p,s32 a){s32 n=I(p,0x68),m=I(p,0x64),b=I(p,0x5c),v=I(p,0x48),h=I(p,8),q=b+(n<<1);adx_decode_job_prepare_stereo(h,v,a<<1,q,q+(m<<1));adx_decode_job_submit(h);}
extern s32 adx_decode_job_set_history(s32,void*,void*),adx_decode_job_set_key(s32,s32,s32,s32);
void adxb_restore_history_and_key(void*p){adx_decode_job_set_history(I(p,8),(u8*)p+0xb0,(u8*)p+0xb4);adx_decode_job_set_key(I(p,8),H(p,0xa6),H(p,0xa8),H(p,0xaa));}
extern void adx_decode_job_prepare_mono_alt(s32,s32,s32,s32,s32);
void adxb_submit_kind_one_dual_output(void*p,s32 a){s32 n=I(p,0x68),m=I(p,0x64),b=I(p,0x5c),v=I(p,0x48),h=I(p,8),q=b+(n<<1);adx_decode_job_prepare_mono_alt(h,v,a,q,q+(m<<1));adx_decode_job_submit(h);}
void copy_u16_forward(u16*d,u16*s,s32 n){while(n>0){*d++=*s++;n--;}}
void pcm_copy_offset_to_plane_start(u16*d,s32 offset,s32 unused,s32 n){u16*s=d+offset;while(n>0){*d++=*s++;n--;}}
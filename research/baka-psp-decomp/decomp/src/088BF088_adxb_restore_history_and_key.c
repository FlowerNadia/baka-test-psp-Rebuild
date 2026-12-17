#define I(p,o) (*(s32*)((u8*)(p)+(o)))
#define B(p,o) (*(s8*)((u8*)(p)+(o)))
#define H(p,o) (*(s16*)((u8*)(p)+(o)))
void adxb_set_input_chunk(void *p,s32 a,s32 b){if(!H(p,0x98)){I(p,0x48)=a;I(p,0x4c)=b/B(p,0xf);I(p,0x74)=0;}else{I(p,0x48)=a;I(p,0x4c)=b/((B(p,0xd)/8)*B(p,0xe));I(p,0x74)=0;}I(p,0x90)=0;I(p,0x94)=0;I(p,0xe8)=0;I(p,0xe4)=0;}
extern s32 adx_decode_job_prepare_mono(s32,s32,s32,s32,s32),adx_decode_job_prepare_stereo(s32,s32,s32,s32,s32),adx_decode_job_submit(s32);
void adxb_submit_mono_blocks(void*p,s32 a){s32 h=I(p,8);adx_decode_job_prepare_mono(h,I(p,0x48),a,I(p,0x5c)+I(p,0x68)*2,0);adx_decode_job_submit(h);}
void adxb_submit_stereo_blocks(void*p,s32 a){s32 h=I(p,8),q=I(p,0x5c)+I(p,0x68)*2;adx_decode_job_prepare_stereo(h,I(p,0x48),a*2,q,q+I(p,0x64)*2);adx_decode_job_submit(h);}
extern s32 adx_decode_job_set_history(s32,void*,void*),adx_decode_job_set_key(s32,s32,s32,s32);
void adxb_restore_history_and_key(void*p){adx_decode_job_set_history(I(p,8),(u8*)p+0xb0,(u8*)p+0xb4);adx_decode_job_set_key(I(p,8),H(p,0xa6),H(p,0xa8),H(p,0xaa));}
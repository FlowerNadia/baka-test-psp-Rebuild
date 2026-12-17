#define I(p,o) (*(s32*)((u8*)(p)+(o)))
extern void adx_decode_job_prepare_mono(s32,s32,s32,s32,s32),adx_decode_job_submit(s32);
void adxb_submit_mono_blocks(void*p,s32 a){s32 n=I(p,0x68),b=I(p,0x5c),h=I(p,8),v=I(p,0x48),q=b+n*2;adx_decode_job_prepare_mono(h,v,a,q,0);adx_decode_job_submit(h);}
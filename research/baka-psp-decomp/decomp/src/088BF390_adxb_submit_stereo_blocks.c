#define I(p,o) (*(s32*)((u8*)(p)+(o)))
extern void adx_decode_job_prepare_stereo(s32,s32,s32,s32,s32),adx_decode_job_submit(s32);
static inline s32 offset(s32 base,s32 index){return base+(index<<1);}
void adxb_submit_stereo_blocks(void*p,s32 a){s32 n=I(p,0x68),m=I(p,0x64),b=I(p,0x5c),v=I(p,0x48),h=I(p,8),q=b+(n<<1);adx_decode_job_prepare_stereo(h,v,a<<1,q,offset(q,m));adx_decode_job_submit(h);}
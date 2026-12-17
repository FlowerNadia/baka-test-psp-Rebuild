s32 adxb_get_loop_start_byte(s32 *a){s32 r=0;if(a)r=a[11];return r;}
s16 adxb_get_ainf_pan(s16 *a,s32 b){return a[b+0x6D];}
extern void adx_decode_job_get_history(s32,void*,void*);extern void adx_decode_job_get_key(s32,void*,void*,void*);
void adxb_save_history_and_key(u8 *a){adx_decode_job_get_history(*(s32*)(a+8),a+0xB0,a+0xB4);adx_decode_job_get_key(*(s32*)(a+8),a+0xA6,a+0xA8,a+0xAA);}
s32 adxb_get_output_bits_per_sample(s16 *a){s32 r=16;if(a[0x4C]==0){}else if(a[0x4C]==2){if(a[0x4E]==2)r=4;else if(a[0x4E]==1)r=8;}else if(a[0x4C]==1){if(a[0x4E]==2)r=4;}return r;}
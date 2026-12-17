void adxt_peak_set_window_seconds(void*p,f32 a){volatile f32 v=a;*(f32*)((u8*)p+0x24)=v;}
void adxt_peak_set_float_28(void*p,f32 a){volatile f32 v=a;*(f32*)((u8*)p+0x28)=v;}
extern void (*adxt_ahx_input_callback)(void*,s32,s32);extern void (*adxb_ahx_sample_limit_callback)(void*,s32);
void adxb_set_ahx_input_stream(char*p,s32 b,s32 c){void*q=*(void**)(p+0xb8);if(__builtin_expect(!q,1))return;adxt_ahx_input_callback(q,b,c);}
void adxb_set_decode_sample_limit(char*p,s32 b){void*q=*(void**)(p+0xb8);if(__builtin_expect(q!=0,0))adxb_ahx_sample_limit_callback(q,b);*(s32*)(p+0xbc)=b;*(s32*)(p+0xc0)=b/96;if(*(s32*)(p+0xc0)<=0)*(s32*)(p+0xc0)=1;}
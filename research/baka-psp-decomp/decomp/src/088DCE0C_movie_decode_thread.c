extern s32 adx_stereo_decoder_selector;
extern s32 adx_decode_stereo_blocks_float(s32,s32,void*,void*,s32,s32,s16,s16);
extern s32 adx_decode_stereo_to_dual_mono(s32,s32,void*,void*,s32,s32,s16,s16);
s32 adx_decode_stereo_blocks(s32 a,s32 b,void*c,void*d,s32 e,s32 f,s16 g,s16 h){if(!adx_stereo_decoder_selector)return adx_decode_stereo_blocks_float(a,b,c,d,e,f,g,h);else return adx_decode_stereo_to_dual_mono(a,b,c,d,e,f,g,h);}
s32 movie_allocation_span(s32 a,s32 b,s32 c){return b+(c>1?c:1)-1;}
extern s32 sceKernelReferEventFlagStatus(s32,void*);
extern s32 sceKernelDelayThread(s32);
extern s32 sceKernelExitThread(s32);
extern void movie_update(void*);
extern s32 movie_get_status(void*);
s32 movie_decode_thread(s32 a,void**b){void*p=*b;struct{u32 size;u8 pad[40];u32 bits;u8 tail[4];} info;s32 x;for(;;){info.size=52;sceKernelReferEventFlagStatus(*(s32*)((u8*)p+0x1a8),&info);if(info.bits==3){x=movie_get_status(p);if(x==0||x==3)break;}sceKernelDelayThread(10);movie_update(p);}sceKernelExitThread(0);return 0;}
extern f32 D_08957050[],D_08957058;
s32 movie_classify_sync_delta(void*p,f32 a,f32 b){volatile f32 x=a,y=b,z=x-y;s32 r=1;if(z>=D_08957050[1]&&z<=D_08957058){s32 t=*(s32*)((u8*)p+0x314);if(t==2||t==4)r=t;else if(z<0.0f)r=2;else r=4;}else if(!(z<D_08957050[1]))r=5;return r;}
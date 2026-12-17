s32 pspm_get_channel_pan(void*a,u32 b){s32 r=-1;char*p;if(a){if(b<2){p=(char*)a+b*4;r=*(s32*)(p+0x40);}}return r;}
s32 pspm_get_queued_samples(void*p){void**o=*(void***)((u8*)p+0x14);void*v=*o;return (0x400-(*(s32(**)(void**,s32,void*))((u8*)v+0x24))(o,0,v))>>1;}
extern void pspmout_reserve_output2(void),pspmout_release_output2(void);
void pspm_set_output2_enabled(s32 a){if(a==0)pspmout_release_output2();else pspmout_reserve_output2();}
extern s32 D_08AE45C0;
extern u8 pspmmix_instance[];
extern void *memset(void*,s32,u32);
void pspmmix_shutdown(void){if(--D_08AE45C0==0)memset(pspmmix_instance,0,0x198);}
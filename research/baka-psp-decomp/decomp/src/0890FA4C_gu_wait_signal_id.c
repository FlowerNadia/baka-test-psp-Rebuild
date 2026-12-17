typedef struct {s32 pad[2];u16 ids[16];s32 count,event;} Events;
extern Events D_08AE9C10;
extern s32 sceKernelWaitEventFlag(s32,s32,s32,void*,void*),sceKernelClearEventFlag(s32,s32);
s32 gu_wait_signal_id(s32 a){u32 key=(u16)a;s32 r,cond,n;u16 *p;for(;;){n=D_08AE9C10.count;a=0;p=(u16*)((char*)&D_08AE9C10+8);loop:cond=a<n;a++;if(cond){if(__builtin_expect(*p++==key,0))return 0;if(a<16)goto loop;}r=sceKernelWaitEventFlag(D_08AE9C10.event,1,0,0,0);if(r<0)return r;r=sceKernelClearEventFlag(D_08AE9C10.event,-2);if(r<0)return r;}}

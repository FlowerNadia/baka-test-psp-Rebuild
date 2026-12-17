typedef struct {void(*cb)(u16,void*);void(*cb2)(u16,void*);u16 ids[16];s32 count,event;} Event8;
s32 sceKernelSetEventFlag(s32,u32);
void gu_ge_signal_callback(u16 a,Event8*p,void*x){s32 n=p->count;s32 base=n+(s32)((u32)(n>>31)>>28);base=__builtin_allegrex_ins(base,0,0,4);p->ids[n-base]=a;p->count=n+1;if(p->cb)p->cb(a,x);sceKernelSetEventFlag(p->event,1);}

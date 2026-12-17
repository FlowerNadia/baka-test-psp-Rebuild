typedef void (*Callback8)(void);
extern void libc_malloc(void),libc_free(void);
extern Callback8 D_08963038[2],D_08963044[2];
extern void gmo_begin_pool(s32,s32,s32);
extern s32 sceKernelSetEventFlag(s32,u32);
typedef struct {void(*cb)(u16,void*);void(*cb2)(u16,void*);u16 ids[16];s32 count; s32 event;} Event8;
void gmo_set_heap_callbacks(Callback8 a,Callback8 b){if(!a)a=libc_malloc;if(!b)b=libc_free;D_08963038[0]=a;D_08963044[0]=b;D_08963038[1]=a;D_08963044[1]=b;}
void gmo_begin_pool1(s32 a,s32 b){gmo_begin_pool(1,a,b);}
void gu_ge_finish_callback(u16 a,Event8*p,void*x){if(p->cb2)p->cb2(a,x);}
void gu_ge_signal_callback(u16 a,Event8*p,void*x){s32 n=p->count; s32 bias=(u32)(n>>31)>>28;s32 base=(n+bias)&~15;p->ids[n-base]=a;p->count=n+1;if(p->cb)p->cb(a,x);sceKernelSetEventFlag(p->event,1);}
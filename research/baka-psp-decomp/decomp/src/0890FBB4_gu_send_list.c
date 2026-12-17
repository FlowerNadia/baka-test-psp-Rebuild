typedef struct{u32 a,b;volatile u32 *commands;} Gu;
typedef struct{s32 pad[4];s32 mode;s32 pad2[2];s32 id,callback;s32 pad3[9];Gu *ctx;} GS;
extern GS D_08AE9C40;extern s32 D_08AE9C38;
typedef struct{s32 size,a,b,c;} ListArgs;
extern s32 sceGeListEnQueue(s32,s32,s32,ListArgs*),sceGeListEnQueueHead(s32,s32,s32,ListArgs*);
s32 gu_send_list(s32 kind,s32 list,s32 a,s32 b,s32 c){ListArgs opt;s32 r;D_08AE9C38=0;opt.size=16;opt.a=a;opt.b=b;opt.c=c;if(kind==1)r=sceGeListEnQueueHead(list,0,D_08AE9C40.callback,&opt);else r=sceGeListEnQueue(list,0,D_08AE9C40.callback,&opt);if(r>=0){D_08AE9C40.id=r;return 0;}return r;}
extern s32 gu_update_list_stall(void);
static inline void put(u32 cmd,u32 val){u32 *p=D_08AE9C40.ctx->commands;*p++=(cmd<<24)|val;D_08AE9C40.ctx->commands=p;}
s32 gu_call_list(u32 a){u32 hi=__builtin_allegrex_ext(a,24,4)<<16;u32 x=__builtin_allegrex_ext(a,16,12)|0x110000;u32 lo=a&65535;s32 r;Gu *ctx;volatile u32 *p,*q;if(D_08AE9C40.mode!=1){ctx=D_08AE9C40.ctx;p=ctx->commands;q=p+1;a=__builtin_allegrex_ins(a,0,24,8);*p=hi|0x10000000;ctx->commands=q+1;*q=a|0xA000000;}else{ctx=D_08AE9C40.ctx;p=ctx->commands;q=p+1;*p=x|0xE000000;ctx->commands=q+1;*q=lo|0xC000000;}r=gu_update_list_stall();return r<0?r:0;}
typedef struct {s32 pad[2];u16 ids[16];s32 count,event;} Events;
extern Events D_08AE9C10;
extern s32 sceKernelWaitEventFlag(s32,s32,s32,void*,void*),sceKernelClearEventFlag(s32,s32);
s32 gu_wait_signal_id(u32 a){s32 r,i,cond,n;u16 *p;for(;;){n=D_08AE9C10.count;i=0;p=(u16*)((char*)&D_08AE9C10+8);loop:cond=i<n;i++;if(cond){if(*p++==(a&65535))return 0;if(i<16)goto loop;}r=sceKernelWaitEventFlag(D_08AE9C10.event,1,0,0,0);if(r<0)return r;r=sceKernelClearEventFlag(D_08AE9C10.event,-2);if(r<0)return r;}}

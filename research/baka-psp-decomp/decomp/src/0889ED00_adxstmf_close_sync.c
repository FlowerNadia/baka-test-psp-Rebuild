typedef struct ShutdownState {union {u32 flags;struct {s8 type,state,b2,b3;}b;}h;u32 reserved;void *handle;u8 padC[0x1c];s32 busy;u8 pad2C[0x1e];s8 flag4A,flag4B,flag4C,flag4D;}ShutdownState;
extern void adxstmf_enter_noop(void),adxstmf_lock(void),adxstmf_unlock(void),adxstmf_leave_noop(void),adx_service_streams(void);extern void adxstmf_close_async(void*),cvfs_file_command_501(void*);extern s32 sceKernelDelayThreadCB(u32);extern s32 D_08AE5B40;
void adxstmf_close_sync(ShutdownState *p){adxstmf_enter_noop();adxstmf_enter_noop();adxstmf_enter_noop();adxstmf_lock();
if(p->h.b.state==2)cvfs_file_command_501(p->handle);
if((p->h.flags&0xffff00)==0x10200){p->flag4C=1;if(p->flag4B==1)p->flag4B=0;}else p->h.b.state=1;
adxstmf_unlock();adxstmf_leave_noop();
for(;;){if(p->h.b.state==1&&p->busy==0)break;adx_service_streams();sceKernelDelayThreadCB(D_08AE5B40?100:1);}
adxstmf_leave_noop();adxstmf_close_async(p);
for(;;){if(p->flag4D==0&&p->flag4A==0)break;adx_service_streams();sceKernelDelayThreadCB(D_08AE5B40?100:1);}
adxstmf_leave_noop();}
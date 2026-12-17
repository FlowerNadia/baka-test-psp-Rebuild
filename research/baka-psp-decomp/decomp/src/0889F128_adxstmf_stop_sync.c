typedef struct {u8 pad0;s8 state;u8 pad2[0x26];s32 pending;} Reader;
extern s32 adxstmf_enter_noop(void),adxstmf_leave_noop(void);
extern void adxstmf_stop_async(Reader*),adx_service_streams(void);
extern s32 sceKernelDelayThreadCB(u32); extern s32 D_08AE5B40[];
void adxstmf_stop_sync(Reader*p){adxstmf_enter_noop();adxstmf_stop_async(p);for(;;){switch(p->state){case 1:if(!p->pending)goto done;default:adx_service_streams();sceKernelDelayThreadCB(D_08AE5B40[0]?100:1);}}done:adxstmf_leave_noop();}
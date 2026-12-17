typedef struct {s8 active,state; s16 flags;void *ptr;s32 handle;char pad[28];s32 busy;char pad2[29];s8 a49,a4a,a4b,a4c,a4d;char tail[26];} Obj;
extern s32 D_08AE5B40;
extern void adxstmf_enter_noop(void),adxstmf_leave_noop(void),adxstmf_lock(void),adxstmf_unlock(void),adx_service_streams(void);
extern void adxstmf_request_stop(Obj*);
extern void cvfs_file_command_501(s32);
extern s32 sceKernelDelayThreadCB(u32);
extern void *memset(void*,s32,u32);
void adxstmf_destroy(Obj *p){
 adxstmf_enter_noop();
 if(p){
 adxstmf_enter_noop();adxstmf_enter_noop();adxstmf_lock();
 if(p->state==2)cvfs_file_command_501(p->handle);
 if(__builtin_expect((*(u32*)p&0xffff00)==0x10200,0)){s32 flag=p->a4b;p->a4c=1;if(flag==1)p->a4b=0;}
 else p->state=1;adxstmf_unlock();adxstmf_leave_noop();
 for(;;){if(p->state==1 && p->busy==0)break;adx_service_streams();sceKernelDelayThreadCB(D_08AE5B40?100:1);}
 adxstmf_leave_noop();
 adxstmf_enter_noop();adxstmf_enter_noop();adxstmf_enter_noop();adxstmf_lock();
 if(p->state==2)cvfs_file_command_501(p->handle);
 if(__builtin_expect((*(u32*)p&0xffff00)==0x10200,0)){s32 flag=p->a4b;p->a4c=1;if(flag==1)p->a4b=0;}
 else p->state=1;adxstmf_unlock();adxstmf_leave_noop();
 for(;;){if(p->state==1 && p->busy==0)break;adx_service_streams();sceKernelDelayThreadCB(D_08AE5B40?100:1);}
 adxstmf_leave_noop();adxstmf_enter_noop();adxstmf_enter_noop();
 adxstmf_request_stop(p);adxstmf_leave_noop();adxstmf_lock();
 {s32 flag=p->a4d;if(flag==1)p->a4a=flag;}
 p->a49=0;adxstmf_unlock();adxstmf_leave_noop();
 for(;;){if(!p->a4d&&!p->a4a)break;adx_service_streams();sceKernelDelayThreadCB(D_08AE5B40?100:1);}
 adxstmf_leave_noop();p->active=0;memset(p,0,104);
 }
 adxstmf_leave_noop();
}
s32 asset_poll_bind(s32);void asset_release_binding(s32);void adx_exec_server_group_5(void);void adx_wait_vblank(void);void cri_fs_service(void);void cri_binder_create(void*);void cri_binder_bind_cpk_with_aux_path(s32,s32,s32,s32,s32,s32,s32,void*);void sceKernelDelayThreadCB(s32);
extern volatile s32 asset_bind_work_sizes[],asset_io_error_latch;extern s32 asset_io_manager[];
typedef struct {s32 handle;u8 pad[36];s32 size;} IoCol;
u8 asset_bind_path_pair(s32 arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4){
s32 a=arg2; s32 b=arg1; s32 idx=arg0; s32 wait=arg4&255; s32 zero1=0,zero2=0; s32 off; s32 *base; IoCol *p; s32 size;
off=idx*4;base=asset_io_manager;p=(IoCol*)(off+(u32)base);cri_binder_create(p);
size=*(volatile s32*)(off+(u32)asset_bind_work_sizes); asset_io_error_latch=0;
cri_binder_bind_cpk_with_aux_path(p->handle,zero1,b,zero2,a,p->size,size,(void*)(off+(u32)((u8*)base+0x14)));
if(wait){while(1){s32 result=asset_poll_bind(idx);if(result>0)goto done;if(result<0){asset_release_binding(idx);return 0;}sceKernelDelayThreadCB(1000);cri_fs_service();adx_exec_server_group_5();adx_wait_vblank();}}
done:;return 1;}
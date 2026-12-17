extern volatile s32 asset_bind_work_sizes[],asset_io_error_latch;
extern s32 asset_io_manager[];
extern s32 cri_binder_create(void*),cri_binder_bind_single_file(s32,s32,s32,s32,s32,void*);
extern s32 asset_poll_bind(s32);
extern s32 asset_release_binding(s32),adx_exec_server_group_5(void),adx_wait_vblank(void),cri_fs_service(void),sceKernelDelayThreadCB(s32);
typedef struct {s32 handle;u8 pad[36];s32 size;} IoCol;
s32 asset_bind_file(s32 id,s32 value,s32 mode){
s32 v=value; s32 i=id;u8 wait=mode;s32 offset=i*4;s32*base=asset_io_manager;IoCol*p=(IoCol*)((u8*)(offset+(s32)base));
cri_binder_create(p);
s32 limit=*(volatile s32*)(offset+(s32)asset_bind_work_sizes);
asset_io_error_latch=0;
cri_binder_bind_single_file(p->handle,0,v,p->size,limit,(void*)(offset+(s32)(base+5)));
if(wait){loop:;s32 r=asset_poll_bind(i);if(r>0)goto success;if(r<0){asset_release_binding(i);return -1;}sceKernelDelayThreadCB(1000);cri_fs_service();adx_exec_server_group_5();adx_wait_vblank();goto loop;}success:return 1;}
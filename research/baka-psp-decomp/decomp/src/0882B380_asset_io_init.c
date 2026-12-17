extern void memset(void*,s32,s32);
extern void cri_fs_initialize(char**);
extern void cri_fs_calculate_work_size(void*,s32*);
extern void cri_fs_init_with_work(void*,s32,s32);
extern s32 cri_get_power_callback_id(void);
extern void cri_set_extension_open_hook(void*,char*);
extern void cri_error_set_callback(void*);
extern s32 scePowerRegisterCallback(s32,s32);
extern void asset_signal_io_error(void),asset_apply_file_ioctl(void);
extern s32 asset_bind_work_sizes[5]; extern char D_0893B72C[],D_0893B734[];
extern struct {s32 x; s32 (*alloc)(s32,s32); } game_heap_api;
extern struct {s32 a[10];s32 buffers[5];s32 b[9];s32 work; s32 cb;s32 z;} asset_io_manager;
extern volatile s32 asset_power_callback_id; extern s32 asset_io_error_latch;
void asset_io_init(s32 arg){
s32 opts[9];s32 size;char *path;s32 i; s32 *p; s32 flag=arg&255;
memset(&asset_io_manager,0,108);
asset_io_manager.cb=-1;asset_power_callback_id=-1;asset_io_error_latch=0;
cri_error_set_callback(asset_signal_io_error);
opts[0]=0;opts[3]=2;opts[5]=0;opts[8]=256;opts[1]=5;opts[2]=4;opts[4]=3;opts[6]=5;opts[7]=5;

if(flag){opts[2]+=12;opts[4]+=12;opts[7]+=12;}
cri_fs_calculate_work_size(opts,&size);
asset_io_manager.work=game_heap_api.alloc(size,0);
cri_fs_init_with_work(opts,asset_io_manager.work,size);
for(i=0;i<5;i++){asset_io_manager.buffers[i]=game_heap_api.alloc(asset_bind_work_sizes[i],0);}
asset_power_callback_id=cri_get_power_callback_id();
if(asset_power_callback_id>0)asset_io_manager.cb=scePowerRegisterCallback(-1,asset_power_callback_id);
cri_set_extension_open_hook(asset_apply_file_ioctl,D_0893B72C);
if(flag){path=D_0893B734;cri_fs_initialize(&path);}
}
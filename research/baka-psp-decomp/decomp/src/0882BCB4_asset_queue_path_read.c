typedef struct {s32 files[15]; s32 handles[4]; struct {s16 index,zero;} slots[4]; s32 count;} Queue;
extern Queue asset_io_manager; extern s64 D_0893B738;
s32 cri_binder_get_size_by_path(s32,s32,s64*);
s32 cri_loader_load_path(s32,s32,s32,s64,s64,s32,s64);
s32 asset_queue_path_read(s32 a,s32 b,s32 c,u32 d,u32 e){
s64 size;
if(asset_io_manager.count<4){
s32 *p=&asset_io_manager.files[a];
if(cri_binder_get_size_by_path(*p,b,&size)==0 && size>=D_0893B738 &&
cri_loader_load_path(asset_io_manager.handles[asset_io_manager.count],*p,b,(u64)e,size,c,(u64)d)==0){
asset_io_manager.slots[asset_io_manager.count].index=a;
asset_io_manager.slots[asset_io_manager.count].zero=0;
asset_io_manager.count++;return 1;
}}return 0;}
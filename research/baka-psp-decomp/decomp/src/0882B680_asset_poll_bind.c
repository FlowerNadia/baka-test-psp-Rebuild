typedef struct {s32 a[5];s32 b[5];s32 rest[17];} Slots; extern Slots asset_io_manager; extern s32 asset_io_error_latch;
extern void cri_binder_has_checked_source_by_id(s32,s32*); extern void cri_binder_get_aux_error(s32,s32*);
extern void cri_binder_unbind(s32); extern void cri_binder_destroy(s32);
extern void crifs_register_binder(s32,s32); extern void crifs_set_default_binder_name(s32);
extern void cri_binder_get_bind_status(s32,s32*);
s32 asset_poll_bind(s32 n){s32 v;cri_binder_get_bind_status(((volatile s32 *)(n*4 + (u32)&asset_io_manager))[5],&v);if(asset_io_error_latch==0){switch(v){case 2:return 1;}}else{return -1;}return 0;}
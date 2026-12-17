extern s32 asset_io_manager[]; extern s32 asset_io_error_latch;
extern void cri_binder_has_checked_source_by_id(s32,s32*); extern void cri_binder_get_aux_error(s32,s32*);
extern void cri_binder_unbind(s32); extern void cri_binder_destroy(s32);
extern void crifs_register_binder(s32,s32); extern void crifs_set_default_binder_name(s32);
extern void cri_binder_get_bind_status(s32,s32*);
s32 asset_check_install_binding(s32 n){s32 v; s32 *p=&asset_io_manager[n]; cri_binder_has_checked_source_by_id(p[5],&v);cri_binder_get_aux_error(p[5],&asset_io_manager[26]);return v;}
void asset_release_binding(s32 n){if(n<5){s32 *p=&asset_io_manager[n];if(p[5])cri_binder_unbind(p[5]);if(p[0])cri_binder_destroy(p[0]);p[5]=0;p[0]=0;}}
void asset_register_binder_prefix(s32 n,s32 x,u8 flag){if(n<5)crifs_register_binder(x,asset_io_manager[n]);if(flag)crifs_set_default_binder_name(x);}
s32 asset_poll_bind(s32 n){s32 v;cri_binder_get_bind_status(asset_io_manager[n+5],&v);if(asset_io_error_latch==0){if(v==2)return 1;return 0;}return -1;}
extern s32 cri_fs_initialized; extern volatile s32 D_08962D54;
extern char D_08951B10[];
extern s32 cri_loader_get_path_capacity(s32, char *, s32);
extern void cri_report_error_code(void);
extern s32 cri_allocator_set_alloc(s32,s32,s32);
extern s32 cri_allocator_alloc(s32,s32);
s32 cri_fs_is_initialized(void) { return cri_fs_initialized; }
s32 cri_fs_get_path_capacity(s32 arg0) {s32 r; if (arg0) r=cri_loader_get_path_capacity(arg0,D_08951B10,-2); else {cri_report_error_code();r=-2;} return r;}
s32 cri_fs_set_alloc_callback(s32 a,s32 b) { return cri_allocator_set_alloc(D_08962D54,a,b); }
s32 cri_fs_alloc_work(s32 a) { return cri_allocator_alloc(D_08962D54,a); }

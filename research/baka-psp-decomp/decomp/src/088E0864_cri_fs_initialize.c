extern char D_089514B0[],D_08951510[];extern char *D_08AE635C;
extern s32 cvfs_get_default_device(void);
extern void libc_cstring_length(s32),crifs_acquire_stream_pool(void),crifs_get_device_interface(void);
extern void cvfs_add_device(char*,void(*)(void),s32),cvfs_set_default_device(char*),crifs_init_binder_registry(void),crifs_set_base_path(s32);
void cri_fs_initialize(s32 *p){
D_08AE635C=D_089514B0;
libc_cstring_length(cvfs_get_default_device());
crifs_acquire_stream_pool();
cvfs_add_device(D_08951510,crifs_get_device_interface,0);
cvfs_set_default_device(D_08951510);
crifs_init_binder_registry();
if(p && *p)crifs_set_base_path(*p);
}
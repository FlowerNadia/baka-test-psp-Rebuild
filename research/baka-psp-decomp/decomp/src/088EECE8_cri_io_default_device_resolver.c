extern s32 libc_cstring_length(void),cri_mem_io_get_interface(void),cri_psp_io_get_interface(void);
extern void cri_psp_io_get_device_id(void*,s32*);
extern s32 libc_strncmp(void*,const char*,s32);
extern char D_08952F38[];
s32 cri_io_default_device_resolver(void*a,s32*b,s32*c){s32 t=-1;if(libc_cstring_length()>=13)t=libc_strncmp(a,D_08952F38,9);if(b){if(t==0)*b=1;else cri_psp_io_get_device_id(a,b);}if(c){if(t==0)*c=cri_mem_io_get_interface();else *c=cri_psp_io_get_interface();}return 0;}
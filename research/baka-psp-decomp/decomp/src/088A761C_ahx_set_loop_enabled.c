void libc_copy_cstring_padded(s32,s32,s32);void libc_copy_cstring(s32,s32);
void crw_strncpy_ignoring_capacity(s32 a,s32 unused,s32 c,s32 d){libc_copy_cstring_padded(a,c,d);}
void crw_strcpy_ignoring_capacity(s32 a,s32 unused,s32 c){libc_copy_cstring(a,c);}
void ahx_set_loop_enabled(void*p,s32 x){if(x==0){*(s32*)((u8*)p+0x38)=0;return;}*(s32*)((u8*)p+0x38)=1;}
typedef struct{ s32 unk; void(*fn)(void*,s32); } Dev;
Dev*cvfs_register_device_interface(char*,void*);
void cvfs_forward_device_error(void);
extern void(*D_08ADAD2C)(s32,char*,s32);extern s32 D_08ADAD30;
extern char D_0894A980[],D_0894A9A4[],D_0894A9C8[];
void cvfs_add_device(char*name,void*iface){Dev*p;if(name){if(iface){p=cvfs_register_device_interface(name,iface);if(p){if(p->fn)p->fn(cvfs_forward_device_error,0);}else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A980,0);}else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A9A4,0);}else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A9C8,0);}
typedef struct {s32 unk;void(*fn)(void*,s32);} Dev;
Dev *cvfs_register_device_interface(char*,void*);void cvfs_forward_device_error(void);
extern void(*D_08ADAD2C)(s32,char*,s32);extern s32 D_08ADAD30;
extern char D_0894A980[],D_0894A9A4[],D_0894A9C8[];
void cvfs_add_device(char*n,void*i){Dev*p;if(!n){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A9C8,0);return;}if(!i){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A9A4,0);return;}p=cvfs_register_device_interface(n,i);if(!p){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A980,0);return;}if(p->fn)p->fn(cvfs_forward_device_error,0);}
extern char D_08ADB07C[];
s32 libc_cstring_length(char*);void libc_copy_bytes(void*,void*,s32);
void cvfs_copy_default_device(char*p){s32 n=libc_cstring_length(D_08ADB07C)+1;if(D_08ADB07C[0])libc_copy_bytes(p,D_08ADB07C,n);else p[0]=0;}
extern s32 acs_default_server;
void acs_api_enter_stub(void),acs_api_leave_stub(void),acsvhl_disable(s32);
s32 acssvr_get_vhl(s32),acssnd_get_fading_flag(s32);
void acs_api_vhl_disable(void){acs_api_enter_stub();acsvhl_disable(acssvr_get_vhl(acs_default_server));acs_api_leave_stub();}
s32 acs_api_sound_get_fading_flag(s32 a){s32 r;acs_api_enter_stub();r=acssnd_get_fading_flag(a);acs_api_leave_stub();return r;}
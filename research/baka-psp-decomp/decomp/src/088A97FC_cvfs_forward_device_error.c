extern s32 acs_default_server;void acs_api_enter_stub(void),acs_api_leave_stub(void);s32 acssvr_get_vhl(s32),acsvhl_get_release_duration(s32);
s32 acs_api_vhl_get_release_duration(void){s32 r;acs_api_enter_stub();r=acsvhl_get_release_duration(acssvr_get_vhl(acs_default_server));acs_api_leave_stub();return r;}
typedef struct{u8 pad[0x60];s32(*cb)(s32,s32,s32,s32);}Handler;Handler*cvfs_find_device(void);
s32 cvfs_query_path_prefix_mode(void*a) __attribute__((noinline));
s32 cvfs_query_path_prefix_mode(void*a){Handler*p=cvfs_find_device();s32 r=0;if(p){if(p->cb)r=p->cb(0,100,0,0);}return r;}
extern char D_08ADB07C[],D_08ADB088[],D_0894B058[];void crw_strcpy_ignoring_capacity(char*,s32,const char*);s32 crw_sprintf_ignoring_capacity(char*,s32,const char*,...);
void cvfs_prepend_device_if_needed(const char*a,char*b){if(!a)a=D_08ADB07C;if(cvfs_query_path_prefix_mode((void*)a)==1){crw_strcpy_ignoring_capacity(D_08ADB088,0x129,b);crw_sprintf_ignoring_capacity(b,0x129,D_0894B058,a,D_08ADB088);}}
extern void(*D_08ADAD2C)(s32,const char*,s32);extern s32 D_08ADAD30;
void cvfs_forward_device_error(s32 unused,const char*a,s32 b){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,a,b);}

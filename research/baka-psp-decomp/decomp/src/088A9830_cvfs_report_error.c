extern s32 acs_default_server;extern void acs_api_enter_stub(void),acs_api_leave_stub(void);extern s32 acssvr_get_vhl(s32),acsvhl_get_attenuation_depth(s32);
s32 acs_api_vhl_get_attenuation_depth(void){s32 r;acs_api_enter_stub();r=acsvhl_get_attenuation_depth(acssvr_get_vhl(acs_default_server));acs_api_leave_stub();return r;}
extern void (*D_08ADAD2C)(s32,const char*,s32);extern s32 D_08ADAD30;
void cvfs_report_error(const char *s){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,s,0);}
extern s32 D_08ADAD34;extern char *D_08ADAD38;extern char D_0894A94C[],D_08ADAD3C[],D_08ADAE7C[],D_08ADB07C[];
extern void *memset(void*,s32,u32);
void cvfs_init(void){D_08ADAD38=D_0894A94C;if(D_08ADAD34==0){memset(D_08ADAD3C,0,320);memset(D_08ADAE7C,0,512);D_08ADB07C[0]=0;D_08ADB07C[1]=0;D_08ADB07C[2]=0;D_08ADB07C[3]=0;D_08ADB07C[4]=0;D_08ADB07C[5]=0;D_08ADB07C[6]=0;D_08ADB07C[7]=0;D_08ADB07C[8]=0;}++D_08ADAD34;}
typedef struct CvFile {s32(**vt)(s32);s32 handle;}CvFile;
extern void cvfs_clear_handle(CvFile*);extern char D_0894B0D4[],D_0894B0EC[];
void cvfs_close(CvFile*p){if(p){if(p->vt[5]){p->vt[5](p->handle);cvfs_clear_handle(p);}else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B0D4,0);}else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B0EC,0);}
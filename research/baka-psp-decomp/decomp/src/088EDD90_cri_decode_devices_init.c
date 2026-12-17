extern s32 cri_decode_device_count_value,cri_decode_devices[],cri_decode_workspaces[];
extern u8 cri_decode_thread_name[],cri_decode_device_storage[],cri_decode_thread_work[],cri_decode_workspace_storage[];
extern char D_08952C6C[],D_08952C88[],D_08952C90[],D_08952CBC[];
extern void *memset(void*,s32,u32);
extern s32 cri_snprintf(char*,u32,const char*,...);
extern s32 cri_job_device_create(void*,void*);
extern s32 crilayla_init_workspace(void*);
extern void cri_job_device_set_thread_priority(s32,s32),cri_report_error(s32,const char*);
s32 cri_decode_devices_init(s32 a){
s32 p[9];s32 i;u8 *devbase=cri_decode_device_storage,*decbase=cri_decode_workspace_storage;u8 *work;
cri_decode_device_count_value=1;
memset(devbase,0,0xd8);
memset(decbase,0,0x124);work=cri_decode_thread_work;
for(i=0;i<1;i++){
p[1]=0;p[2]=0;p[3]=0;p[4]=0;p[5]=0;p[6]=0;p[7]=0;p[8]=0;p[0]=a;
cri_snprintf((char*)cri_decode_thread_name+i*32,32,D_08952C88,D_08952C6C,i);
p[1]=(s32)(cri_decode_thread_name+i*32);p[6]=(s32)(work+i*144);p[7]=144;p[8]=4096;
cri_decode_devices[i]=cri_job_device_create(devbase+i*216,p);
if(!cri_decode_devices[i]){cri_report_error(0,D_08952C90);return -1;}
cri_decode_workspaces[i]=crilayla_init_workspace(decbase+i*292);
if(!cri_decode_workspaces[i]){cri_report_error(0,D_08952CBC);return -1;}
cri_job_device_set_thread_priority(cri_decode_devices[i],50);
}return 0;}
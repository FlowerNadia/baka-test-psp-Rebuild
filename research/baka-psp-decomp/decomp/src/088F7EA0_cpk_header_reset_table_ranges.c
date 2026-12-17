extern void *cri_read_devices[2];extern s32 cri_read_devices_init_flag;extern char cri_read_device_work[];
extern void cri_job_device_destroy(void*),memset(void*,s32,s32);
s32 cri_read_devices_shutdown(void){if(cri_read_devices[0]){cri_job_device_destroy(cri_read_devices[0]);cri_read_devices[0]=0;}if(cri_read_devices[1]){cri_job_device_destroy(cri_read_devices[1]);cri_read_devices[1]=0;}memset(cri_read_device_work,0,432);cri_read_devices_init_flag=0;return 0;}
s32 cpk_gtoc_set_alignment_override(s32*p,s32 a){s32 r=a;if(a<=0)r=-1;p[2]=r;return r;}
typedef struct{u32 pad[2];volatile s64 value[8];u8 rest[64];volatile s32 flag;} Stats;
void cpk_header_reset_table_ranges(Stats*p){p->flag=0;p->value[0]=0;p->value[1]=0;p->value[2]=0;p->value[3]=0;p->value[4]=0;p->value[5]=0;p->value[6]=0;p->value[7]=0;}
s64 cpk_get_toc_offset(Stats*p){return p->value[0];}
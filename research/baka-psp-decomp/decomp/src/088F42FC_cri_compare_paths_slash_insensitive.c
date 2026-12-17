extern s32 cri_writer_initialized;
extern char D_08953F08[],D_08953FA0[];
extern void cri_report_error(s32,char *),cri_writer_destroy_pool(void),cri_fs_shutdown_noop(void);
s32 cri_writer_shutdown(void){if(!cri_writer_initialized){cri_report_error(0,D_08953F08);return -1;}cri_writer_destroy_pool();cri_fs_shutdown_noop();cri_writer_initialized=0;return 0;}
extern void *cri_read_devices[2];
extern s32 cri_read_devices_init_flag;
extern char cri_read_device_work[];
extern void cri_job_device_destroy(void *),memset(void *,s32,s32);
s32 cri_read_devices_shutdown(void){if(cri_read_devices[0]){cri_job_device_destroy(cri_read_devices[0]);cri_read_devices[0]=0;}if(cri_read_devices[1]){cri_job_device_destroy(cri_read_devices[1]);cri_read_devices[1]=0;}memset(cri_read_device_work,0,0x1B0);return cri_read_devices_init_flag=0;}
s32 cri_compare_paths_slash_insensitive(s8 *a,s8 *b){s32 i;for(i=0;;i++){s32 d;if(a[i]=='/'&&b[i]=='\\')continue;if(a[i]=='\\'&&b[i]=='/')continue;d=a[i]-b[i];if(d||!a[i])return d;}}
s32 cpk_toc_row_count(s32 *p){if(!p[0]){cri_report_error(0,D_08953FA0);return 0;}return p[1];}
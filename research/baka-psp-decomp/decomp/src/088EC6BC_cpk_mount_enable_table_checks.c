extern s32 cri_io_device_resolver;
extern void cri_loader_get_error_code(s32,void*);
extern void cpk_header_enable_table_checks(void*);
extern void cpk_mount_get_work_sizes(void*,s32,s32*,s32*,s32*);
extern void cri_report_error(s32,char*,...);
extern void cri_report_error_arg(s32,char*,...);
extern char D_089527A8[],D_089527FC[],D_0895285C[];
s32 cri_io_set_device_resolver(s32 a){cri_io_device_resolver=a;return 0;}
s32 cpk_mount_get_loader_error(s32 *p){s32 out[4];cri_loader_get_error_code(p[1],out);return out[0];}
s32 cpk_mount_enable_table_checks(s32 *p){s32 r=0;if(p[0]<5){cpk_header_enable_table_checks((char*)p+0x28);r=1;}return r;}
void cpk_mount_report_work_shortage(s32 *p){s32 x[3];s32 sum,limit,diff,n;char *fmt;x[0]=0;x[1]=0;x[2]=0;cpk_mount_get_work_sizes(p,0,&x[0],&x[1],&x[2]);sum=x[0]+x[1]+x[2];if(p[0x188/4]){cri_report_error(0,D_089527A8);}else{limit=p[0x164/4];diff=sum-limit;n=sum;fmt=D_089527FC;if(limit<sum)n=diff;else fmt=D_0895285C;cri_report_error_arg(0,fmt,n,diff);}}

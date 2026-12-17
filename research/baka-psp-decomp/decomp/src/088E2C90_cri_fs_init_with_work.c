typedef struct {s32 x[9];} Config;
extern char D_089518C4[],D_0895192C[],D_08951954[],D_08951960[];
extern s32 cri_fs_initialized; extern void *cri_fs_owned_work; extern char *volatile D_08AE6DF4;
s32 cri_fs_calculate_work_size(Config*,s32*),cri_fs_validate_config(Config*);
s32 cri_fs_pre_init(void),cri_fs_init_subsystems(Config*,void*,s32),cri_fs_post_init_stub(Config*,void*,s32);
void cri_fs_finalize(void); void *cri_fs_alloc_work(s32);
void cri_report_error(s32,char*),cri_report_error_code(s32,char*,s32);
s32 cri_fs_init_with_work(Config *cfg,void *buffer,s32 size) {
Config defaults; s32 needed; s32 result,status;void *work;
D_08AE6DF4=D_089518C4;
if(!cfg) {defaults.x[0]=0;defaults.x[1]=16;defaults.x[2]=16;defaults.x[3]=2;defaults.x[4]=16;defaults.x[5]=0;defaults.x[6]=16;defaults.x[7]=16;defaults.x[8]=256;cfg=&defaults;}
status=cri_fs_validate_config(cfg);
if(status) return status;
if(cri_fs_initialized) {cri_report_error(0,D_08951960);return -1;}
cri_fs_initialized=1;
status=cri_fs_calculate_work_size(cfg,&needed);
if(needed<0) goto error;
if((buffer==0)&(size==0)) {
work=cri_fs_alloc_work(needed);
if(!work){cri_report_error_code(0,D_08951954,-3);goto error;}
size=needed;cri_fs_owned_work=work;
} else {work=buffer;if(size<needed) {cri_report_error(0,D_0895192C);goto error;}}
status=cri_fs_pre_init(); if(status)goto error;
status=cri_fs_init_subsystems(cfg,work,size); if(status)goto error;
status=cri_fs_post_init_stub(cfg,work,size);if(status)goto error;
return 0;
error:cri_fs_finalize();return status;
}

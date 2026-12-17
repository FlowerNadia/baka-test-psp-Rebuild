typedef struct {s32 a,b,c;} CFG;
extern s32 cri_loader_initialized;extern char D_089535D4[],D_089535E0[];
extern void cri_report_error_code(s32,char*,s32),cri_report_error(s32,char*),cri_fs_init_noop(void),cri_loader_finalize(void);
extern s32 cri_loader_init_pools(CFG*,s32,s32);
s32 cri_loader_initialize(CFG*p,s32 a,s32 b){CFG c;s32 r;c.a=p->a;c.b=p->b;c.c=p->c;if(c.a<0||c.b<0){cri_report_error_code(0,D_089535D4,-2);return -2;}if(cri_loader_initialized){cri_report_error(0,D_089535E0);return -1;}cri_loader_initialized=1;cri_fs_init_noop();r=cri_loader_init_pools(&c,a,b);if(!r)return 0;cri_loader_finalize();return r;}
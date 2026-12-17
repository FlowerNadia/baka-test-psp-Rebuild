extern s32 cri_psp_last_io_error;
extern char D_089537C0[],D_089537CC[],D_089537D8[];
extern s32 cri_loader_prepare_source(s32,s32,s32,s32,s32);
extern void cri_report_error_code(s32,char*,s32);
s32 cri_psp_io_get_last_error(void){return cri_psp_last_io_error;}
s32 cri_loader_prepare_id(s32 a,s32 b,s32 c){c &=65535;if(!a){cri_report_error_code(0,D_089537C0,-2);return -2;}return cri_loader_prepare_source(a,b,0,c,0);}
s32 cri_loader_prepare_with_handle(s32 a,s32 b,s32 c){if(!a){cri_report_error_code(0,D_089537CC,-2);return -2;}return cri_loader_prepare_source(a,0,b,-1,c);}
s32 cri_loader_check_nonnull(s32 a){s32 r=0;if(!a){cri_report_error_code(0,D_089537D8,-2);r=-2;}return r;}
#define F(p,t,o) (*(volatile t*)((char*)(p)+(o)))
void cpk_itoc_init(void*p){F(p,s32,32)=0;F(p,s32,0)=0;F(p,s32,4)=0;F(p,s32,8)=0;F(p,s32,12)=0;F(p,s16,16)=0;F(p,s32,20)=0;F(p,s32,24)=0;F(p,s32,28)=0;}
extern void cpk_mount_get_work_sizes(s32*,s32*,s32*,s32*,s32*);
s32 cpk_mount_get_required_work_size(s32*p){s32 a,b,c,d,r,t;a=0;r=-1;b=0;d=0;c=0;if(*p==18){cpk_mount_get_work_sizes(p,&a,&b,&c,&d);t=b+d+c;r=t>a?t:a;}return r;}
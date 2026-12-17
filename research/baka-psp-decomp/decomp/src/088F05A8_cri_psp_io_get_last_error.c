extern s32 cri_psp_last_io_error;
extern char D_089537C0[],D_089537CC[],D_089537D8[];
extern s32 cri_loader_prepare_source(s32,s32,s32,s32,s32);
extern void cri_report_error_code(s32,char*,s32,...);
s32 cri_psp_io_get_last_error(void){return cri_psp_last_io_error;}
s32 cri_loader_prepare_id(s32 a,s32 b,s32 c){s32 r; c &=65535;if(a)r=cri_loader_prepare_source(a,b,0,c,0);else{cri_report_error_code(0,D_089537C0,-2,c,0);r=-2;}return r;}
s32 cri_loader_prepare_with_handle(s32 a,s32 b,s32 c){s32 r;if(a)r=cri_loader_prepare_source(a,0,b,-1,c);else{cri_report_error_code(0,D_089537CC,-2,-1,c);r=-2;}return r;}
s32 cri_loader_check_nonnull(s32 a){s32 r=0;if(!a){cri_report_error_code(0,D_089537D8,-2);r=-2;}return r;}
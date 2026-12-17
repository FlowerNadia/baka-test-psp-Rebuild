extern s32 cri_psp_extra_open_flags;
extern char D_08953790[],D_089537A8[],D_089537B4[];
extern s32 cri_loader_prepare_source(s32,s32,s32,s32,s32);
extern s32 cri_loader_read_range_i32(s32,s32,s32,s32,s32);
extern s32 cri_loader_submit_range(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void cri_report_error_code(s32,char*,s32);
s32 cri_psp_io_get_extra_open_flags(void){return cri_psp_extra_open_flags;}
s32 cri_loader_load_path_i32(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g){
s32 r;if(a){r=cri_loader_prepare_source(a,b,c,-1,0);if(r==0)r=cri_loader_read_range_i32(a,d,e,f,g);}else{cri_report_error_code(0,D_08953790,-2);r=-2;}return r;}
s32 cri_loader_load_with_handle(s32 a,s32 b,s32 c,s32 d,s32 e,s32 f,s32 g,s32 h,s32 i,s32 j,s32 k,s32 l){
s32 r;if(a){r=cri_loader_prepare_source(a,0,c,-1,b);if(r==0)r=cri_loader_submit_range(a,0,e,f,g,h,i,j,k,l);}else{cri_report_error_code(0,D_089537A8,-2);r=-2;}return r;}
s32 cri_loader_prepare_path(s32 a,s32 b,s32 c){s32 r;if(a)r=cri_loader_prepare_source(a,b,c,-1,0);else{cri_report_error_code(0,D_089537B4,-2);r=-2;}return r;}
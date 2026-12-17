extern char D_089537A8[];
extern s32 cri_loader_prepare_source(void*,s32,s32,s32,s32);
extern s32 cri_loader_submit_range(void*,s64,s64,s32,s64);
extern void cri_report_error_code(void*,char*,s32);
s32 cri_loader_load_with_handle(void*a,s32 b,s32 c,s32 d,s64 offset,s64 size,s32 buf,s64 size2){s32 r;switch(a!=0){case 0:cri_report_error_code(0,D_089537A8,-2);return -2;default:r=cri_loader_prepare_source(a,0,c,-1,b);if(r)return r;return cri_loader_submit_range(a,offset,size,buf,size2);}}
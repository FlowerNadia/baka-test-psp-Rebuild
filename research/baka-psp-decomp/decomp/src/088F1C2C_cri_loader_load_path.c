extern s32 cri_loader_prepare_source(s32,s32,s32,s32,s32);
extern s32 cri_loader_submit_range(s32,s64,s64,s32,s64);
extern void cri_report_error_code(s32,char*,s32);
extern char D_08953778[],D_08953784[];
s32 cri_loader_load_path(s32 a,s32 b,s32 c,s64 offset,s64 size,s32 buf,s64 size2){
s32 r;
switch(a!=0){case 0:cri_report_error_code(0,D_08953784,-2);return -2;
default:if(offset<0){cri_report_error_code(0,D_08953778,-2);return -2;}
r=cri_loader_prepare_source(a,b,c,-1,0);if(r)return r;return cri_loader_submit_range(a,offset,size,buf,size2);}}
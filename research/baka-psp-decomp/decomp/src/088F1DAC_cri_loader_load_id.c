extern s32 cri_loader_prepare_source(void*,void*,s32,s32,s32);
extern s32 cri_loader_submit_range(void*,s64,s64,void*,s64);
extern void cri_report_error_code(s32,char*,s32);extern char D_0895379C[];
s32 cri_loader_load_id(void*p,void*name,u16 flags,s64 off,s64 size,void*buf,s64 size2){s32 r;if((p==0)|(name==0))goto error;r=cri_loader_prepare_source(p,name,0,flags,0);if(r)return r;return cri_loader_submit_range(p,off,size,buf,size2);error:cri_report_error_code(0,D_0895379C,-2);return -2;}
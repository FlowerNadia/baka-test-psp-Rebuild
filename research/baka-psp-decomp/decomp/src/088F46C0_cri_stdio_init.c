extern s32 cri_stdio_initialized;
extern char D_08953E30[],D_08953E60[];
extern void cri_report_error_code(s32,char*,s32);
extern void cri_report_error(s32,char*);
extern s32 cri_stdio_create_pool(s32,void*,s32);
extern s32 cri_stdio_shutdown(void);
s32 cri_stdio_init(s32 a,void *work,s32 size){s32 r;if((a<0)|(work==0)){cri_report_error_code(0,D_08953E60,-2);return -2;}if(cri_stdio_initialized){cri_report_error(0,D_08953E30);return -1;}cri_stdio_initialized=1;r=cri_stdio_create_pool(a,work,size);if(r){cri_stdio_shutdown();return r;}return 0;}
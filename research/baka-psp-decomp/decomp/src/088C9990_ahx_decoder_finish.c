/* identical to psprna_finish (matched), with its names changed by decompdecomp */
extern s32 ahx_decoder_refcount; extern void ahx_synthesis_finish(void);
extern void (*D_08ADAD2C)(s32,const char*,s32); extern s32 D_08ADAD30;
extern char D_0894B458[],D_0894B420[],D_0894B43C[],D_0894B3E8[],D_0894B404[];
typedef s32 (*CvFn)(s32,s32,s32,s32);
typedef struct { CvFn f[26]; } CvVt;
typedef struct {CvVt *vt; s32 handle;} CvFile;
void ahx_decoder_finish(void){if(--ahx_decoder_refcount==0)ahx_synthesis_finish();}
s32 cvfs_request_close(CvFile*p){s32 r=-1;if(p){CvFn f=p->vt->f[24];if(f)r=f(p->handle,601,0,0);}else{if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B458,0);}return r;}
s32 cvfs_optional_function_2(CvFile*p,s32 a,s32 b,s32 c){s32 r=0;if(p){CvFn f=p->vt->f[25];if(f)r=f(p->handle,a,b,c);else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B420,0);}else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B43C,0);return r;}
s32 cvfs_optional_function_1(CvFile*p,s32 a,s32 b,s32 c){s32 r=0;if(p){CvFn f=p->vt->f[24];if(f)r=f(p->handle,a,b,c);else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B3E8,0);}else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B404,0);return r;}
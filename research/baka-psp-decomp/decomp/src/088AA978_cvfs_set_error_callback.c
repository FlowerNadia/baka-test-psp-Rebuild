extern void (*D_08ADAD2C)(s32,const char*,s32);extern s32 D_08ADAD30;
extern char D_0894B380[],D_0894B3A4[],D_0894B47C[],D_0894B344[],D_0894B360[];
typedef struct {s32 (*f[26])(s32,s32,s32,s32);} VT;typedef struct{VT*vt;s32 handle;} File;
void cvfs_set_error_callback(void(*a)(s32,const char*,s32),s32 b){if(!a){D_08ADAD2C=0;D_08ADAD30=0;}else{D_08ADAD2C=a;D_08ADAD30=b;}}
s32 cvfs_get_max_byte_rate(File*p){if(!p){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B3A4,0);return 0;}if(p->vt->f[19])return p->vt->f[19](p->handle,0,0,0);if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B380,0);return 0;}
s32 cvfs_is_retry_available(File*p){s32 r=1;if(p){if(p->vt->f[24])r=p->vt->f[24](p->handle,400,0,0);return r;}if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B47C,0);return 0;}
s32 cvfs_get_transfer_count(File*p){s32 r=0;if(!p){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B360,0);return 0;}if(p->vt->f[14])r=p->vt->f[14](p->handle,0,0,0);else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B344,0);return r;}
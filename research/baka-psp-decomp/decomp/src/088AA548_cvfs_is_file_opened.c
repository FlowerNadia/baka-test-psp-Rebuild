extern void (*D_08ADAD2C)(s32,const char*,s32);extern s32 D_08ADAD30;
extern char D_0894B2A4[],D_0894B2CC[],D_0894B2E8[],D_0894B308[],D_0894B324[];
typedef s32 (*Fn)();typedef struct {Fn f[26];} Vt;typedef struct {Vt*vt;s32 handle;} File;
s32 cvfs_file_command_501(File*p){if(!p)return 0;if(p->vt->f[24])return p->vt->f[24](p->handle,501,0,0);return 0;}
s32 cvfs_get_sector_length(File*p){s32 r=0;if(!p){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B2E8,0);return 0;}if(p->vt->f[12])r=p->vt->f[12](p->handle);else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B2CC,0);return r;}
static inline void report(char*m,s32 n);
s32 cvfs_is_file_opened(File*p){if(!p){report(D_0894B2A4,0);return 0;}if(p->vt->f[24])return p->vt->f[24](p->handle,600,0,0);return 1;}
static inline void report(char*m,s32 n){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,m,n);}
void cvfs_set_sector_length(File*p,s32 n){if(!p){report(D_0894B324,0);return;}if(p->vt->f[13])p->vt->f[13](p->handle,n);else report(D_0894B308,0);}

extern void (*D_08ADAD2C)(s32,const char*,s32); extern s32 D_08ADAD30;
extern char D_0894B0D4[],D_0894B0EC[];
typedef s32 (*Fn)(); typedef struct {Fn f[26];} Vt; typedef struct {Vt*vt;s32 handle;} File;
extern void cvfs_clear_handle(File*);
static inline void report(char*m,s32 n){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,m,n);}
void cvfs_close(File*p){if(!p){report(D_0894B0EC,0);return;}if(p->vt->f[5]){p->vt->f[5](p->handle);cvfs_clear_handle(p);}else report(D_0894B0D4,0);}
extern s32 D_08AE5784;extern u8 pspmout_instance[],pspmout_mutex[];extern char D_0894C250[];
extern void pspmout_delete_thread(void),pspm_common_shutdown(void),pspm_report_error(char*);extern void*memset(void*,s32,u32);extern s32 sceKernelDeleteLwMutex(void*);
void pspmout_shutdown(void){if(--D_08AE5784==0){pspmout_delete_thread();memset(pspmout_instance,0,0x1100);pspm_common_shutdown();if(sceKernelDeleteLwMutex(pspmout_mutex))pspm_report_error(D_0894C250);}}
extern void*sjrbf_create(void*,s32,s32);
typedef struct {s8 used,active,flag,channel;s16 x4,v6,v8;u16 xa;void*a,*b;u8 pad[0x1080-0x14];void*c,*d;} Mout;
static inline Mout *init(Mout*p,s8 channel){if(p){p->a=sjrbf_create((u8*)p+0x80,0x400,0);p->b=sjrbf_create((u8*)p+0x480,0x400,0);p->c=(u8*)p+0x880;p->used=1;p->v8=-32768;p->d=(u8*)p+0xc80;p->channel=channel;p->active=0;p->v6=-32768;}return p;}
Mout*pspmout_create(s8 channel){Mout*p=(Mout*)pspmout_instance;if(p->used)return 0;p->flag=0;return init(p,channel);}
extern void (*D_08ADAD2C)(s32,const char*,s32);extern s32 D_08ADAD30;
extern char D_0894B248[],D_0894B274[],D_0894B210[],D_0894B22C[];
typedef s32(*CvFn)(s32,s32,s32,s32);typedef struct{CvFn f[26];}CvVt;typedef struct{CvVt*vt;s32 handle;}CvFile;
s32 cvfs_get_file_size_by_handle(CvFile*p){s32 r=0x7fffffff;if(!p){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B274,0);return -1;}if(p->vt->f[24]){r=p->vt->f[24](p->handle,300,0,0);if(r==-1){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B248,0);return -1;}}return r;}
s32 cvfs_get_status(CvFile*p){s32 r=3;if(!p){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B22C,0);return 3;}if(p->vt->f[11])r=((s32(*)(s32))p->vt->f[11])(p->handle);else if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B210,0);return r;}
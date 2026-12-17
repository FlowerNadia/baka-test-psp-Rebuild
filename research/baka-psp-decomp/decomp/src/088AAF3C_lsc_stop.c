typedef struct{s32 x0,channels;void *children[2];void *handle;s32 x14[5];s32 volume;} RNA;
extern s32 pspm_set_channel_volume(void*,s32,s32),D_0895D3C0[];
void psprna_set_volume(RNA*p,s32 v){s32 i,*q,zero=0,low=-999;v=v<zero?v:zero;v=v>low?v:low;i=0;p->volume=v;if(p->channels>0){q=&D_0895D3C0[-v];do{pspm_set_channel_volume(p->handle,i++,*q);}while(i<p->channels);}}
typedef struct __attribute__((packed)){s32 x;s8 a,b,c;} Str7;
extern Str7 D_0894BD90,pspci_device_prefix;
extern char D_0895E374[];
extern volatile s32 D_0895E364;
extern s8 pspci_directory[],D_0894BD98[];
void *pspci_init_paths(void){s32 x=D_0894BD90.x;s8 a=D_0894BD90.a,b=D_0894BD90.b,c=D_0894BD90.c;pspci_device_prefix.x=x;pspci_device_prefix.a=a;pspci_device_prefix.b=b;pspci_device_prefix.c=c;D_0895E364;pspci_directory[0]=0;return D_0895E374;}
extern u32 libc_cstring_length(s8*);
extern void libc_copy_cstring_padded(s8*,s8*,u32);
void pspci_set_directory(s8*p){u32 n;if(p){if((p[0]!='/')&(p[0]!='\\')){s8 a=D_0894BD98[0],b=D_0894BD98[1];pspci_directory[0]=a;pspci_directory[1]=b;}else pspci_directory[0]=0;n=libc_cstring_length(p)+1;if(n>257)n=257;libc_copy_cstring_padded(pspci_directory,p,n);}else pspci_directory[0]=0;}
typedef struct{s8 x0,state,flag,pad;char p4[24];s32 x1c,x20,x24,stream,x2c,x30,x34;} LSC;
extern void lsc_entry_hook_noop(void),lsc_exit_hook_noop(void),lsc_report_error(char*),adxstmf_stop_sync(s32);
extern char D_0894B500[];
void lsc_stop(LSC*p){lsc_entry_hook_noop();if(!p)lsc_report_error(D_0894B500);else {if(p->stream){adxstmf_stop_sync(p->stream);p->flag=0;}if(p->state){p->state=0;p->x2c=0;lsc_entry_hook_noop();if(!p->state){p->x1c=0;p->x20=0;p->x24=0;}lsc_exit_hook_noop();p->x34=0;}}lsc_exit_hook_noop();}
typedef struct {s32 x0,channels; void *children[2]; void *handle; s32 x14[5]; s32 volume;} RNA;
extern s32 pspm_set_channel_volume(void*,s32,s32);
extern s32 D_0895D3C0[];
void psprna_set_volume(RNA *p,s32 v){s32 i; s32 *q; v=v<0?v:0; v=v>-999?v:-999; i=0; p->volume=v; if(p->channels>0){q=&D_0895D3C0[-v];do{pspm_set_channel_volume(p->handle,i++,*q);}while(i<p->channels);}}
extern void lsc_entry_hook_noop(void),lsc_exit_hook_noop(void),lsc_report_error(const char*,...);
extern char D_0894B764[],D_0894B70C[],D_0894B738[];
s32 lsc_get_min_buffer_bytes(void *p){s32 r=-1;lsc_entry_hook_noop();if(p)r=*(s32*)((u8*)p+0x14);else lsc_report_error(D_0894B764);lsc_exit_hook_noop();return r;}
void lsc_set_min_buffer_bytes(void *p,s32 v){lsc_entry_hook_noop();if(!p)lsc_report_error(D_0894B70C);else if(v<0||v>*(s32*)((u8*)p+0x18))lsc_report_error(D_0894B738,v);else *(s32*)((u8*)p+0x14)=v;lsc_exit_hook_noop();}
extern s32 sceIoRead(s32,void*,s32),sceUmdGetDriveStat(void);
s32 pspci_read_checked(s32 fd,void *buf,s32 n,s32 mode){s32 r;if(mode==2&&!(sceUmdGetDriveStat()&32))return -1;r=sceIoRead(fd,buf,n);if(mode==2&&!(sceUmdGetDriveStat()&32))return -2;return r;}

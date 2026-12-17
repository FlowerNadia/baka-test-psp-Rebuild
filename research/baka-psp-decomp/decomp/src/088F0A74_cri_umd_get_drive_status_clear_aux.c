extern s32 cri_psp_io_failure_mode,cri_ms_notify_count,cri_ms_notify_arg;
s32 cri_psp_io_get_failure_mode(void){return cri_psp_io_failure_mode;}
void cri_ms_get_callback_values(s32*a,s32*b){*a=cri_ms_notify_count;*b=cri_ms_notify_arg;}
extern s32 sceUmdGetDriveStat(void);
void cri_umd_get_drive_status_clear_aux(s32*a){*a=0;sceUmdGetDriveStat();}
extern s32 libc_cstring_length(const char*);
s32 cri_path_has_edat_suffix(const char*a){s32 n=libc_cstring_length(a);const char*p=a+n;s32 r=0;if(n>=5){char dot=p[-5],e=p[-4],d=p[-3],v=p[-2],t=p[-1];s32 x=0;if((dot=='.')&&((e=='e')|(e=='E'))&&((d=='d')|(d=='D'))&&((v=='a')|(v=='A')))x=((t=='t')|(t=='T'));r=x;}return r;}
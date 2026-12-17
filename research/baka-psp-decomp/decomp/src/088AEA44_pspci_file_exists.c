extern s32 D_0895E368,D_0895E36C;
extern char pspci_resolved_path[],D_0894BB3C[];
extern void pspci_lookup_preopened(void*,void*),pspci_build_path(void*,void*);
extern s32 pspci_classify_device(void*),pspci_open_with_umd_retry(void*,s32,s32,s32),sceIoClose(s32);
extern void adx_log_mode_zero(char*,...);
s32 pspci_file_exists(void *a){s32 info[4],fd,t,r;if(!a){r=0;goto end;}{pspci_lookup_preopened(a,info);if(!info[1]){pspci_build_path(a,pspci_resolved_path);fd=pspci_open_with_umd_retry(pspci_resolved_path,D_0895E36C,D_0895E368,pspci_classify_device(pspci_resolved_path));if(fd<0){r=0;goto end;}t=sceIoClose(fd);if(t)adx_log_mode_zero(D_0894BB3C,t);}r=1;}end:return r;}
extern s8 pspci_directory[],D_0894BD98[];
extern u32 libc_cstring_length(s8*);extern void libc_copy_cstring_padded(s8*,s8*,u32);
void pspci_set_directory(s8*p){u32 n;if(p){if((p[0]!='/')&(p[0]!='\\'))__builtin_memcpy(pspci_directory,D_0894BD98,2);else pspci_directory[0]=0;n=libc_cstring_length(p)+1;if(n>257)n=257;libc_copy_cstring_padded(pspci_directory,p,n);}else pspci_directory[0]=0;}
extern s32 pspci_preopen_table[];extern void pspci_find_preopen_entry(s32*,s32,s32,s32);
s32 pspci_is_preopened(s32 a){s32 p[4];s32 n=pspci_preopen_table[0];p[0]=0;p[1]=0;if(n)pspci_find_preopen_entry(p,a,n,pspci_preopen_table[1]);return p[1]!=0;}
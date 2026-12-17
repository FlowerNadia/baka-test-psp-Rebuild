extern s32 cri_non_ms_error_flag,cri_hook_extension_ptr;extern char cri_hook_extension_buffer[];extern void *cri_ms_file_slots[10];extern char D_08953584[];
void cri_report_error(s32,char*);s32 libc_cstring_length(const char*);s32 libc_strncmp(const char*,const char*,s32);
void cri_set_non_ms_error_flag(s32 a){cri_non_ms_error_flag=a;}
s32 cri_get_non_ms_error_flag(void){return cri_non_ms_error_flag;}
void cri_ms_register_file(void*a){s32 i;for(i=0;i<10;i++){if(!cri_ms_file_slots[i]){cri_ms_file_slots[i]=a;break;}}if(i>=10)cri_report_error(0,D_08953584);}
s32 cri_path_matches_hook_extension(char*a){s32 r;if(cri_hook_extension_ptr){s32 n=libc_cstring_length(a);s32 m=libc_cstring_length(cri_hook_extension_buffer);if(n<m)r=0;else r=libc_strncmp(a+(n-m),cri_hook_extension_buffer,m)==0;}else r=0;return r;}
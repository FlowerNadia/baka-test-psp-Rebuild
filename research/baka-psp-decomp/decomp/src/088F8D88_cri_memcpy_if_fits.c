/* identical to cri_copy_string_if_fits (matched), with its names changed by decompdecomp */
extern s32 sceKernelMemcpy(void*,void*,u32);
extern u32 libc_cstring_length(const char*);
extern s32 libc_strncat(char*,const char*,u32);
extern s32 libc_copy_cstring(char*,const char*);
extern void cri_error_dispatch(s32,s32,s32,s32,s32);
s32 cri_memcpy_if_fits(void*a,u32 n,void*b,u32 z){s32 r=0;if(__builtin_expect(n>=z,1))r=sceKernelMemcpy(a,b,z);return r;}
s32 cri_append_string_if_fits(char*a,u32 n,const char*b,u32 z){s32 r=0;if(__builtin_expect(n>=libc_cstring_length(a)+z,1))r=libc_strncat(a,b,z);return r;}
s32 cri_copy_path_if_fits(char*a,u32 n,const char*b){s32 r=0;if(__builtin_expect(libc_cstring_length(b)<n,1))r=libc_copy_cstring(a,b);return r;}
void cri_report_error_arg(s32 a,s32 b,s32 c){cri_error_dispatch(a,b,c,0,0);}

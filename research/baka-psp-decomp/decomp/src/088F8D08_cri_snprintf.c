extern u32 libc_cstring_length(const char *);
extern s32 libc_strncat(char *,const char *,u32);
extern s32 libc_strcat(char *,const char *);
extern int sceKernelMemcpy(void *,void *,u32);
extern s32 libc_vsnprintf_legacy(char *,u32,const char *,void *);
s32 cri_append_string_if_fits(char *a,u32 n,const char *b,u32 size) { s32 r=0; if(n>=libc_cstring_length(a)+size) r=libc_strncat(a,b,size); return r; }
s32 cri_append_cstring_checked(char *a,u32 n,const char *b) { u32 len=libc_cstring_length(b); s32 r=0; if(n>=len+libc_cstring_length(a)) r=libc_strcat(a,b); return r; }
s32 cri_snprintf(char *a,u32 n,const char *fmt,...) { __builtin_va_list ap; __builtin_va_start(ap,fmt); return libc_vsnprintf_legacy(a,n,fmt,ap); }
int cri_memcpy_if_fits(void *a,u32 n,void *b,u32 size) { int r=0;if(n>=size)r=sceKernelMemcpy(a,b,size);return r;}
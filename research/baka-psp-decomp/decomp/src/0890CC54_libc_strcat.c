extern void *D_08AE9C88;
extern void gu_clear_context_buffers(void*,s32);
void gu_clear(s32 a){gu_clear_context_buffers(D_08AE9C88,a);}
extern s32 libc_strtod(s32,s32);
s32 libc_atof(s32 a){return libc_strtod(a,0);}
s8*libc_strcat(s8*d,const s8*s){s8*r=d;while(*d)d++;while((*d++=*s++)!=0){}return r;}
typedef struct{char*cursor;u32 unused,count;u16 flags,pad;char*base;u32 size;char rest[0x3C];s32 v54;}FmtFile;
extern s32 libc_default_reent;
extern u32 libc_vfprintf_dispatch(FmtFile*,s32,s32);
u32 libc_vsnprintf_legacy(char*a,u32 n,s32 fmt,s32 ap){FmtFile f;u32 r;f.cursor=a;f.flags=0x208;f.base=a;f.count=n;f.size=n;f.v54=libc_default_reent;r=libc_vfprintf_dispatch(&f,fmt,ap);*f.cursor=0;if(n<r)r=-1;return r;}
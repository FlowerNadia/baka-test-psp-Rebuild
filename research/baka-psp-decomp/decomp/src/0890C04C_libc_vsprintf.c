typedef char *va_list;
#define va_start(ap,last) ((ap)=__va_start())
extern char D_7FFFFFFF;
extern s32 D_08AE9C50,libc_default_reent;
extern void libc_vfprintf_dispatch(void*,const char*,void*);
extern s32 libc_cstring_length(char*);
extern void libc_string_read_eof(void);
extern void libc_vfscanf(void*,const char*,void*);
typedef struct { char *ptr; s32 cnt; s32 size; u16 flags; u16 pad; char *base; s32 size2; s32 a[2]; void (*cb)(void); s32 b[3]; s32 zero34; s32 c[4]; s32 zero48; s32 d[3]; s32 tail; } Stream;

void libc_vsprintf(char *a,const char *fmt,void *ap){Stream s; s.flags=0x208;s.ptr=a;s.base=a;s.size=(s32)&D_7FFFFFFF;s.size2=(s32)&D_7FFFFFFF;s.tail=libc_default_reent;libc_vfprintf_dispatch(&s,fmt,ap);*s.ptr=0;}
void libc_sscanf(char *a,const char *fmt,...){Stream s;va_list ap;va_start(ap,fmt);s.ptr=a;s.flags=4;s.base=a;s.cnt=libc_cstring_length(a);s.size2=s.cnt;s.cb=libc_string_read_eof;s.zero34=0;s.zero48=0;s.tail=libc_default_reent;libc_vfscanf(&s,fmt,ap);}
void libc_fprintf(void *s,const char *fmt,...){va_list ap;va_start(ap,fmt);libc_vfprintf_dispatch(s,fmt,ap);}

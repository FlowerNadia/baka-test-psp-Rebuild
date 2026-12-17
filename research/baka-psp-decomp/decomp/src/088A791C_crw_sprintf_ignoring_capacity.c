extern s32 D_0895D3A4,D_0895D3A8;extern char D_0894A8F8[];extern char *D_08ADAD28;
extern s32 libc_vsprintf(char *,const char *,void *),libc_sscanf(char *,const char *,void *);
void ahx_get_synthesis_table_span(s32 *a,s32 *b){if(a)*a=D_0895D3A4;if(b)*b=D_0895D3A8;}
s32 crw_sprintf_ignoring_capacity(char *a,u32 n,const char *fmt,...){__builtin_va_list ap;__builtin_va_start(ap,fmt);return libc_vsprintf(a,fmt,ap);}
s32 crw_scan_string(char *a,const char *fmt,...){__builtin_va_list ap;__builtin_va_start(ap,fmt);return libc_sscanf(a,fmt,ap);}
void crw_set_version_pointer(void){D_08ADAD28=D_0894A8F8;}
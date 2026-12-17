extern u32 libc_cstring_length(const char*);
extern s32 mfci_parse_hex_digits(const char*,const char**,s32);
extern s32 libc_strtoul(const char*,const char**,s32);
extern s32 crw_sprintf_ignoring_capacity(char*,s32,const char*,...);
extern char mfci_error_buffer[],D_0894F7A4[];
extern void (*mfci_error_callback)(s32,char*,s32);extern s32 mfci_error_context;
s32 mfci_parse_memory_spec(const char *s,s32*out){const char*p; s32 result;if(libc_cstring_length(s)>=18){crw_sprintf_ignoring_capacity(mfci_error_buffer,300,D_0894F7A4,s,18);if(mfci_error_callback)mfci_error_callback(mfci_error_context,mfci_error_buffer,0);}p=s;result=mfci_parse_hex_digits(s,&p,16);if(*p)p++;if(out)*out=libc_strtoul(p,&p,16);return result;}
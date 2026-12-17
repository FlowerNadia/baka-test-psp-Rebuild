extern void libc_strcat(s32,s32),libc_strncat(s32,s32,s32),libc_vsprintf(s32,s32,s32);
void crw_strcat_ignoring_capacity(s32 a,s32 unused,s32 c){libc_strcat(a,c);}
void crw_strncat_ignoring_capacity(s32 a,s32 unused,s32 c,s32 d){libc_strncat(a,c,d);}
void crw_vsprintf_ignoring_capacity(s32 a,s32 unused,s32 c,s32 d){libc_vsprintf(a,c,d);}
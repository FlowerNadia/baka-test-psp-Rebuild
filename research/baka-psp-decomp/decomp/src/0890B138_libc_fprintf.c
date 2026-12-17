extern char D_00000010[];
extern void libc_vfprintf_dispatch(void *, const char *, char *);
void libc_fprintf(void *s, const char *fmt, ...) { char frm[0]; char *ap = (frm + (((u32)D_00000010) & 0xFFFF)) + 4; libc_vfprintf_dispatch(s, fmt, ap); }

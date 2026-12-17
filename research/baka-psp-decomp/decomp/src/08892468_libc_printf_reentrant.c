extern char D_00000010[];
typedef struct {
    s32 unk0;
    s32 unk4;
    void *stream;
} Obj;
extern s32 libc_vfprintf_reentrant(void *, void *, const char *, char *);

s32 libc_printf_reentrant(Obj *p, const char *fmt, ...) {
    char frm[0];
    char *ap = (frm + (((u32)D_00000010) & 0xFFFF)) + 4;
    return libc_vfprintf_reentrant(p, p->stream, fmt, ap);
}

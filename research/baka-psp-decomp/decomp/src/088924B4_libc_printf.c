typedef struct FileObj FileObj;
typedef struct {
    u8 pad[0x54];
    FileObj *owner;
} Stream;
struct FileObj {
    s32 unk0, unk4;
    Stream *stream;
};
extern FileObj *libc_default_reent;
extern char D_00000010[];
extern s32 libc_vfprintf_dispatch(Stream *, const char *, char *);

s32 libc_printf(const char *fmt, ...) {
    char frm[0];
    char *ap = frm + (((u32)D_00000010) & 0xFFFF);
    libc_default_reent->stream->owner = libc_default_reent;
    return libc_vfprintf_dispatch(libc_default_reent->stream, fmt, ap);
}

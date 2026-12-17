extern s32 sceIoOpen(const char*, s32, s32);

s32 psp_open_posix_flags(const char *path, s32 flags, ...) {
    __builtin_va_list ap;
    s32 f = 0;
    __builtin_va_start(ap, flags);
    switch ((u32)flags & 3) {
        case 0: f = 1; break;
        case 1: f = 2; break;
        case 2: f = 3; break;
    }
    if (flags & 0x0008) f |= 0x0100;
    if (flags & 0x0200) f |= 0x0200;
    if (flags & 0x0400) f |= 0x0400;
    if (flags & 0x0800) f |= 0x0800;
    if (flags & 0x4000) f |= 0x0004;
    return sceIoOpen(path, f, 0644);
}
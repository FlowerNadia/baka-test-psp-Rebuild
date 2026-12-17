extern s32 pspci_matches_ms_hook(char *, s32);
extern s32 libc_cstring_length(char *);
extern s32 sceIoOpen(char *, s32, s32);
extern s32 (*pspci_ms_open_hook)(s32, char *);
extern s32 (*pspci_suffix_open_hook)(s32, char *, s32, s32);
extern char pspci_hook_extension[];

static inline s32 split_mask(s32 t) {
    if (t < 0) {
        s32 a = t | 256;
        return a & 255;
    } else {
        s32 b = t ^ 256;
        return b & 255;
    }
}
static inline s8 diffchar(s32 z, s32 c) {
    s32 t = c - 97;
    if ((u32)split_mask(t) < 26U) return z - c + 32;
    return z - c;
}
static inline s32 suffix(char *path, char *ext, s32 off) {
    char *b = ext;
    char *a = path + off;
    char z, c, d;
loop:
    z = *b++;
    if (!z) return 1;
    c = *a++;
    d = diffchar(z, c);
    if (!d) goto loop;
    return 0;
}

s32 pspci_open_with_hooks(char *path, s32 flags, s32 mode, s32 a3) {
    s32 x = pspci_matches_ms_hook(path, a3);
    s32 len = libc_cstring_length(path);
    char *ext = pspci_hook_extension;
    s32 y;
    s32 fd;
    if (pspci_suffix_open_hook && ext[0] == '.') {
        y = suffix(path, ext, len - libc_cstring_length(ext));
    } else {
        y = 0;
    }
    if ((x == 1) | (y == 1)) flags |= 0x40000000;
    fd = sceIoOpen(path, flags, mode);
    if (fd < 0) return fd;
    if (x == 1) {
        if (!pspci_ms_open_hook(fd, path)) return -1;
    }
    if (y == 1) {
        if (!pspci_suffix_open_hook(fd, path, 0, 0)) return -1;
    }
    return fd;
}

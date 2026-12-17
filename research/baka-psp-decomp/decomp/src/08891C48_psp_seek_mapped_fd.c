extern s32 sceKernelStdin(void), sceKernelStdout(void), sceKernelStderr(void);
extern s64 sceIoLseek(s32, s64, s32);

static inline s32 fdmap(s32 fd) {
    switch (fd) {
        case 0: return sceKernelStdin();
        case 1: return sceKernelStdout();
        case 2: return sceKernelStderr();
        default: return fd;
    }
}

static inline s32 whmap(s32 w) {
    switch (w) {
        case 0: return 0;
        case 1: return 1;
        case 2: return 2;
        default: return w;
    }
}

s32 psp_seek_mapped_fd(s32 fd, s32 offset, s32 whence) {
    fd = fdmap(fd);
    if (fd < 0) {
        return -9;
    }
    whence = whmap(whence);
    return sceIoLseek(fdmap(fd), (s64)offset, whence);
}
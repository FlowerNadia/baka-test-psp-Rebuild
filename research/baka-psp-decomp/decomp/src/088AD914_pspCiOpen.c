typedef struct CiHandle {
    s8 used, cache, a, b;
    s32 pad;
    s64 size;
    s32 blocks, x14, x18, x1c, x20, x24, tag, x2c;
    s64 pos;
    s32 fd, x3c;
    char name[64];
} CiHandle;

extern CiHandle pspci_file_pool[];
extern char pspci_resolved_path[], D_0894BC14[], D_0894BC3C[], D_0894BC60[], D_0894BC84[], D_0894BCA4[], D_0894BCD4[], D_0894BCF8[];
extern s32 D_0895E368, D_0895E36C, pspci_error_context;
extern void (*pspci_error_callback)(s32, char *, s32);
extern void pspci_lookup_preopened(char *, s32 *);
extern s32 pspci_build_path(char *, char *);
extern s32 pspci_classify_device(char *);
extern s32 pspci_open_with_umd_retry(char *, s32, s32, s32);
extern s32 libc_cstring_length(char *);
extern s64 pspci_seek_and_wait(CiHandle *, s64, s32);
extern void adx_log_mode_zero(char *, char *);
extern void libc_copy_bytes(void *, void *, s32);
extern void memset(void *, s32, s32);

CiHandle *pspCiOpen(char *name, s32 unused, s32 rw) {
    CiHandle *p;
    s32 i;
    struct { s32 fd, size; } info;
    s64 n;
    s64 *size;

    if (!name) {
        if (pspci_error_callback) pspci_error_callback(pspci_error_context, D_0894BCF8, 0);
        return 0;
    }
    if (rw) {
        if (pspci_error_callback) pspci_error_callback(pspci_error_context, D_0894BCD4, 0);
        return 0;
    }
    p = 0;
    for (i = 0; i < 40; i++) {
        if (!pspci_file_pool[i].used) {
            p = &pspci_file_pool[i];
        }
    }
    if (!p) {
        if (pspci_error_callback) pspci_error_callback(pspci_error_context, D_0894BCA4, 0);
        return 0;
    }
    pspci_lookup_preopened(name, (s32 *)&info);
    if (!info.size) {
        if (!pspci_build_path(name, pspci_resolved_path)) {
            if (pspci_error_callback) pspci_error_callback(pspci_error_context, D_0894BC84, 0);
            return 0;
        }
        adx_log_mode_zero(D_0894BC14, pspci_resolved_path);
        p->tag = pspci_classify_device(pspci_resolved_path);
        p->fd = pspci_open_with_umd_retry(pspci_resolved_path, D_0895E36C, D_0895E368, p->tag);
        if (p->fd < 0) {
            if (pspci_error_callback) pspci_error_callback(pspci_error_context, D_0894BC60, 0);
            memset(p, 0, 128);
            return 0;
        }
        size = &p->size;
        n = pspci_seek_and_wait(p, 0, 0);
        if (n >= 0) {
            n = pspci_seek_and_wait(p, 0, 2);
            if (pspci_seek_and_wait(p, 0, 0) < 0) n = -1;
        }
        *size = n;
        if (p->size < 0) {
            if (pspci_error_callback) pspci_error_callback(pspci_error_context, D_0894BC3C, 0);
            memset(p, 0, 128);
            return 0;
        }
        p->cache = 0;
    } else {
        pspci_build_path(name, pspci_resolved_path);
        p->tag = pspci_classify_device(pspci_resolved_path);
        p->cache = 1;
        {
            s64 cachedSize = info.size;
            p->fd = info.fd;
            p->size = cachedSize;
        }
    }
    libc_copy_bytes(p->name, name, libc_cstring_length(name) + 1);
    p->used = 1;
    p->blocks = (p->size + 2047) / 2048;
    p->pos = 0;
    p->x14 = 0;
    p->x18 = 0;
    p->x1c = 0;
    p->x20 = 0;
    p->a = 0;
    p->b = 0;
    p->x3c = 0;
    return p;
}
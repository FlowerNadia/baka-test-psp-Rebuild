extern char pspci_device_prefix[], D_0894BD90[];
extern u32 libc_cstring_length(const char *);
extern char *libc_copy_bytes(char *, const char *, u32);

static inline char *copy_string(char *d, const char *s) {
    u32 n = libc_cstring_length(s) + 1;
    libc_copy_bytes(d, s, n);
    return d;
}

void pspci_set_device_prefix(char *p) {
    if (!p) {
        __builtin_memcpy(pspci_device_prefix, D_0894BD90, 7);
    } else {
        copy_string(pspci_device_prefix, p);
    }
}

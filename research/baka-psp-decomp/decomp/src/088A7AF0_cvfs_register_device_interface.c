typedef struct { s32 value; char name[12]; } Entry;
extern Entry D_08ADAE7C[32];
extern void ascii_uppercase_inplace(char *);
extern s32 cvfs_find_device(const char *);
extern s32 libc_cstring_length(const char *);
extern void *libc_copy_bytes(void *, const void *, s32);

s32 cvfs_register_device_interface(char *name, s32 (*cb)(void)) {
    s32 i = 0;
    s32 v;
    char *dest;
    ascii_uppercase_inplace(name);
    v = cb();
    if (cvfs_find_device(name) != 0) {
        return v;
    }
    for (; i < 32; i++) {
        if (D_08ADAE7C[i].name[0] == 0) {
            break;
        }
    }
    if (i == 32) {
        return 0;
    }
    D_08ADAE7C[i].value = v;
    dest = D_08ADAE7C[i].name;
    libc_copy_bytes(dest, name, libc_cstring_length(name) + 1);
    return v;
}
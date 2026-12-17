typedef struct Device {
    u8 pad[0x3C];
    s32 (*change)(char *);
} Device;

extern void cvfs_split_device_path(char *, char *, const char *);
extern void cvfs_copy_default_device(char *);
extern void cvfs_prepend_device_if_needed(char *, char *);
extern Device *cvfs_find_device(char *);
extern void crw_strcpy_ignoring_capacity(char *, s32, const char *);
extern void (*D_08ADAD2C)(s32, const char *, s32);
extern s32 D_08ADAD30;
extern char D_0894ABA8[], D_0894ABC4[], D_0894ABE8[];

static inline Device *lookup(char *dev, char *file, const char *name) {
    Device *p;
    cvfs_prepend_device_if_needed(dev, file);
    p = cvfs_find_device(dev);
    if (!p) {
        cvfs_copy_default_device(dev);
        p = cvfs_find_device(dev);
        if (!p) {
            return 0;
        }
        crw_strcpy_ignoring_capacity(file, 0x129, name);
    }
    return p;
}

s32 cvfs_change_dir(const char *name) {
    char buffers[2][0x130];
    char *dev;
    char *file;
    Device *q;

    if (__builtin_expect(!name || (file = buffers[1], cvfs_split_device_path(buffers[0], file, name), !file[0]), 0)) {
        if (D_08ADAD2C) {
            D_08ADAD2C(D_08ADAD30, D_0894ABE8, 0);
        }
        return -1;
    }
    dev = buffers[0];
    if (!dev[0]) {
        cvfs_copy_default_device(dev);
        if (!dev[0]) {
            q = 0;
            goto missing;
        }
    }
    q = lookup(dev, file, name);
    if (!q) {
missing:
        if (D_08ADAD2C) {
            D_08ADAD2C(D_08ADAD30, D_0894ABC4, 0);
        }
    }
    if (q->change) {
        return q->change(file);
    }
    if (D_08ADAD2C) {
        D_08ADAD2C(D_08ADAD30, D_0894ABA8, 0);
    }
    return -1;
}

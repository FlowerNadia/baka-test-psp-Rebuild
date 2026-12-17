extern void (*D_08ADAD2C)(s32, const char *, s32);
extern s32 D_08ADAD30;
extern char D_0894B380[], D_0894B3A4[];

typedef s32 (*Fn)();
typedef struct { Fn f[26]; } Vt;
typedef struct { Vt *vt; s32 handle; } File;

s32 cvfs_get_max_byte_rate(File *p) {
    s32 r;
    if (p == NULL) {
        if (D_08ADAD2C != NULL) {
            D_08ADAD2C(D_08ADAD30, D_0894B3A4, 0);
        }
        return 0;
    }
    if (p->vt->f[19] != NULL) {
        r = p->vt->f[19](p->handle);
    } else {
        if (D_08ADAD2C != NULL) {
            D_08ADAD2C(D_08ADAD30, D_0894B380, 0);
        }
        r = 0;
    }
    return r;
}

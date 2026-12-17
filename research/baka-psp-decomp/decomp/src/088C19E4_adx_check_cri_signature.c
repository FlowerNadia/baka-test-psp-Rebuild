extern char D_0894DE9C[];
extern s32 libc_memcmp(void *, void *, s32);

s32 adx_check_cri_signature(u8 *p, s32 n, s16 *out) {
    s32 len, total, offset;

    if (n < 16) {
        return 0;
    }
    if (((p[0] << 8) | p[1]) != 0x8000) {
        return 0;
    }
    len = (p[2] << 8) | p[3];
    total = len + 4;
    offset = len - 2;
    if (n < 0x8000) {
        return 0;
    }
    if (libc_memcmp(p + offset, D_0894DE9C, 6) != 0) {
        return 0;
    }
    if (out != NULL) {
        *out = total;
    }
    return 1;
}

typedef struct {
    s32 x;
    u8 *data;
} Entry;

extern Entry pspm_buffer_slots[];

void pspm_assign_buffer_slots(s32 n, u8 *p, s32 size) {
    s32 i, r;
    u8 **q;
    Entry *base;
    if ((n <= 0) | (p == 0)) return;
    if (size <= 0) return;
    i = 0;
    if (n <= 0) return;
    base = pspm_buffer_slots;
    q = (u8 **)((u8 *)base + 4);
    r = n & 3;
    if (__builtin_expect(n >= 2, 0)) {
        if (r == 0) goto body;
        if (r < 2) goto scalar;
        if (r < 3) goto rem2;
        *q = p;
        q = (u8 **)((u8 *)base + 12);
        p += 0x400;
        i = 1;
    rem2:
        *q = p;
        i++;
        p += 0x400;
        q = (u8 **)((u8 *)q + 8);
    }
scalar:
    i++;
    *q = p;
    p += 0x400;
    q = (u8 **)((u8 *)q + 8);
    if (i >= n) return;
body:
    *q = p;
    q = (u8 **)((u8 *)q + 8);
    *q = p + 0x400;
    q = (u8 **)((u8 *)q + 8);
    *q = p + 0x800;
    q = (u8 **)((u8 *)q + 8);
    *q = p + 0xC00;
    q = (u8 **)((u8 *)q + 8);
    p += 0x1000;
    i += 4;
    if (i < n) goto body;
}
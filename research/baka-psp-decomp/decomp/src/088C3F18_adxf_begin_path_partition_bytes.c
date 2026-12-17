extern void adxf_enter(void);
extern void adxf_leave(void);
extern char D_08B23AC7[];
extern s32 adxf_begin_partition_load(s32, s32, s32, s32, s32, s32, s32, s32, u32, s32, s32);
typedef union { u64 q; struct { s32 a, b; } w; } Pair;

s32 adxf_begin_path_partition_bytes(u64 ab, s32 c, s32 d) {
    Pair pair;
    s32 a, b, r;
    u32 buf;
    pair.q = ab;
    a = pair.w.a;
    b = pair.w.b;
    adxf_enter();
    buf = (u32)D_08B23AC7;
    buf &= ~31U;
    r = adxf_begin_partition_load(a, 0, 0, b, c, 0, 0xFFFFF, d, buf, 0x800, 1);
    adxf_leave();
    return r;
}

extern s32 adxf_begin_partition_load(s32, s32, s32, s32, s32, s32, s32, s32, u32, s32, s32);
extern void adxf_enter(void), adxf_leave(void);
extern u8 D_08B23AC7[];
typedef union { u64 q; struct { s32 a, b; } w; } Pair;

s32 adxf_begin_nested_partition(u64 ab, s32 c, s32 d) {
    Pair pair;
    s32 a, b, orig_d, r;u32 buf;
    pair.q = ab;
    a = pair.w.a;
    b = pair.w.b;
    orig_d = d;
    adxf_enter();
    buf = (u32)D_08B23AC7;
    buf &= ~31U;
    r = adxf_begin_partition_load(a, b, c, 0, 0, 0, 0xFFFFF, orig_d, buf, 0x800, 0);
    adxf_leave();
    return r;
}

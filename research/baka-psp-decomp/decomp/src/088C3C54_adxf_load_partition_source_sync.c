extern void adxf_enter(void), adxf_leave(void), adx_exec_server_group_5(void);
extern s32 adxf_poll_partition_load_internal(s32);
extern s32 adxf_begin_partition_load(s32, s32, s32, s32, s32, s32, s32, s32, u32, s32, s32);
extern u8 D_08B23AC7[];

s32 adxf_load_partition_source_sync(s32 a, s32 b, s32 c, s32 d) {
    s32 result, i, state, ret;
    u32 buf;
    adxf_enter();
    buf = (u32)D_08B23AC7;
    buf &= ~31u;
    result = adxf_begin_partition_load(a, 0, 0, b, c, 0, 0xFFFFF, d, buf, 0x800, 0);
    if (result >= 0) {
        for (;;) {
            state = adxf_poll_partition_load_internal(a);
            if (state == 3) {
                ret = 0;
                break;
            }
            if (state == 4) {
                ret = -1;
                break;
            }
            adx_exec_server_group_5();
            { s32 n=49999+((a<<1)&1); i=n+1; do { i-=25; } while(i!=0); }
        }
        result = ret;
    }
    adxf_leave();
    return result;
}

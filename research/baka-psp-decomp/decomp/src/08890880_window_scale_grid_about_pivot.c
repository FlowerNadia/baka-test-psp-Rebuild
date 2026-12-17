/* m2c draft; pspsnc-1.2.7503 -O2 -G0. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void window_scale_grid_about_pivot(void *arg0, s32 arg1) {
    s16 temp_6;
    s16 temp_7;
    s32 temp_4;
    s32 temp_lo;
    s32 var_5;
    void *var_8;
    void *var_9;

    var_9 = M2C_FIELD(arg0, void **, 0x20);
    var_8 = M2C_FIELD(arg0, void **, 0x24);
    temp_7 = M2C_FIELD(arg0, s16 *, 0x1C);
    temp_6 = M2C_FIELD(arg0, s16 *, 0x1E);
    var_5 = 0;
    temp_4 = arg1 + 0x20;
    do {
        var_5 += 1;
        M2C_FIELD(var_8, s16 *, 0) = (s16) (((s32) ((s16) (M2C_FIELD(var_9, s16 *, 0) - temp_7) << 5) / temp_4) + temp_7);
        temp_lo = (s32) ((s16) (M2C_FIELD(var_9, s16 *, 2) - temp_6) << 5) / temp_4;
        var_9 += 4;
        M2C_FIELD(var_8, s16 *, 2) = (s16) (temp_lo + temp_6);
        var_8 += 4;
    } while (var_5 < 0x10);
}

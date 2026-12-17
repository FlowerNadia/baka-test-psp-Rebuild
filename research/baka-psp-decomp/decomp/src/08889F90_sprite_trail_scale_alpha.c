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

void sprite_trail_scale_alpha(s16 arg0, s16 arg1, s32 *arg2) {
    u32 var_4;

    var_4 = (u32) (arg0 * *arg2) / (u32) arg1;
    if ((s32) var_4 >= 0x100) {
        var_4 = 0xFF;
    }
    if ((s32) var_4 < 0) {
        var_4 = 0;
    }
    *arg2 = var_4 << 0x18;
}

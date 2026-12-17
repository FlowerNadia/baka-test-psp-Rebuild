/* identical to pspm_reset_error_state (matched), with its names changed by decompdecomp */
/* m2c draft; psp-gcc-1.7.1 -O3 -G0. */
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

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern s32 D_08AE5AB8;
extern s32 D_08AE5ABC;
extern M2C_UNK D_08B23130;

void adx_error_finish(void) {
    memset(&D_08B23130, 0, 0x100);
    D_08AE5AB8 = 0;
    D_08AE5ABC = 0;
}

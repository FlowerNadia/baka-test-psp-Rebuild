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

void toggle_state_reset_if_active(void *arg0) {
    s16 var_5;

    if ((arg0 != NULL) && (M2C_FIELD(arg0, u8 *, 0) != 0)) {
        M2C_FIELD(arg0, u8 *, 0) = 0U;
        M2C_FIELD(arg0, s16 *, 8) = 0;
        var_5 = 0;
        if (M2C_FIELD(arg0, s8 *, 2) != 0) {
            var_5 = M2C_FIELD(arg0, s16 *, 6);
        }
        M2C_FIELD(arg0, s16 *, 4) = var_5;
    }
}

/* m2c draft; psp-gcc-1.7.1 -O2 -G0. */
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

void handle_manager_get_stats(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    if (arg1 != NULL) {
        *arg1 = M2C_FIELD(arg0, s32 *, 8);
    }
    if (arg2 != NULL) {
        *arg2 = M2C_FIELD(arg0, s32 *, 0xC);
    }
    if (arg3 != NULL) {
        *arg3 = M2C_FIELD(arg0, s32 *, 4);
    }
}

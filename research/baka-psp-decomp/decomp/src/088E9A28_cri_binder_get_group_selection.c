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

extern s32 D_08AE6E40;
extern s32 D_08AE6E44;
extern s32 D_08AE6E48;

s32 cri_binder_get_group_selection(s32 *arg0, s32 *arg1, s32 *arg2) {
    if (arg0 != NULL) {
        *arg0 = 0;
        *arg0 = D_08AE6E40;
    }
    if (arg1 != NULL) {
        *arg1 = D_08AE6E44;
    }
    if (arg2 != NULL) {
        *arg2 = D_08AE6E48;
    }
    return 0;
}

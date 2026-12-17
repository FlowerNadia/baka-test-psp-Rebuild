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

extern s32 cri_binder_id_capacity;
extern s32 D_08AE6E18;
extern s32 D_08AE6E1C;

void cri_binder_set_handle_limit(s32 arg0) {
    D_08AE6E1C = cri_binder_id_capacity - arg0;
    D_08AE6E18 = arg0;
}

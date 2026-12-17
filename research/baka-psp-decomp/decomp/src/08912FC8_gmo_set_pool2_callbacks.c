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

extern M2C_UNK *D_08963040;
extern M2C_UNK *D_0896304C;
extern M2C_UNK gmo_pool2_null_alloc;
extern M2C_UNK gmo_pool2_noop_free;

void gmo_set_pool2_callbacks(M2C_UNK *arg0, M2C_UNK *arg1) {
    M2C_UNK *var_4;
    M2C_UNK *var_5;

    var_4 = arg0;
    var_5 = arg1;
    if (var_4 == NULL) {
        var_4 = &gmo_pool2_null_alloc;
    }
    if (var_5 == NULL) {
        var_5 = &gmo_pool2_noop_free;
    }
    D_08963040 = var_4;
    D_0896304C = var_5;
}

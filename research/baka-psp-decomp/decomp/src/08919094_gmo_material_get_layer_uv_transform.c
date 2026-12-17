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

s32 gmo_material_get_layer_uv_transform(void *arg0, s32 arg1) {
    s32 temp_5;
    s32 var_2;
    s32 var_6;
    void *temp_3;

    temp_5 = arg1 & 0xFFF;
    var_2 = 0;
    if (arg0 != NULL) {
        var_6 = 0;
        if (temp_5 < M2C_FIELD(arg0, s32 *, 0x3C)) {
            temp_3 = M2C_FIELD(((temp_5 * 4) + arg0), void **, 0x1C);
            if (temp_3 != NULL) {
                var_6 = (M2C_FIELD(temp_3, s32 *, 8) & 1) ? (temp_3 + 0x40) : 0;
            }
        }
        var_2 = var_6;
    }
    return var_2;
}

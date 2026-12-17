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

M2C_UNK *cri_job_list_pop_highest_priority(M2C_UNK *arg0) {
    M2C_UNK *temp_2;
    M2C_UNK *temp_5;
    M2C_UNK *var_3;
    M2C_UNK *var_6;
    M2C_UNK *var_7;
    M2C_UNK *var_8;

    temp_2 = M2C_FIELD(arg0, M2C_UNK **, 0);
    var_3 = NULL;
    if (temp_2 != NULL) {
        var_7 = temp_2;
        var_8 = arg0;
        var_6 = var_7;
        if (*temp_2 != NULL) {
            do {
                temp_5 = *var_6;
                if (M2C_FIELD(var_7, s32 *, 4) < M2C_FIELD(temp_5, s32 *, 4)) {
                    var_7 = temp_5;
                    var_8 = var_6;
                }
                var_6 = temp_5;
            } while (M2C_FIELD(temp_5, M2C_UNK **, 0) != NULL);
        }
        var_3 = var_7;
        *var_8 = *var_7;
        *var_7 = NULL;
        M2C_FIELD(arg0, s32 *, 4) = 0;
    }
    return var_3;
}

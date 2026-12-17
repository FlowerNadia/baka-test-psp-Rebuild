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

extern void *D_08AE6E0C;

void cri_binder_set_queued_tags(s32 arg0) {
    void *var_2;

    var_2 = *M2C_FIELD(D_08AE6E0C, void ***, 0x3C);
    if (var_2 != NULL) {
        do {
            M2C_FIELD(var_2, s32 *, 0x30) = arg0;
            var_2 = M2C_FIELD(var_2, void **, 4);
        } while (var_2 != NULL);
    }
}

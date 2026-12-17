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

M2C_UNK vfpu_matrix4_identity();                            /* extern */

void matrix4_set_translation(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    vfpu_matrix4_identity();
    M2C_FIELD(arg0, f32 *, 0x30) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x34) = fparg1;
    M2C_FIELD(arg0, f32 *, 0x38) = fparg2;
}

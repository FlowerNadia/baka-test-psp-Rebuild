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

extern M2C_UNK noise_texture_ops;
extern M2C_UNK D_08957940;

void scenario_release_noise_overlay(void) {
    M2C_FIELD(&noise_texture_ops, M2C_UNK (**)(M2C_UNK *, M2C_UNK), 8)(&D_08957940, M2C_FIELD(&noise_texture_ops, M2C_UNK (**)(M2C_UNK *, M2C_UNK), 8));
}

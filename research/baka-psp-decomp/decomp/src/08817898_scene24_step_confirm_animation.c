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

s32 blc_entry_has_anim_result(u8);                              /* extern */
M2C_UNK blc_build_character_frame(u8, u8, M2C_UNK);             /* extern */
extern M2C_UNK D_0896ABF0;

void scene24_step_confirm_animation(void) {
    blc_build_character_frame(M2C_FIELD(&D_0896ABF0, u8 *, 7), M2C_FIELD(&D_0896ABF0, u8 *, 6), 1);
    if (blc_entry_has_anim_result(M2C_FIELD(&D_0896ABF0, u8 *, 7)) != 0) {
        M2C_FIELD(&D_0896ABF0, s8 *, 0) = 7;
    }
}

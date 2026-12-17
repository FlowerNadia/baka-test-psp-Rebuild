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

extern M2C_UNK board_scene_state;

void board_scale_position(s16 *arg0, s16 *arg1) {
    f32 temp_f12;
    f32 temp_f16;

    temp_f12 = (f32) *arg0;
    *arg0 = (s16) (s32) (temp_f12 - (temp_f12 * (1.0f - M2C_FIELD(&board_scene_state, f32 *, 0x40))));
    temp_f16 = (f32) *arg1;
    *arg1 = (s16) (s32) (temp_f16 - (temp_f16 * (1.0f - M2C_FIELD(&board_scene_state, f32 *, 0x40))));
}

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

M2C_UNK asset_reset_load_steps(M2C_UNK *);                   /* extern */
extern M2C_UNK dialogue_script_state;

void dialogue_scene_enter_reset(void) {
    M2C_FIELD(&dialogue_script_state, s16 *, 0xC5E) = 0;
    asset_reset_load_steps(&dialogue_script_state);
}

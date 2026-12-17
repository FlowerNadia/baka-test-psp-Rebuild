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

M2C_UNK slot_set_draw_alpha(M2C_UNK, s16);                /* extern */
M2C_UNK slot_draw_crossfade_at(M2C_UNK, s16, s16, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK dialogue_script_state;

void dialogue_draw_slot0_crossfade(void) {
    if (M2C_FIELD(&dialogue_script_state, s16 *, 0x2B0) != 0) {
        slot_set_draw_alpha(0, M2C_FIELD(&dialogue_script_state, s16 *, 0x2B0));
        slot_draw_crossfade_at(0, (s16) (M2C_FIELD(&dialogue_script_state, s16 *, 0x228) + 0xE), (s16) (M2C_FIELD(&dialogue_script_state, s16 *, 0x22A) + 0xA0), 0, 0);
    }
}

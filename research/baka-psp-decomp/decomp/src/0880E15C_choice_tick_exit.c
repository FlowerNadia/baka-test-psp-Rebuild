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

s32 choice_step_selected_animation();                                /* extern */
extern M2C_UNK dialogue_script_state;

void choice_tick_exit(void) {
    if (choice_step_selected_animation() != 0) {
        M2C_FIELD(&dialogue_script_state, s8 *, 0xF4) = 4;
    }
}

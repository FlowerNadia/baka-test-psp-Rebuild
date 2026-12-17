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

M2C_UNK board_cpu_prediction_reset(s32);                         /* extern */
M2C_UNK board_player_reset(s32);                         /* extern */

s32 board_cpu_prediction_wrapper_construct(s32 arg0) {
    board_player_reset(arg0 + 0x10);
    board_cpu_prediction_reset(arg0 + 0xC);
    return arg0;
}

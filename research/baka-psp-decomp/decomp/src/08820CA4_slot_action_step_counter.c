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

extern M2C_UNK D_0893C00C;
extern M2C_UNK D_08958968;

s32 slot_action_step_counter(s32 arg0, s32 arg1) {
    s32 temp_5;

    temp_5 = arg0 & 0xFF;
    if (temp_5 >= 9) {
        return 1;
    }
    return M2C_FIELD(&D_0893C00C, s32 (**)(s32, s32, s32, M2C_UNK), 0x34)(*(s32*)((temp_5 * 4) + (u32)&D_08958968), arg1, arg1, M2C_FIELD(&D_0893C00C, s32 (**)(s32, s32, s32, M2C_UNK), 0x34));
}

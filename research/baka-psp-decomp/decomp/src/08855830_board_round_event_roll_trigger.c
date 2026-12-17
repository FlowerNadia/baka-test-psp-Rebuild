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

s32 board_round_event_roll_trigger(void *arg0) {
    M2C_FIELD(&D_0893C00C, M2C_UNK (**)(s32, M2C_UNK), 0x14)(M2C_FIELD(&D_0893C00C, s32 (**)(M2C_UNK), 0x50)(M2C_FIELD(&D_0893C00C, s32 (**)(M2C_UNK), 0x50)), M2C_FIELD(&D_0893C00C, M2C_UNK (**)(s32, M2C_UNK), 0x14));
    return (u8) M2C_FIELD(arg0, u8 *, 0x2BE) >= M2C_FIELD(&D_0893C00C, u32 (**)(M2C_UNK, M2C_UNK), 0x18)(0x65, M2C_FIELD(&D_0893C00C, u32 (**)(M2C_UNK, M2C_UNK), 0x18));
}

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

extern u16 D_08931090[];
extern M2C_UNK game_runtime_flags;

u8 scenario_local_flag_in_range(s32 arg0) {
    if ((arg0 & 0xFFFF) < (s32) M2C_FIELD(((M2C_FIELD(&game_runtime_flags, u16 *, 4) * 0xC) + (u32)D_08931090), u16 *, 2)) {
        return 1;
    }
    return 0;
}

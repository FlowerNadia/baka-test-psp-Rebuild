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

s32 extras_track_row_offset(s32, s32, M2C_UNK *);             /* extern */
extern M2C_UNK extras_menu_state;

s32 extras_track_row_index(s32 arg0, s32 arg1) {
    u8 temp_16;

    temp_16 = M2C_FIELD(&extras_menu_state, u8 *, 0x17C);
    return (temp_16 + extras_track_row_offset(arg0 & 0xFF, arg1 & 0xFF, &extras_menu_state)) & 0xFFFF;
}

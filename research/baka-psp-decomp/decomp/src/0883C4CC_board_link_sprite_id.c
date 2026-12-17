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

s32 board_tile_group(s32);                             /* extern */

s32 board_link_sprite_id(u8 arg0, u8 arg1) {
    s32 temp_16;
    s32 temp_2;

    temp_16 = board_tile_group(arg0);
    temp_2 = board_tile_group(arg1);
    if (temp_16 != temp_2) {
        if ((temp_2 == 0) || (temp_16 == 0)) {
            return 0x14C;
        }
        return temp_2 + 0x14C;
    }
    return temp_16 + 0x14C;
}

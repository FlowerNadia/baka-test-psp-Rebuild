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

M2C_UNK text_block_reset(s32);                         /* extern */
M2C_UNK text_block_init(s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK text_block_append_string(s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK text_block_build_texture(s32);                         /* extern */

void card_build_target_tile_prompt(s32 arg0) {
    s32 temp_16;

    temp_16 = arg0 + 0x14;
    text_block_reset(temp_16);
    text_block_init(temp_16, 0, 0xE, 0, 0, 0x3E);
    text_block_append_string(temp_16, 0, 0x3D, 0x9C, 0x10);
    text_block_build_texture(temp_16);
}

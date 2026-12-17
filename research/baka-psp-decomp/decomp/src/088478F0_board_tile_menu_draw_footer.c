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

M2C_UNK sprite_set_active_resource(M2C_UNK);                     /* extern */
M2C_UNK sprite_draw_id_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK sprite_draw_horizontal_strip_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK texture_bind_with_offsets(s32, M2C_UNK, M2C_UNK);       /* extern */
extern M2C_UNK sprite_resource_table;

void board_tile_menu_draw_footer(void) {
    sprite_set_active_resource(0x37);
    texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x370) + 0xC, 0, 0);
    sprite_draw_horizontal_strip_at(0x73, 0xEA, 0xFD, 0x80, 0xFFFF, -1);
    sprite_draw_id_at(0x20, 0xFC, 0xFC, 0xFFFF, -1);
    sprite_draw_id_at(0x52, 0x11E, 0x100, 0xFFFF, -1);
}

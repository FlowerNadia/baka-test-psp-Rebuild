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
M2C_UNK texture_bind_direct(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK sprite_dialog_draw_pieces_16_36_37(M2C_UNK, M2C_UNK, s32);       /* extern */
extern M2C_UNK sprite_resource_table;

void sprite_dialog_draw_16_36_37_at_120_131(s32 arg0) {
    sprite_set_active_resource(4);
    texture_bind_direct(M2C_FIELD(&sprite_resource_table, s32 *, 0x40) + 0xC, 0, 0);
    sprite_dialog_draw_pieces_16_36_37(0x78, 0x83, arg0);
}

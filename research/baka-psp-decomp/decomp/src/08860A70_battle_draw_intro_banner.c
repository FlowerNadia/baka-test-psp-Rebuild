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
M2C_UNK sprite_draw_id_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK texture_bind_direct(s32, M2C_UNK, M2C_UNK);       /* extern */
extern M2C_UNK sprite_resource_table;
extern M2C_UNK D_08B0FEF8;
extern M2C_UNK D_FFFFFF;

void battle_draw_intro_banner(void) {
    s32 temp_9;

    if (M2C_FIELD(&D_08B0FEF8, s16 *, 0x1E) != 0) {
        sprite_set_active_resource(0x42);
        texture_bind_direct(M2C_FIELD(&sprite_resource_table, s32 *, 0x420) + 0xC, 0, 0);
        temp_9 = (((s32) (M2C_FIELD(&D_08B0FEF8, s16 *, 0x1E) * M2C_FIELD(&D_08B0FEF8, s16 *, 8)) / 255) & 0xFFFF) << 0x18;
        sprite_draw_id_at(0x186, 0xA6, 0x28, 0xFFFF, temp_9 | (s32) &D_FFFFFF, temp_9);
    }
}

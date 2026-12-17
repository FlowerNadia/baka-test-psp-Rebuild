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
M2C_UNK texture_bind_with_offsets(s32, M2C_UNK, M2C_UNK);       /* extern */
extern M2C_UNK sprite_resource_table;
extern M2C_UNK title_scene_state;
extern M2C_UNK D_FFFFFF;

void title_draw_variant(void) {
    s32 temp_9;

    if (M2C_FIELD(&title_scene_state, s16 *, 0xAC) != 0) {
        sprite_set_active_resource(0x13);
        texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x130) + 0xC, 1, 1);
        temp_9 = ((s32) (M2C_FIELD(&title_scene_state, s16 *, 0xAC) * 0xFF) / 78) << 0x18;
        sprite_draw_id_at(0x20, 0, 8, 0xFFFF, temp_9 | (s32) &D_FFFFFF, temp_9);
    }
}

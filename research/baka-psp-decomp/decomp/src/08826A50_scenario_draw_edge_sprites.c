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

M2C_UNK sprite_draw_id_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK render_set_vertex_depth(s32);                         /* extern */
s32 screenshot_get_prompt_visible();                                /* extern */
s32 screenshot_get_overlay_visible(M2C_UNK *);                       /* extern */
M2C_UNK sprite_bind_resource_00(M2C_UNK);                     /* extern */
extern M2C_UNK D_FFFFFF;

void scenario_draw_edge_sprites(s32 arg0, s32 arg1) {
    s32 temp_17;

    temp_17 = (arg0 << 0x18) | (s32) &D_FFFFFF;
    if (screenshot_get_overlay_visible(&D_FFFFFF) != 0) {
        render_set_vertex_depth(arg1 & 0xFFFF);
        sprite_bind_resource_00(0);
        sprite_draw_id_at(0x1C, 0, 0xFC, 0xFFFF, temp_17);
        sprite_draw_id_at(0x1D, 0x100, 0xFC, 0xFFFF, temp_17);
        if (screenshot_get_prompt_visible() != 0) {
            sprite_draw_id_at(0x17, 0x174, 4, 0xFFFF, temp_17);
            sprite_draw_id_at(0x18, 0x1AC, 4, 0xFFFF, temp_17);
        }
    }
}

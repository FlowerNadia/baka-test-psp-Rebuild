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

M2C_UNK scene22_draw_results_layers();                            /* extern */
M2C_UNK sprite_set_active_resource(M2C_UNK);                     /* extern */
M2C_UNK render_set_vertex_depth(M2C_UNK);                     /* extern */
M2C_UNK texture_bind_with_offsets(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK texture_draw_strip_480_tinted(M2C_UNK);                     /* extern */
extern M2C_UNK sprite_resource_table;
extern M2C_UNK D_0896ABFC;

void scene22_draw_results(void) {
    if (M2C_FIELD(&D_0896ABFC, u8 *, 5) != 0) {
        render_set_vertex_depth(2);
        sprite_set_active_resource(0x6D);
        texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x6D0) + 0xC, 1, 1);
        texture_draw_strip_480_tinted(-1);
        scene22_draw_results_layers();
    }
}

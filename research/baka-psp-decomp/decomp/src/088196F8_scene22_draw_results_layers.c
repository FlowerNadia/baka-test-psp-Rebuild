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

M2C_UNK particles_scatter_initial();                            /* extern */
s32 particles_draw(M2C_UNK, M2C_UNK, M2C_UNK, s32);  /* extern */
M2C_UNK scene22_draw_results_header(s32);                         /* extern */
M2C_UNK scene22_draw_ranking_panel(s32);                         /* extern */
M2C_UNK scene22_draw_rotated_result_quad(s32);                         /* extern */
M2C_UNK scene22_draw_results_counters(s32);                         /* extern */
M2C_UNK slot_draw_crossfade_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK sprite_set_active_resource(M2C_UNK);                     /* extern */
M2C_UNK sprite_draw_id_at(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK sprite_draw_x_advance_at(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK render_set_vertex_depth(M2C_UNK);                     /* extern */
M2C_UNK texture_bind_with_offsets(s32, M2C_UNK, M2C_UNK);       /* extern */
extern M2C_UNK sprite_resource_table;
extern M2C_UNK D_0896ABFC;
extern M2C_UNK D_FFFFFF;

void scene22_draw_results_layers(void) {
    s32 temp_19;
    s32 temp_19_2;
    s32 var_4;

    if (M2C_FIELD(&D_0896ABFC, s16 *, 0xE) != 0) {
        temp_19 = (M2C_FIELD(&D_0896ABFC, s16 *, 0xE) << 0x18) | (s32) &D_FFFFFF;
        render_set_vertex_depth(3);
        sprite_set_active_resource(0);
        texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0) + 0xC, 1, 1);
        scene22_draw_results_header(temp_19);
        sprite_set_active_resource(0x6E);
        texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x6E0) + 0xC, 1, 1);
        var_4 = 0x47;
        if (M2C_FIELD(&D_0896ABFC, u8 *, 6) != 0) {
            var_4 = 0x46;
        }
        sprite_draw_id_at(var_4 & 0xFFFF, 0, 2, 0xFFFF, temp_19);
        slot_draw_crossfade_at(2, -0x98, 0, 0, 0);
        if (M2C_FIELD(&D_0896ABFC, s16 *, 0x10) != 0) {
            temp_19_2 = (M2C_FIELD(&D_0896ABFC, s16 *, 0x10) << 0x18) | (s32) &D_FFFFFF;
            render_set_vertex_depth(5);
            sprite_set_active_resource(0x6E);
            texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x6E0) + 0xC, 0, 0);
            scene22_draw_ranking_panel(temp_19_2);
            sprite_set_active_resource(0);
            texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0) + 0xC, 0, 0);
            sprite_draw_id_at(0x2C, 0x180, 0xF8, 0xFFFF, temp_19_2);
            sprite_draw_x_advance_at(0x2D, 0x48, 0x198, 0xF8, 0xFFFF, temp_19_2);
            sprite_draw_id_at(0x2E, 0x19C, 0xFA, 0xFFFF, temp_19_2);
            sprite_draw_id_at(0x36, 0x1AE, 0xFA, 0xFFFF, temp_19_2);
            sprite_set_active_resource(0x6E);
            texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x6E0) + 0xC, 0, 0);
            scene22_draw_results_counters(temp_19_2);
            sprite_set_active_resource(0x6E);
            texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x6E0) + 0xC, 1, 1);
            scene22_draw_rotated_result_quad(temp_19_2);
            if ((M2C_FIELD(&D_0896ABFC, u8 *, 0xB) != 0) && (particles_draw(1, 1, 1, M2C_FIELD(&D_0896ABFC, s16 *, 0x10) & 0xFFFF) != 0)) {
                particles_scatter_initial();
            }
        }
    }
}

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
M2C_UNK render_set_vertex_depth(M2C_UNK);                     /* extern */
M2C_UNK texture_bind_with_offsets(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK install_menu_predraw_noop();                            /* extern */
M2C_UNK save_menu_draw_prompt(u8);                          /* extern */
extern M2C_UNK sprite_resource_table;
extern void *install_menu_work_ptr;

void install_menu_draw_backdrop_and_prompt(void) {
    install_menu_predraw_noop();
    render_set_vertex_depth(2);
    sprite_set_active_resource(0x2A);
    texture_bind_with_offsets(M2C_FIELD(&sprite_resource_table, s32 *, 0x2A0) + 0xC, 0, 0);
    sprite_draw_id_at(0, 0, 0, 0xFFFF, -1);
    save_menu_draw_prompt(M2C_FIELD(install_menu_work_ptr, u8 *, 6));
}

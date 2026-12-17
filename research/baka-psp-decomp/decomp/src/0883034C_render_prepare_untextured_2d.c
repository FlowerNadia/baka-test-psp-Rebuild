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

M2C_UNK gu_disable_state(M2C_UNK);                     /* extern */
M2C_UNK gu_set_shade_model(M2C_UNK);                     /* extern */
M2C_UNK gu_set_texture_filter(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK gu_set_texture_function(M2C_UNK, M2C_UNK);            /* extern */
extern M2C_UNK render_vertex_state;
extern M2C_UNK D_80011E;

void render_prepare_untextured_2d(void) {
    gu_disable_state(9);
    gu_set_texture_function(0, 1);
    gu_set_texture_filter(1, 1);
    gu_set_shade_model(1);
    M2C_FIELD(&render_vertex_state, M2C_UNK **, 0x10) = &D_80011E;
}

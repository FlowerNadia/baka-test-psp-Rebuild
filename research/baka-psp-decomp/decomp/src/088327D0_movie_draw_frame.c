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

M2C_UNK movie_draw_texture_band(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK gu_enable_state(M2C_UNK);                     /* extern */
M2C_UNK gu_set_texture_filter(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK gu_set_texture_function(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK gu_set_texture_wrap(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK gu_set_texture_map_mode(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */

void movie_draw_frame(void) {
    gu_enable_state(9);
    gu_set_texture_function(0, 0);
    gu_set_texture_map_mode(0, 0, 0);
    gu_set_texture_wrap(0, 0);
    gu_set_texture_filter(0, 0);
    movie_draw_texture_band(0, 0);
    movie_draw_texture_band(1, 0x100);
}

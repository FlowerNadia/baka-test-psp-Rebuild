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

M2C_UNK gu_enable_state(M2C_UNK);                     /* extern */
M2C_UNK gu_set_shade_model(M2C_UNK);                     /* extern */
M2C_UNK gu_set_texture_mode(u16, M2C_UNK, M2C_UNK, u16);  /* extern */
M2C_UNK gu_set_texture_filter(s32, s32);                    /* extern */
M2C_UNK gu_set_texture_function(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK gu_set_texture_wrap(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK gu_set_texture_image(M2C_UNK, u16, u16, u16, s32); /* extern */
M2C_UNK gu_flush_texture_cache();                            /* extern */
M2C_UNK gu_set_clut_mode(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK gu_load_clut(u16, s32);                    /* extern */

void texture_bind_resolved(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    gu_enable_state(9);
    gu_set_texture_function(0, 1);
    gu_set_texture_wrap(1, 1);
    gu_set_texture_filter(arg3, arg4);
    gu_set_shade_model(1);
    gu_flush_texture_cache();
    if (M2C_FIELD(arg0, u16 *, 0x18) != 0) {
        gu_set_clut_mode(3, 0, 0xFF, 0);
        gu_load_clut(M2C_FIELD(arg0, u16 *, 0x18), arg2);
    }
    gu_set_texture_mode(M2C_FIELD(arg0, u16 *, 8), 0, 0, M2C_FIELD(arg0, u16 *, 0xA));
    gu_set_texture_image(0, M2C_FIELD(arg0, u16 *, 4), M2C_FIELD(arg0, u16 *, 6), M2C_FIELD(arg0, u16 *, 0x10), arg1);
}

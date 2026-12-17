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
s32 gu_get_all_status();                                /* extern */
M2C_UNK gu_set_depth_range(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK gu_set_front_face(M2C_UNK);                     /* extern */
M2C_UNK gu_set_alpha_test(M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
extern s32 D_0895A500;

void gmo_begin_render_state(void) {
    D_0895A500 = gu_get_all_status();
    gu_set_depth_range(0xFFFF, 0);
    gu_enable_state(0);
    gu_set_alpha_test(7, 0, 0xFF);
    gu_enable_state(6);
    gu_enable_state(5);
    gu_enable_state(8);
    gu_enable_state(0x10);
    gu_set_front_face(1);
}

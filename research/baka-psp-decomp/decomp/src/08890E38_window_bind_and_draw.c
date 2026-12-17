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

M2C_UNK render_set_vertex_depth(s32);                         /* extern */
M2C_UNK sprite_bind_resource_11(M2C_UNK);                     /* extern */
M2C_UNK window_step_and_draw(void *, s32);                 /* extern */

void window_bind_and_draw(void *arg0, s32 arg1) {
    render_set_vertex_depth(M2C_FIELD(arg0, s32 *, 0x34) & 0xFFFF);
    sprite_bind_resource_11(0);
    window_step_and_draw(arg0, arg1);
}

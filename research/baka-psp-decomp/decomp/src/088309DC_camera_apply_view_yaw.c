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

M2C_UNK camera_update_inverse_view_rotation();                            /* extern */
M2C_UNK gum_rotate_y(f32);                         /* extern */
M2C_UNK gum_matrix_mode(M2C_UNK);                     /* extern */
M2C_UNK gum_load_matrix(M2C_UNK *);                   /* extern */
extern M2C_UNK camera_base_view_matrix;

void camera_apply_view_yaw(f32 fparg0) {
    gum_matrix_mode(1);
    gum_load_matrix(&camera_base_view_matrix);
    gum_rotate_y(fparg0);
    camera_update_inverse_view_rotation();
}

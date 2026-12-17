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

M2C_UNK group7_anim_set_ready(M2C_UNK);                     /* extern */
M2C_UNK gim_texture_release(s32);                         /* extern */
extern s32 group7_anim_handle;

void group7_anim_release(void) {
    gim_texture_release(group7_anim_handle);
    group7_anim_handle = 0;
    group7_anim_set_ready(0);
}

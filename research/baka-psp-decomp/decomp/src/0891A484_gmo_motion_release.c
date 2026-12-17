/* identical to gmo_bone_release (matched), with its names changed by decompdecomp */
/* m2c draft; psp-gcc-1.7.1 -O2 -G0. */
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

M2C_UNK gmo_free_pool0(void *);                      /* extern */
M2C_UNK gmo_motion_clear_contents();                            /* extern */
M2C_UNK gmo_clear_owner_links(void *);                      /* extern */

void gmo_motion_release(void *arg0) {
    s32 temp_2;

    if ((arg0 == NULL) || (temp_2 = M2C_FIELD(arg0, s32 *, 0x14) - 1, M2C_FIELD(arg0, s32 *, 0x14) = temp_2, (temp_2 != 0))) {

    } else {
        gmo_motion_clear_contents();
        gmo_clear_owner_links(arg0);
        gmo_free_pool0(arg0);
    }
}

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

M2C_UNK gim_anim_set_looping(s32, M2C_UNK);                /* extern */
extern s32 group7_anim_handle;
extern M2C_UNK group7_anim_state;

void group7_anim_apply_playback_mode(void) {
    if (M2C_FIELD(&group7_anim_state, u8 *, 7) != 0) {
        gim_anim_set_looping(group7_anim_handle, 1);
        return;
    }
    gim_anim_set_looping(group7_anim_handle, 0);
}

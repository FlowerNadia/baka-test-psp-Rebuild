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

M2C_UNK anim_counter_load_preset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
s16 extras_gallery_row_index(u8, u8);                          /* extern */
extern M2C_UNK extras_menu_state;

void extras_gallery_update_selection(s32 arg0) {
    if (arg0 & 0xFF) {
        anim_counter_load_preset(&extras_menu_state, 8, 0);
    }
    M2C_FIELD(&extras_menu_state, s16 *, 0x2E) = extras_gallery_row_index(M2C_FIELD(&extras_menu_state, u8 *, 0x26), M2C_FIELD(&extras_menu_state, u8 *, 0x27));
}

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

M2C_UNK slot_draw_image_layer(M2C_UNK, u8, s32, s16, s16);  /* extern */
M2C_UNK slot1_draw_horizontal_wipe(M2C_UNK, u8, s32, s16, s16, s8, M2C_UNK); /* extern */
extern M2C_UNK D_0896AC30;

void slot1_flush_deferred_draw(void) {
    if (M2C_FIELD(&D_0896AC30, u16 *, 0x3AA) == 1) {
        if (M2C_FIELD(&D_0896AC30, u16 *, 0xB2) == 1) {
            slot_draw_image_layer(1, M2C_FIELD(&D_0896AC30, u8 *, 0x3A8), M2C_FIELD(&D_0896AC30, s32 *, 0x3A4), M2C_FIELD(&D_0896AC30, s16 *, 0x3A0), M2C_FIELD(&D_0896AC30, s16 *, 0x3A2));
        } else if (M2C_FIELD(&D_0896AC30, u16 *, 0xB2) == 2) {
            slot1_draw_horizontal_wipe(1, M2C_FIELD(&D_0896AC30, u8 *, 0x3A8), M2C_FIELD(&D_0896AC30, s32 *, 0x3A4), M2C_FIELD(&D_0896AC30, s16 *, 0x3A0), M2C_FIELD(&D_0896AC30, s16 *, 0x3A2), M2C_FIELD(&D_0896AC30, s8 *, 0x3A9), 1);
        }
    }
    M2C_FIELD(&D_0896AC30, u16 *, 0x3AA) = 0U;
}

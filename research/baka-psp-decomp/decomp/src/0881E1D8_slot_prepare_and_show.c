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

s32 slot_prepare_image(s32, s32);                        /* extern */
s32 slot_show_image_step(s32, s32, s32);                   /* extern */

s32 slot_prepare_and_show(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_17;
    s32 temp_18;

    temp_18 = arg0 & 0xFF;
    temp_17 = arg1 & 0xFFFF;
    if (slot_prepare_image(temp_18, temp_17) != 0) {
        return slot_show_image_step(temp_18, temp_17, arg2);
    }
    return 0;
}

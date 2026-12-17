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

M2C_UNK extras_return_to_carousel();                            /* extern */
extern M2C_UNK pad_api;

void extras_return_on_button_press(void) {
    if (M2C_FIELD(&pad_api, s32 (**)(M2C_UNK, M2C_UNK), 0x10)(0, M2C_FIELD(&pad_api, s32 (**)(M2C_UNK, M2C_UNK), 0x10)) != 0) {
        extras_return_to_carousel();
    }
}

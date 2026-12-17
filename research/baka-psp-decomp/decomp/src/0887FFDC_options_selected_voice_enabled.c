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

s32 options_selected_voice_index();                                /* extern */
extern u8 system_save_live;

s32 options_selected_voice_enabled(void) {
    s32 temp_2;

    temp_2 = options_selected_voice_index();
    if (temp_2 < 0xD) {
        return M2C_FIELD((temp_2 + (u32)&system_save_live), u8 *, 0x1600) != 0;
    }
    return 0;
}

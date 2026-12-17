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

void board_info_panel_select_view(void *arg0, s32 arg1) {
    s32 temp_5;

    temp_5 = arg1 & 0xFF;
    switch (temp_5) {                               /* irregular */
    case 0:
        M2C_FIELD(arg0, s16 *, 8) = 0xFF;
        M2C_FIELD(arg0, s8 *, 0x10) = 0;
        M2C_FIELD(arg0, s16 *, 0xA) = (s16) (0xFF - M2C_FIELD(arg0, s16 *, 8));
        return;
    case 1:
        M2C_FIELD(arg0, s16 *, 0xA) = 0xFF;
        M2C_FIELD(arg0, s16 *, 8) = (s16) (0xFF - M2C_FIELD(arg0, s16 *, 0xA));
        M2C_FIELD(arg0, s8 *, 0x10) = 1;
        return;
    }
}

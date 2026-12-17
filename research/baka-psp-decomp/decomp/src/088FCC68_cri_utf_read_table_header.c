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

s32 cri_utf_read_table_header(void *arg0, void *arg1) {
    M2C_FIELD(arg1, u8 *, 0) = (u8) M2C_FIELD(arg0, u8 *, 0);
    M2C_FIELD(arg1, u8 *, 1) = (u8) M2C_FIELD(arg0, u8 *, 1);
    M2C_FIELD(arg1, s16 *, 2) = (s16) (M2C_FIELD(arg0, u8 *, 3) | (M2C_FIELD(arg0, u8 *, 2) << 8));
    M2C_FIELD(arg1, s32 *, 4) = (s32) ((M2C_FIELD(arg0, u8 *, 4) << 0x18) | (M2C_FIELD(arg0, u8 *, 5) << 0x10) | (M2C_FIELD(arg0, u8 *, 6) << 8) | M2C_FIELD(arg0, u8 *, 7));
    M2C_FIELD(arg1, s32 *, 8) = (s32) ((M2C_FIELD(arg0, u8 *, 8) << 0x18) | (M2C_FIELD(arg0, u8 *, 9) << 0x10) | (M2C_FIELD(arg0, u8 *, 0xA) << 8) | M2C_FIELD(arg0, u8 *, 0xB));
    M2C_FIELD(arg1, s32 *, 0xC) = (s32) ((M2C_FIELD(arg0, u8 *, 0xC) << 0x18) | (M2C_FIELD(arg0, u8 *, 0xD) << 0x10) | (M2C_FIELD(arg0, u8 *, 0xE) << 8) | M2C_FIELD(arg0, u8 *, 0xF));
    M2C_FIELD(arg1, s16 *, 0x10) = (s16) (M2C_FIELD(arg0, u8 *, 0x11) | (M2C_FIELD(arg0, u8 *, 0x10) << 8));
    M2C_FIELD(arg1, s16 *, 0x12) = (s16) (M2C_FIELD(arg0, u8 *, 0x13) | (M2C_FIELD(arg0, u8 *, 0x12) << 8));
    M2C_FIELD(arg1, s32 *, 0x14) = (s32) ((M2C_FIELD(arg0, u8 *, 0x14) << 0x18) | (M2C_FIELD(arg0, u8 *, 0x15) << 0x10) | (M2C_FIELD(arg0, u8 *, 0x16) << 8) | M2C_FIELD(arg0, u8 *, 0x17));
    return 0x18;
}

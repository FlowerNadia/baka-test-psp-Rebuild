/* m2c draft; psp-gcc-1.7.1 -O3 -G0. */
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

s32 adxf_bytes_to_sectors(s32 arg0) {
    s32 temp_5;

    temp_5 = (s32) (arg0 + ((u32) (arg0 >> 0x1F) >> 0x15)) >> 0xB;
    return temp_5 + ((arg0 - (temp_5 << 0xB)) > 0);
}

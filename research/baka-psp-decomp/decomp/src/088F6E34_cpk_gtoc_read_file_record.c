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

s16 cri_utf_get_u16(s32, s32, M2C_UNK);               /* extern */
s32 cri_utf_get_s32(s32, s32, M2C_UNK);               /* extern */

s32 cpk_gtoc_read_file_record(void *arg0, void *arg1, s32 arg2) {
    M2C_FIELD(arg1, s16 *, 0) = cri_utf_get_u16(M2C_FIELD(arg0, s32 *, 8), arg2, 0);
    M2C_FIELD(arg1, s32 *, 4) = cri_utf_get_s32(M2C_FIELD(arg0, s32 *, 8), arg2, 1);
    M2C_FIELD(arg1, s32 *, 8) = cri_utf_get_s32(M2C_FIELD(arg0, s32 *, 8), arg2, 2);
    M2C_FIELD(arg1, s32 *, 0xC) = cri_utf_get_s32(M2C_FIELD(arg0, s32 *, 8), arg2, 3);
    return 1;
}

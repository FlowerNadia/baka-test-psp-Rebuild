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

s32 libc_cstring_length(s32);                             /* extern */
M2C_UNK ahx_derive_key_words(s32, s32, s32, s32, s32);     /* extern */

void ahx_set_key_string(void *arg0, s32 arg1) {
    ahx_derive_key_words(arg1, libc_cstring_length(arg1), arg0 + 0xA26, arg0 + 0xA28, arg0 + 0xA2A);
    M2C_FIELD(arg0, s16 *, 0xA24) = 0;
}

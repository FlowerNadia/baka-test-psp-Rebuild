/* identical to libc_setlocale_default (matched), with its names changed by decompdecomp */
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

M2C_UNK libc_strtod_reentrant(s32, s32, s32);               /* extern */
extern s32 libc_default_reent;

void libc_strtod(s32 arg0, s32 arg1) {
    libc_strtod_reentrant(libc_default_reent, arg0, arg1);
}

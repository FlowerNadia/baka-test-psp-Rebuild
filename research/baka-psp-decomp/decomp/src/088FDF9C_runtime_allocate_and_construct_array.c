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

M2C_UNK runtime_construct_array(M2C_UNK, s32, s32, M2C_UNK, s32, s32, s32, s32, s32, s32, s32, s32); /* extern */
extern s32 D_08962F88;

void runtime_allocate_and_construct_array(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    runtime_construct_array(0, arg0, arg1, 0, arg2, arg3, arg4, arg5, arg6, 0, 0, D_08962F88);
}

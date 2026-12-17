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

s32 runtime_exception_stack_alloc(s32);                             /* extern */
M2C_UNK runtime_exception_push_record(void *, s32, s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, M2C_UNK, s32); /* extern */

s32 runtime_exception_allocate_object(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_18;
    s32 temp_2;

    temp_18 = M2C_FIELD(arg0, s32 *, 0xC);
    temp_2 = runtime_exception_stack_alloc(arg1);
    runtime_exception_push_record(arg0, temp_18, arg2 & 0xFF, 0, 0, 0, temp_2, 0, 0);
    return temp_2;
}

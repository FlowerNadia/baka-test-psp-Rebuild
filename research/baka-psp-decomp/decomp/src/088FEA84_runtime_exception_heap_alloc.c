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

s32 libc_malloc();                                /* extern */
M2C_UNK runtime_mark_terminating_and_terminate();                            /* extern */

s32 runtime_exception_heap_alloc(void) {
    s32 temp_2;

    temp_2 = libc_malloc();
    if (temp_2 == 0) {
        runtime_mark_terminating_and_terminate();
    }
    return temp_2;
}

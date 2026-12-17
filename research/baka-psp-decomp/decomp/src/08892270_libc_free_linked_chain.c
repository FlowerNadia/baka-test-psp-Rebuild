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

M2C_UNK runtime_heap_free(s32, M2C_UNK *);              /* extern */

void libc_free_linked_chain(s32 arg0, M2C_UNK *arg1) {
    M2C_UNK *temp_4;

    temp_4 = *arg1;
    if (temp_4 != NULL) {
        libc_free_linked_chain(arg0, temp_4);
    }
    runtime_heap_free(arg0, arg1);
}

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

extern void *runtime_exception_current_pool;
extern M2C_UNK *runtime_exception_top_block;

void runtime_exception_pop_block(void) {
    M2C_UNK *temp_5;

    temp_5 = runtime_exception_top_block;
    runtime_exception_top_block = M2C_FIELD(temp_5, M2C_UNK **, 0);
    M2C_FIELD(runtime_exception_current_pool, s32 *, 0xC) = (s32) ((M2C_FIELD(runtime_exception_current_pool, s32 *, 0xC) - M2C_FIELD(temp_5, s32 *, 4)) - 0x10);
}

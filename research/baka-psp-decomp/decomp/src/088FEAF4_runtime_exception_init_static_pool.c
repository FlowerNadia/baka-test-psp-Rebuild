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

M2C_UNK runtime_exception_pool_reset(M2C_UNK *);                   /* extern */
extern M2C_UNK *runtime_exception_current_pool;
extern M2C_UNK runtime_exception_static_pool;
extern M2C_UNK runtime_exception_static_buffer;

void runtime_exception_init_static_pool(void) {
    runtime_exception_pool_reset(&runtime_exception_static_pool);
    M2C_FIELD(&runtime_exception_static_pool, M2C_UNK **, 4) = &runtime_exception_static_buffer;
    M2C_FIELD(&runtime_exception_static_pool, s32 *, 8) = 0x2000;
    M2C_FIELD(&runtime_exception_static_pool, s32 *, 0xC) = 0;
    M2C_FIELD(&runtime_exception_static_pool, s8 *, 0x10) = 0;
    runtime_exception_current_pool = &runtime_exception_static_pool;
}

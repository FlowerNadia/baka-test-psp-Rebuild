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

extern void *runtime_exception_record_head;

void runtime_exception_get_type_fields(s32 *arg0, u8 *arg1, s32 *arg2) {
    *arg0 = M2C_FIELD(runtime_exception_record_head, s32 *, 4);
    *arg1 = M2C_FIELD(runtime_exception_record_head, u8 *, 0xC);
    *arg2 = M2C_FIELD(runtime_exception_record_head, s32 *, 0x10);
}

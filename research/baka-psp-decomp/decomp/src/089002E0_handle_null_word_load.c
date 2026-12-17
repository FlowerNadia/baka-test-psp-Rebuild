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

s32 runtime_exception_allocate_object(M2C_UNK *, M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK runtime_exception_dispatch();                            /* extern */
M2C_UNK runtime_bad_typeid_ctor(s32);                         /* extern */
extern M2C_UNK runtime_bad_typeid_type;

void handle_null_word_load(void) {
    runtime_bad_typeid_ctor(runtime_exception_allocate_object(&runtime_bad_typeid_type, 4, 0));
    runtime_exception_dispatch();
}

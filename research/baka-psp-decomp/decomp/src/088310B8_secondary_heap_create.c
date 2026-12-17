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

s32 create_fpl_heap(M2C_UNK *, s32, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK D_0893BE84;
extern s32 secondary_heap_handle;

void secondary_heap_create(s32 arg0) {
    secondary_heap_handle = create_fpl_heap(&D_0893BE84, arg0, 0, 0);
}

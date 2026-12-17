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

M2C_UNK game_heap_free_dispatch(s32);                         /* extern */
M2C_UNK gmo_object_release(s32);                         /* extern */

void gmo_object_destroy(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        gmo_object_release(arg0);
        if (arg1 & 1) {
            game_heap_free_dispatch(arg0);
        }
    }
}

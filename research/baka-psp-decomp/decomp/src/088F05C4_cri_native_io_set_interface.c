/* m2c draft; psp-gcc-1.7.1 -O2 -G0. */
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

extern M2C_UNK cri_native_io_defaults;
extern M2C_UNK *cri_native_io_interface;

void cri_native_io_set_interface(M2C_UNK *arg0) {
    if (arg0 != NULL) {
        cri_native_io_interface = arg0;
        return;
    }
    cri_native_io_interface = &cri_native_io_defaults;
}

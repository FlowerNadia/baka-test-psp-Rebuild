/* identical to PSPRNA_Start (matched), with its names changed by decompdecomp */
/* m2c draft; psp-gcc-1.7.1 -O3 -G0. */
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

M2C_UNK sj_report_error(M2C_UNK *);                   /* extern */
extern M2C_UNK D_0894C4F0;

void sjrbf_default_error_callback(void) {
    sj_report_error(&D_0894C4F0);
}

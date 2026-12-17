/* identical to ahx_get_synthesis_table_span (matched), with its names changed by decompdecomp */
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

extern s32 D_089617D4;
extern s32 D_089617D8;

void ahx_get_default_allocation_table(s32 *arg0, s32 *arg1) {
    if (arg0 != NULL) {
        *arg0 = D_089617D4;
    }
    if (arg1 != NULL) {
        *arg1 = D_089617D8;
    }
}

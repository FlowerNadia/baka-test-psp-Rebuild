/* m2c draft; pspsnc-1.2.7503 -O2 -g -G0. */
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

extern M2C_UNK D_08954F98;
extern M2C_UNK D_08954FAC;
extern M2C_UNK D_08954FE4;
extern M2C_UNK D_08955018;
extern M2C_UNK D_0895505C;
extern M2C_UNK D_0895507C;
extern M2C_UNK D_089550A0;
extern M2C_UNK D_089550B8;
extern M2C_UNK D_089550D4;

M2C_UNK *runtime_abort_message(s32 arg0) {
    M2C_UNK *var_2;

    var_2 = NULL;
    switch (arg0) {
    case 1:
        var_2 = &D_08954F98; break;
    case 2:
        var_2 = &D_08954FAC; break;
    case 3:
        var_2 = &D_08954FE4; break;
    case 4:
        var_2 = &D_08955018; break;
    case 5:
        var_2 = &D_0895505C; break;
    case 6:
        var_2 = &D_0895507C; break;
    case 7:
        var_2 = &D_089550A0; break;
    case 8:
        var_2 = &D_089550B8; break;
    case 9:
        var_2 = &D_089550D4;
        break;
    default:
        break;
    }
    return var_2;
}

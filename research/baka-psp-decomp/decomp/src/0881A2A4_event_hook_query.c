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

extern M2C_UNK D_08957FF0;

s32 event_hook_query(s32 arg0, s32 arg1) {
    s32 (*temp_5)(s32);
    s32 temp_5_2;

    temp_5_2 = arg0 & 0xFF;
 arg1 &= 0xFFFF;
    if (temp_5_2 < 8) {
        temp_5 = *(s32 *)((temp_5_2 * 4) + (s32)&D_08957FF0);
        return temp_5(arg1);
    }
    return 0;
}

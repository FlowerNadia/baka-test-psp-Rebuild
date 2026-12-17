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

void deque_byte_iter_set_node(void *arg0, s32 *arg1) {
    s32 temp_6;

    temp_6 = *arg1;
    M2C_FIELD(arg0, s32 **, 0xC) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = temp_6;
    M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_6 + 0x80);
}

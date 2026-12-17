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

extern M2C_UNK dialogue_script_state;

void msg_set_backlog_name_buffers(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_FIELD(&dialogue_script_state, s32 *, 0x324) = arg0;
    M2C_FIELD(&dialogue_script_state, s32 *, 0x340) = arg1;
    M2C_FIELD(&dialogue_script_state, s32 *, 0x35C) = arg2;
    M2C_FIELD(&dialogue_script_state, s32 *, 0x378) = arg3;
}

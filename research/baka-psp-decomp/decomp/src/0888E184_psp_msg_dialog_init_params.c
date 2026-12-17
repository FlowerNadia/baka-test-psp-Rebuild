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

M2C_UNK psp_utility_init_header(M2C_UNK *, M2C_UNK);          /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK psp_msg_dialog_params;
extern s32 psp_msg_dialog_update_result;

void psp_msg_dialog_init_params(s32 arg0) {
    memset(&psp_msg_dialog_params, 0, 0x2C4);
    psp_utility_init_header(&psp_msg_dialog_params, 0x2C4);
    M2C_FIELD(&psp_msg_dialog_params, s32 *, 0x34) = arg0;
    psp_msg_dialog_update_result = 0;
}

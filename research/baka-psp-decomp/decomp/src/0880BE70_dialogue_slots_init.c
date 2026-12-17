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

M2C_UNK dialogue_slot_reset_position(s32);                         /* extern */
M2C_UNK dialogue_reset_slots(s32);                         /* extern */
M2C_UNK script_build_slot_lists(M2C_UNK);                     /* extern */

void dialogue_slots_init(void) {
    s32 temp_4;
    s32 var_16;

    var_16 = 0;
    do {
        dialogue_slot_reset_position(var_16 & 0xFF);
        var_16 += 1;
        temp_4 = var_16 < 7;
    } while (temp_4 != 0);
    dialogue_reset_slots(temp_4);
    script_build_slot_lists(0x40);
}

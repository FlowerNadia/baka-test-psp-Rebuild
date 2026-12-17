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

M2C_UNK slot_set_speaker(M2C_UNK);                     /* extern */
s32 slot_has_character(M2C_UNK, s32);                    /* extern */

void slot_set_speaker_for_character(s32 arg0) {
    s32 temp_16;

    temp_16 = arg0 & 0xFF;
    if (slot_has_character(0, temp_16) != 0) {
        slot_set_speaker(0);
    }
    if (slot_has_character(2, temp_16) != 0) {
        slot_set_speaker(2);
    }
    if (slot_has_character(3, temp_16) != 0) {
        slot_set_speaker(3);
    }
    if (slot_has_character(4, temp_16) != 0) {
        slot_set_speaker(4);
    }
    if (slot_has_character(5, temp_16) != 0) {
        slot_set_speaker(5);
    }
    if (slot_has_character(6, temp_16) != 0) {
        slot_set_speaker(6);
    }
}

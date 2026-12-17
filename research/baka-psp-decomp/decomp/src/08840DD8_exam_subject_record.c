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

extern M2C_UNK board_map_animation_defs;

M2C_UNK *exam_subject_record(s32 arg0) {
    s32 temp_4;

    temp_4 = arg0 & 0xFF;
    if (temp_4 < 8) {
        return (M2C_UNK *)((temp_4 * 0x48) + (s32)&board_map_animation_defs);
    }
    return &board_map_animation_defs;
}

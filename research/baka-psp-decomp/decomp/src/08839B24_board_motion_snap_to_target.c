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

void board_motion_snap_to_target(void *arg0) {
    f32 temp_f12;
    f32 temp_f13;

    M2C_FIELD(arg0, s16 *, 0x1A) = 0;
    temp_f12 = (f32) M2C_FIELD(arg0, s16 *, 0x14);
    M2C_FIELD(arg0, s16 *, 0x18) = 0;
    temp_f13 = (f32) M2C_FIELD(arg0, s16 *, 0x16);
    M2C_FIELD(arg0, f32 *, 0) = temp_f12;
    M2C_FIELD(arg0, f32 *, 4) = temp_f13;
    M2C_FIELD(arg0, s16 *, 0x10) = (s16) (s32) temp_f12;
    M2C_FIELD(arg0, s16 *, 0x12) = (s16) (s32) temp_f13;
}

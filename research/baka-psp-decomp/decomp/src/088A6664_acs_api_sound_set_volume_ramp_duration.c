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

M2C_UNK acs_api_enter_stub();                            /* extern */
M2C_UNK acs_api_leave_stub();                            /* extern */
M2C_UNK acssnd_set_volume_ramp_duration(s32, s32);                    /* extern */

void acs_api_sound_set_volume_ramp_duration(s32 arg0, s32 arg1) {
    acs_api_enter_stub();
    acssnd_set_volume_ramp_duration(arg0, arg1);
    acs_api_leave_stub();
}

/* identical to adxt_get_channel_amplitude (matched), with its names changed by decompdecomp */
/* m2c draft; psp-gcc-1.3.1 -O2 -G0. */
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

s32 acssnd_get_track_volume(s32, s32);                        /* extern */
M2C_UNK acs_api_enter_stub();                            /* extern */
M2C_UNK acs_api_leave_stub();                            /* extern */

s32 acs_api_sound_get_track_volume(s32 arg0, s32 arg1) {
    s32 temp_17;

    acs_api_enter_stub();
    temp_17 = acssnd_get_track_volume(arg0, arg1);
    acs_api_leave_stub();
    return temp_17;
}

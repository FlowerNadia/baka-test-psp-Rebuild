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

extern M2C_UNK scene_api;
extern M2C_UNK save_playtime_clock;

void save_playtime_start(s32 arg0) {
    M2C_FIELD(&save_playtime_clock, s32 *, 4) = M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x30)(M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x30));
    if (arg0 == 0) {
        M2C_FIELD(&save_playtime_clock, s32 *, 0) = 0;
    }
}

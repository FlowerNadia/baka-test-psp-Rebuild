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

void scene_10_route_exit(void) {
    s32 var_16;

    var_16 = M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x44)(M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x44));
    if (M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x4C)(M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x4C)) == 9) {
        var_16 = 0xE;
    }
    M2C_FIELD(&scene_api, M2C_UNK (**)(s32, M2C_UNK), 0x14)(var_16, M2C_FIELD(&scene_api, M2C_UNK (**)(s32, M2C_UNK), 0x14));
}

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

s32 savedata_delete_utility_tick();                                /* extern */
extern M2C_UNK scene_api;

void savedata_delete_scene_tick(void) {
    if (savedata_delete_utility_tick() == 1) {
        M2C_FIELD(&scene_api, M2C_UNK (**)(s32, M2C_UNK), 0x14)(M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x44)(M2C_FIELD(&scene_api, s32 (**)(M2C_UNK), 0x44)), M2C_FIELD(&scene_api, M2C_UNK (**)(s32, M2C_UNK), 0x14));
    }
}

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

extern M2C_UNK game_heap_api;

void noise_free_indices(void *arg0) {
    s32 temp_4;

    temp_4 = M2C_FIELD(arg0, s32 *, 0x400);
    if (temp_4 != 0) {
        M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC)(temp_4, M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC));
        M2C_FIELD(arg0, s32 *, 0x400) = 0;
    }
}

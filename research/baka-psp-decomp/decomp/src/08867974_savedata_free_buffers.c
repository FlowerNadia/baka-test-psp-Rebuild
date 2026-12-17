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

M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK game_heap_api;
extern M2C_UNK savedata_work;

void savedata_free_buffers(void) {
    if (M2C_FIELD(&savedata_work, s32 *, 4) != 0) {
        M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC)(M2C_FIELD(&savedata_work, s32 *, 4), M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC));
        M2C_FIELD(&savedata_work, s32 *, 4) = 0;
    }
    if (M2C_FIELD(&savedata_work, s32 *, 0) != 0) {
        M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC)(M2C_FIELD(&savedata_work, s32 *, 0), M2C_FIELD(&game_heap_api, M2C_UNK (**)(s32, M2C_UNK), 0xC));
        M2C_FIELD(&savedata_work, s32 *, 0) = 0;
    }
    memset(&savedata_work, 0, 0x878);
}

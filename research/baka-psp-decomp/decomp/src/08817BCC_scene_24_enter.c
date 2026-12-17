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

M2C_UNK blc_release();                            /* extern */
M2C_UNK memset(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK fade_api;
extern M2C_UNK D_0896ABF0;

void scene_24_enter(void) {
    M2C_FIELD(&fade_api, M2C_UNK (**)(M2C_UNK), 0x1C)(M2C_FIELD(&fade_api, M2C_UNK (**)(M2C_UNK), 0x1C));
    blc_release();
    memset(&D_0896ABF0, 0, 0xC);
    M2C_FIELD(&D_0896ABF0, s8 *, 5) = 0;
}

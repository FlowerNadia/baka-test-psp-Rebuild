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
M2C_UNK adx_init_service_threads(M2C_UNK);                     /* extern */
extern M2C_UNK D_0893B660;
extern M2C_UNK D_0893B680;
extern M2C_UNK audio_service_paths;

void audio_init_service(void) {
    memset(&audio_service_paths, 0, 0x18);
    M2C_FIELD(&audio_service_paths, M2C_UNK **, 0) = &D_0893B660;
    M2C_FIELD(&audio_service_paths, M2C_UNK **, 4) = &D_0893B680;
    adx_init_service_threads(0);
}

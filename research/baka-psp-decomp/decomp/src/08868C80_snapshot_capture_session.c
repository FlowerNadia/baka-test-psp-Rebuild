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

s32 save_playtime_get_ticks();                                /* extern */
s16 save_checksum16(M2C_UNK *, M2C_UNK);              /* extern */
M2C_UNK libc_copy_bytes(M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK scene_api;
extern M2C_UNK snapshot_staging_buffer;
extern M2C_UNK scenario_session;

void snapshot_capture_session(s32 arg0) {
    s32 temp_4;

    temp_4 = arg0 & 0xFF;
    switch (temp_4) {                               /* irregular */
    case 0:
        M2C_FIELD(&scenario_session, s8 *, 0xE) = 3;
        break;
    case 1:
        M2C_FIELD(&scenario_session, s8 *, 0xE) = 3;
        break;
    default:
        M2C_FIELD(&scenario_session, s8 *, 0xE) = M2C_FIELD(&scene_api, s8 (**)(M2C_UNK), 0x48)(M2C_FIELD(&scene_api, s8 (**)(M2C_UNK), 0x48));
        break;
    }
    libc_copy_bytes(&snapshot_staging_buffer, &scenario_session, 0xDFC);
    M2C_FIELD(&snapshot_staging_buffer, s32 *, 8) = save_playtime_get_ticks();
    M2C_FIELD(&snapshot_staging_buffer, s8 *, 0xDFD) = 1;
    M2C_FIELD(&snapshot_staging_buffer, s16 *, 0xDFE) = save_checksum16(&snapshot_staging_buffer, 0xDFC);
}

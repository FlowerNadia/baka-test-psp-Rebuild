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

M2C_UNK script_image2_clear_area();                            /* extern */
M2C_UNK asset_reset_load_steps();                            /* extern */
s32 texture_upload_resident_slices_step(M2C_UNK, s32);                    /* extern */
M2C_UNK texture_upload_resident_palette(M2C_UNK, s32);                /* extern */
extern M2C_UNK sprite_resource_table;
extern M2C_UNK scene_api;

s32 script_image2_upload_step(void) {
    s32 command=7;
    s32 value=M2C_FIELD(&sprite_resource_table,s32*,0x90);
    if (texture_upload_resident_slices_step(command, value) != 0) {
        texture_upload_resident_palette(0x19, M2C_FIELD(&sprite_resource_table, s32 *, 0x90));
        asset_reset_load_steps();
        script_image2_clear_area();
        M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x24)(M2C_FIELD(&scene_api, M2C_UNK (**)(M2C_UNK), 0x24));
        return 1;
    }
    return 0;
}

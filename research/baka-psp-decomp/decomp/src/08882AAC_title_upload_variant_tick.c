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

M2C_UNK texture_upload_region(s32, s32);                    /* extern */
s32 asset_decode_slice_step(s32, s32, M2C_UNK);               /* extern */
s32 title_pack_get_offset(s32, u8);                         /* extern */
extern M2C_UNK sprite_resource_table;
extern s32 asset_shared_scratch;
extern M2C_UNK title_scene_state;

s32 title_upload_variant_tick(void) {
    s32 temp_16;

    temp_16 = M2C_FIELD(&title_scene_state, s32 *, 0xC0);
    if (asset_decode_slice_step(temp_16 + title_pack_get_offset((M2C_FIELD(&title_scene_state, u8 *, 0xC4) + 0xD) & 0xFFFF, M2C_FIELD(&title_scene_state, u8 *, 0xC4)), asset_shared_scratch, 0x8000) != 0) {
        texture_upload_region(M2C_FIELD(&sprite_resource_table, s32 *, 0x130), asset_shared_scratch);
        return 1;
    }
    return 0;
}

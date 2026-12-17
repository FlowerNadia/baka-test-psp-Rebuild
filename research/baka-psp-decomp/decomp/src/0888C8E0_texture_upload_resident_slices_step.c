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

M2C_UNK texture_upload_region(void *, s32);                 /* extern */
s32 asset_decode_resident_slice_step(s32, s32, s32);                   /* extern */
extern s32 asset_shared_scratch;

s32 texture_upload_resident_slices_step(s32 arg0, void *arg1) {
    if (asset_decode_resident_slice_step(arg0 & 0xFF, asset_shared_scratch, M2C_FIELD(arg1, s32 *, 4)) != 0) {
        texture_upload_region(arg1, asset_shared_scratch);
        return 1;
    }
    return 0;
}

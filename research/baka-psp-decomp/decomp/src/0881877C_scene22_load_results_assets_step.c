typedef struct {
    u8 pad[0x6D0];
    void *a;
    u8 gap[0xC];
    void *b;
} Resources;

extern u8 D_00048000[], D_0896ABFC[], *asset_shared_scratch;
extern Resources sprite_resource_table;
extern s32 asset_load_group6_step(s32, void *);
extern s32 asset_group6_pack11_get_offset(s32);
extern s32 asset_decode_slice_step(void *, void *, s32);
extern void texture_upload_palette(void *, void *);
extern void texture_upload_region(void *, void *);
extern void asset_reset_load_steps(void);

void scene22_load_results_assets_step(void) {
    u8 *p = D_0896ABFC;
    u8 *b;
    u8 *b2;
    u8 done;

    switch (p[2]) {
    case 0:
        if (asset_load_group6_step(11, asset_shared_scratch + (u32)D_00048000)) {
            b = asset_shared_scratch + (u32)D_00048000;
            b += asset_group6_pack11_get_offset(0);
            texture_upload_palette(sprite_resource_table.a, b);
            b2 = asset_shared_scratch + (u32)D_00048000;
            done = 1;
            b2 += asset_group6_pack11_get_offset(1);
            texture_upload_palette(sprite_resource_table.b, b2);
            p[2] = done;
        }
        break;
    case 1:
        b = asset_shared_scratch + (u32)D_00048000;
        if (asset_decode_slice_step(b + asset_group6_pack11_get_offset(2), asset_shared_scratch, 0x8800)) {
            texture_upload_region(sprite_resource_table.a, asset_shared_scratch);
            asset_reset_load_steps();
            p[2] = 2;
        }
        break;
    case 2:
        b = asset_shared_scratch + (u32)D_00048000;
        if (asset_decode_slice_step(b + asset_group6_pack11_get_offset(3), asset_shared_scratch, 0x7000)) {
            texture_upload_region(sprite_resource_table.b, asset_shared_scratch);
            asset_reset_load_steps();
            p[2] = 3;
        }
        break;
    default:
        D_0896ABFC[0] = 1;
        p[5] = 1;
        p[2] = 0;
        break;
    }
}

typedef struct {
    u8 pad[8];
    u8 type;
    u8 count;
    u8 pad2[6];
    u16 index;
} Input577;

typedef struct {
    void *f0;
    s32 f4, f8, fC;
} Entry577;

extern u8 D_00040800[], D_00041000[];
extern u8 *asset_shared_scratch;
extern s32 font18_bitmap_base;
extern Entry577 sprite_resource_table[];

extern void memset(void *, s32, s32);
extern void text_block_flatten_strings(void *, void *);
extern s32 resource_get_slice_ptr(s32);
extern void font_render_to_texture(void *, void *, s32, u8, void *, s32, u8, s32);

void text_block_build_texture(Input577 *p) {
    memset(asset_shared_scratch + 0x40000, 0, 0x9000);
    text_block_flatten_strings(p, asset_shared_scratch + (u32)D_00040800);
    if (p->type == 14) {
        font_render_to_texture(asset_shared_scratch + (u32)D_00040800, sprite_resource_table[p->index].f0, 0, p->count, asset_shared_scratch + (u32)D_00041000, resource_get_slice_ptr(9), p->type, 0);
    } else {
        font_render_to_texture(asset_shared_scratch + (u32)D_00040800, sprite_resource_table[p->index].f0, 0, p->count, asset_shared_scratch + (u32)D_00041000, font18_bitmap_base, 18, 0);
    }
}

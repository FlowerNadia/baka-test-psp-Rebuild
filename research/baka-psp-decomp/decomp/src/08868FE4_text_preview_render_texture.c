extern u8 snapshot_menu_state[], snapshot_slot_banks[];
extern u8 *asset_shared_scratch;
extern s32 font18_bitmap_base;
extern u16 *text_preview_build_rows(s32, s32, void *);
extern void memset(void *, s32, s32);
extern void font_rasterize_grid(void *, s32, s32, void *, s32, s32, s32);
extern void sceKernelDcacheWritebackRange(void *, s32);

void text_preview_render_texture(u8 a, u8 b, u8 c) {
    u8 *base = asset_shared_scratch;
    s32 size = 65536;
    u8 *work = base + size;
    u8 *out = work;
    u16 *p;
    if (a < 2 && b < 3 && snapshot_menu_state[a * 4 + b + 4] == 1 && snapshot_slot_banks[a * 0x3800 + b * 0xE00 + 0xDFD] == 1) {
        memset(work, 0, 0x800);
        p = text_preview_build_rows(a, b, out);
        *p = 0xFFFF;
        out = asset_shared_scratch + a * 0x3600;
        memset(out, 0, 0x3600);
        font_rasterize_grid(work, 512, 3, out, font18_bitmap_base, 18, 0);
        if (c == 1)
            sceKernelDcacheWritebackRange(asset_shared_scratch, size);
    }
}

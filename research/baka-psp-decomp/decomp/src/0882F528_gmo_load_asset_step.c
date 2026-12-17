extern struct Entry { u16 a, b; } gmo_sector_table[];
extern u8 gmo_load_phase;
extern s32 asset_shared_scratch;
extern void asset_reset_load_steps(void);
extern u8 asset_read_and_check_step(s32, s32, s32, s32);
extern void gmo_begin_pool0(s32, s32);
extern void gmo_end_pool0(void);
extern s32 gmo_resource_create(s32);
extern void gmo_resource_release(s32);
extern s32 gmo_load_model_from_memory(s32, s32, s32, s32);
extern void gmo_select_motion(s32, s32, float);
extern void gmo_set_render_state_bits(s32, s32, s32);
extern void gmo_set_model_flags(s32, s32, s32);

typedef struct { s32 handle; } Out;

s32 gmo_load_asset_step(Out *p, u8 id, s32 src) {
    s32 source = src;
    s32 bytes;
    s32 state;
    s32 handle;

    if (!src) {
        source = asset_shared_scratch;
    }
    bytes = gmo_sector_table[id].b << 11;
    state = gmo_load_phase;
    if (state <= 0) {
        if (state < 0) {
            goto reset;
        }
        asset_reset_load_steps();
        gmo_begin_pool0(0x10000, 16);
        gmo_load_phase++;
        goto done;
    }
    if (state >= 2) {
        if (state >= 3) {
            goto reset;
        }
        handle = gmo_resource_create(0);
        p->handle = handle;
        state = gmo_load_model_from_memory(handle, source, bytes, 0);
        handle = p->handle;
        if (state) {
            gmo_set_render_state_bits(handle, 2, 0);
            gmo_set_model_flags(p->handle, 255, 0);
            gmo_end_pool0();
            gmo_select_motion(p->handle, 0, 0.0f);
            gmo_load_phase++;
            goto done;
        }
        gmo_resource_release(handle);
        gmo_load_phase = 0;
        return 1;
    reset:
        gmo_load_phase = 0;
        return 1;
    }
    if (asset_read_and_check_step(9, source, gmo_sector_table[id].b, id)) {
        asset_reset_load_steps();
        gmo_load_phase++;
    }
done:
    return 0;
}

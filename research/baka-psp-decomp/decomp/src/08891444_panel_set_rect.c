extern void *window_slots[32];
extern void window_rebuild_grid(void *, s16, s16, s32, s32);

void panel_set_rect(u8 a, s16 b, s16 c, s32 d, s32 e) {
    if (window_slots[a] != NULL && a < 32) {
        window_rebuild_grid(window_slots[a], b, c, d, e);
    }
}

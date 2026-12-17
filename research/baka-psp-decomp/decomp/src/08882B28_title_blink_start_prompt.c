typedef struct {
    u8 pad[0x5C];
    s16 fade;
    u8 pad2[0x12];
    u8 counter;
} MenuState;

extern MenuState title_scene_state;

s32 title_blink_start_prompt(void) {
    s16 v;

    if (++title_scene_state.counter >= 32) {
        title_scene_state.fade = 0;
        title_scene_state.counter = 0;
        return 1;
    }
    v = 0;
    if ((title_scene_state.counter / 8) & 1) {
        v = 255;
    }
    title_scene_state.fade = v;
    return 0;
}

typedef struct {
    u8 pad[0xC70];
    s32 timer;
} S9E;

extern S9E dialogue_script_state;

s32 dialogue_timer_countdown(s32 a, s32 b) {
    dialogue_script_state.timer -= a;
    if (dialogue_script_state.timer <= -b) {
        dialogue_script_state.timer = -b;
        return 1;
    }
    return 0;
}

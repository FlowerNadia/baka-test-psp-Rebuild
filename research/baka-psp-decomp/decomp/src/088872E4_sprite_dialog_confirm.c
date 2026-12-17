typedef struct {
    u8 pad[0x60];
    u8 toggle;
    u8 a, b;
    u8 state;
} State;

extern State sprite_dialog_state;
extern void sound_play_rotating_effect(s32);
extern s32 sprite_dialog_allows_choice(u8);

s32 sprite_dialog_confirm(void) {
    s32 r;
    if (!sprite_dialog_allows_choice(sprite_dialog_state.state)) {
        return 1;
    }
    sound_play_rotating_effect(0);
    r = 1;
    if (sprite_dialog_state.toggle != 0) {
        r = 2;
    }
    return r;
}

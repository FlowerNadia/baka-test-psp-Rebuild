typedef struct {
    u8 pad[0x1A5];
    s8 value;
    u8 active;
    u8 index;
} FadeState;
extern FadeState dialogue_script_state;
extern s32 D_08930AB0[];
extern void scenario_reset_shake(void);
extern s32 msg_is_fast_forward(void);

s32 scenario_set_shake_preset_step(u16 mode, u8 fast) {
    s32 end = 0;
    s32 hit;
    if (!dialogue_script_state.active) {
        scenario_reset_shake();
        dialogue_script_state.active = 1;
    }
    dialogue_script_state.index = mode + 1;
    if (fast || (dialogue_script_state.index >= 3 && dialogue_script_state.index < 5)) {
        end = D_08930AB0[dialogue_script_state.index];
        dialogue_script_state.active = 0;
        dialogue_script_state.value = end;
        return 1;
    }
    dialogue_script_state.value++;
    hit = msg_is_fast_forward();
    end = D_08930AB0[dialogue_script_state.index];
    if (hit) {
        dialogue_script_state.value += 2;
    }
    dialogue_script_state.value += end;
    if (dialogue_script_state.value > end) {
        dialogue_script_state.value = end;
        dialogue_script_state.active = 0;
        return 1;
    }
    return 0;
}
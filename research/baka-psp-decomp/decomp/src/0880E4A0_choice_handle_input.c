typedef struct{u8 pad[6];u16 id;u32 value;u8 tail[8];} MenuEntry;
typedef struct{u8 p0[4];s32 value;u8 p8[0x38];u32 buttons,repeat;u8 p48[8];MenuEntry entries[5];u8 pb4[0x3c];s16 selection;u16 id;u8 state;u8 pf5[8];s8 active;u8 pfe[0x123];u8 blocked,done,flag;} MenuState;
extern MenuState dialogue_script_state;
extern s32 choice_input_always_true(void),script_lookup_text_with_hook(u16);
extern void choice_input_noop_a(void),choice_input_noop_b(s32,s8),choice_reset_hold_timer(void),sound_play_rotating_effect(s32),msg_history_append(u16,u16,u16),choice_input_noop_c(u16,u8),choice_reset_rows(s32);

void choice_handle_input(void) {
    u8 old;
    dialogue_script_state.flag = 1;
    if (dialogue_script_state.blocked) return;
    if (!choice_input_always_true()) return;
    if (!dialogue_script_state.active) {
        if (dialogue_script_state.buttons & 0x2050) {
            dialogue_script_state.active = 1;
            choice_input_noop_a();
        }
        return;
    }
    old = dialogue_script_state.selection;
    if (dialogue_script_state.repeat & 0x10) {
        for (;;) {
            dialogue_script_state.selection--;
            if (dialogue_script_state.selection < 0) {
                dialogue_script_state.selection = 4;
            }
            if (dialogue_script_state.entries[dialogue_script_state.selection].id != 0xFFFF) {
                break;
            }
        }
        if (old != dialogue_script_state.selection) {
            sound_play_rotating_effect(2);
            choice_input_noop_b(1, dialogue_script_state.selection - old);
        }
    } else if (dialogue_script_state.repeat & 0x40) {
        for (;;) {
            dialogue_script_state.selection++;
            if (dialogue_script_state.selection >= 5) {
                dialogue_script_state.selection = 0;
            }
            if (dialogue_script_state.entries[dialogue_script_state.selection].id != 0xFFFF) {
                break;
            }
        }
        if (old != dialogue_script_state.selection) {
            sound_play_rotating_effect(2);
            choice_input_noop_b(-1, dialogue_script_state.selection - old);
        }
    } else if (dialogue_script_state.buttons & 0x2000) {
        dialogue_script_state.done = 0;
        dialogue_script_state.flag = 0;
        msg_history_append(dialogue_script_state.id, 0xFFFF, dialogue_script_state.entries[dialogue_script_state.selection].value | 0x8000);
        choice_input_noop_c(dialogue_script_state.id, dialogue_script_state.entries[dialogue_script_state.selection].value);
        sound_play_rotating_effect(0);
        dialogue_script_state.value = script_lookup_text_with_hook(dialogue_script_state.entries[dialogue_script_state.selection].id);
        choice_reset_rows(0);
        dialogue_script_state.state = 2;
        choice_reset_hold_timer();
    }
}
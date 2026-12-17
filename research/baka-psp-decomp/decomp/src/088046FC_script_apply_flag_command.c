typedef struct {
    u32 z;
    u16 *script;
} Other;

extern Other dialogue_script_state;
extern void script_set_local_flag(u16);
extern void script_clear_local_flag(u16);
extern void script_set_global_flag(u16);
extern void script_clear_global_flag(u16);

void script_apply_flag_command(void) {
    switch (dialogue_script_state.script[0]) {
        case 0xFF74:
            script_set_global_flag(dialogue_script_state.script[1]);
            break;
        case 0xFF73:
            script_set_local_flag(dialogue_script_state.script[1]);
            break;
        case 0xFF71:
            script_clear_local_flag(dialogue_script_state.script[1]);
            break;
        case 0xFF72:
            script_clear_global_flag(dialogue_script_state.script[1]);
            break;
    }
}

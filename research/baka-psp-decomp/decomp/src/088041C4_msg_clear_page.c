typedef struct {
    u8 p0[12];
    u8 a, b;
    u8 pe[6];
    u8 flag;
    u8 p15[0xc83];
    s32 handle;
} G;
typedef struct {
    u8 pad[0x144];
    u8 flag;
} S;
extern G dialogue_script_state;
extern S scenario_session;
extern void dialogue_clear_page(s32, s32);
extern void dialogue_flush_page(s32, s32, s32);
extern void dialogue_clear_label(s32);

void msg_clear_page(u8 a) {
    dialogue_clear_page(dialogue_script_state.handle, 0);
    dialogue_script_state.flag = 0;
    if (scenario_session.flag) {
        if (a == 0) {
            dialogue_script_state.a = 0;
            dialogue_script_state.b = 2;
        }
    } else if (a == 2) {
        dialogue_flush_page(dialogue_script_state.handle, 0, 0);
    } else if (a == 1) {
        dialogue_clear_label(0);
        dialogue_flush_page(dialogue_script_state.handle, 0, 0);
    } else {
        dialogue_clear_label(0);
        dialogue_script_state.a = 0;
        dialogue_script_state.b = 2;
    }
}

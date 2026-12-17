typedef struct {
    u16 id;
    u8 pad[10];
} HistoryRecord;

typedef struct {
    u8 pad0[0x144];
    u8 enabled, pad145, index, count;
    u8 pad148[0x5e4 - 0x148];
    HistoryRecord history[40];
    u8 cursor;
} HistoryState;

typedef struct {
    u8 pad0[4];
    u8 *text;
    u8 pad8[3];
    u8 style, flagC, padD, flagE;
    u8 padF[9];
    s16 result;
    u8 pad1A[0x2fc - 0x1a];
    u8 scratch[0xc88 - 0x2fc];
    u32 *offsets;
    u8 *base;
    u8 padC90[0x20];
    s32 buffers[4];
} TextState;

extern HistoryState scenario_session;
extern TextState dialogue_script_state;
extern void text_configure_grid(s32, s32, s32, s32, s32, s32);
extern void dialogue_rasterize_page(u8 *, s32, void *, u8, s32, s32);
extern void dialogue_writeback_texture_range(s32, s32, s32);
extern s16 text_get_reveal_counter(void);

s32 dialogue_restore_history_buffers(void) {
    s32 pos, i;
    u32 *offsets;

    if (scenario_session.enabled) {
        offsets = dialogue_script_state.offsets + 4;
        pos = scenario_session.cursor - scenario_session.count;
        if (pos < 0) {
            pos += 40;
        }
        scenario_session.index = 0;
        for (i = 0; i < scenario_session.count - 1; i++) {
            text_configure_grid(0, 0, 22, 3, 0x4800, 1);
            dialogue_rasterize_page(
                dialogue_script_state.base + offsets[scenario_session.history[pos].id],
                dialogue_script_state.buffers[scenario_session.index],
                dialogue_script_state.scratch,
                dialogue_script_state.style,
                1,
                (u8)(scenario_session.index + 5)
            );
            dialogue_writeback_texture_range(
                dialogue_script_state.buffers[scenario_session.index],
                0x4800,
                (u8)(scenario_session.index + 5)
            );
            pos++;
            scenario_session.index++;
            if (pos >= 40) {
                pos = 0;
            }
        }
        if (--scenario_session.count >= 3) {
            scenario_session.count = 3;
        }
        if (!scenario_session.count) {
            scenario_session.index = 2;
        } else {
            if (--scenario_session.index >= 3) {
                scenario_session.index = 0;
            }
        }
        dialogue_script_state.text = dialogue_script_state.base + offsets[scenario_session.history[pos].id];
    } else {
        text_configure_grid(0, 0, 22, 3, 0x4800, 1);
    }
    dialogue_script_state.flagE = 0;
    dialogue_script_state.flagC = 0;
    dialogue_script_state.result = text_get_reveal_counter();
    return 1;
}
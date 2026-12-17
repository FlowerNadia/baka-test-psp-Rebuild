extern struct { u8 pad[48]; u8 state; u8 rest[271]; } board_scene_state;
extern void board_event_overlay_begin(u8, u8, s32), board_event_overlay_clear(void);
extern s32 board_event_overlay_tick(void);

s32 board_event_overlay_step(u8 a, s32 b, u8 c) {
    switch (board_scene_state.state) {
        case 0:
            board_event_overlay_begin(a, b, c);
            board_scene_state.state++;
            break;
        case 1:
            if (board_event_overlay_tick())
                board_scene_state.state++;
            break;
        default:
            board_event_overlay_clear();
            board_scene_state.state = 0;
            return 1;
    }
    return 0;
}

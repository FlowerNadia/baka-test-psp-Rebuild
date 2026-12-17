typedef struct {
    u8 pad[0x58];
    s16 active;
    u8 pad5a[4];
    u8 mode;
    u8 pad5f[3];
    u8 pending;
} UIState;

extern UIState system_menu_work;
extern u8 sprite_dialog_poll(void);
extern s32 input_map_poll(UIState *, s32);

u8 system_menu_poll_input(void) {
    if (system_menu_work.mode < 2 && system_menu_work.active) {
        if (!system_menu_work.pending) {
            goto call_f;
        } else {
            u8 r = sprite_dialog_poll();
            if (r == 1) {
                return 1;
            } else if (r == 2) {
                system_menu_work.pending = 0;
            }
        }
    }
    return 0;
call_f:
    return (u8)input_map_poll(&system_menu_work, 0);
}
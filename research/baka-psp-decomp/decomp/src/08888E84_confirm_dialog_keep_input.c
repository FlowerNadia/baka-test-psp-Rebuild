typedef struct StateE {
    u8 pad[0x5c];
    u8 state;
    u8 pad2[4];
    u8 result;
    u8 rest[22];
} StateE;
extern StateE system_menu_work;
extern s32 system_menu_fade_in_step(void);
extern u8 system_menu_poll_input(void);
extern s32 system_menu_fade_out_step(void);

u8 confirm_dialog_keep_input(void) {
    switch (system_menu_work.state) {
        case 0:
            if (system_menu_fade_in_step()) {
                system_menu_work.state++;
            }
            break;
        case 1:
            system_menu_work.result = system_menu_poll_input();
            if (system_menu_work.result == 2) {
                system_menu_work.state = 2;
            } else if (system_menu_work.result == 1) {
                return 1;
            }
            break;
        case 2:
            if (system_menu_fade_out_step()) {
                system_menu_work.state = 0;
                return 2;
            }
            break;
    }
    return 0;
}

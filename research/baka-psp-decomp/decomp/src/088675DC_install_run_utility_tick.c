typedef struct SaveState {
    u8 pad[4];
    u8 result, detail, message, pad7[2], state;
} SaveState;
extern SaveState *install_menu_work_ptr;
extern u8 D_80111902[];
extern u8 system_save_live[5680], game_runtime_flags[112];
extern void gamedata_install_init_params(void), install_mark_bindings_restored(s32);
extern s32 gamedata_install_start(void), gamedata_install_poll(void), gamedata_install_get_result(void), gamedata_install_get_secondary_result(void), install_bind_manifest_tick(u8), install_post_bind_ready_stub(void);

void install_run_utility_tick(void) {
    s32 state = install_menu_work_ptr->state;
    switch (state) {
    case 0: {
        u8 next;
        gamedata_install_init_params();
        next = 5;
        if (gamedata_install_start() == 1)
            next = 1;
        install_menu_work_ptr->state = next;
        break;
    }
    case 1: {
        s32 r = gamedata_install_poll();
        if (r == 1) {
            s32 a[1];
            SaveState *s = 0;
            s32 one = 0;
            s32 av = 0;
            s32 b = 0;
            s32 t;
            a[0] = gamedata_install_get_result();
            t = gamedata_install_get_secondary_result();
            av = a[0];
            b = t;
            one = 1;
            s = install_menu_work_ptr;
            switch (av) {
            case 0:
                s->message = 6;
                install_menu_work_ptr->state = 2;
                break;
            case 1:
                s->result = 5;
                install_menu_work_ptr->message = 255;
                install_menu_work_ptr->state = 0;
                break;
            default:
                if (av == (s32)D_80111902 || b == (s32)D_80111902) {
                    s->result = 7;
                    install_menu_work_ptr->detail = 1;
                    install_menu_work_ptr->message = 255;
                    install_menu_work_ptr->state = 0;
                } else if (av == 2 || b == one) {
                    s->result = 8;
                    install_menu_work_ptr->message = 108;
                    install_menu_work_ptr->state = 0;
                } else {
                    s->state = 5;
                }
                break;
            }
        } else if (r < -98) {
            install_menu_work_ptr->state = 5;
        }
        break;
    }
    case 2: {
        s32 flag = 1;
        s32 r = install_bind_manifest_tick(1);
        if (r == 1) {
            install_mark_bindings_restored(0);
            system_save_live[5628] = flag;
            game_runtime_flags[73] = flag;
            install_menu_work_ptr->message = 255;
            install_menu_work_ptr->state = 3;
        } else if (r == -1) {
            install_mark_bindings_restored(0);
            system_save_live[5628] = 0;
            game_runtime_flags[73] = flag;
            install_menu_work_ptr->state = 5;
        }
        break;
    }
    case 3:
        if (install_post_bind_ready_stub())
            install_menu_work_ptr->state = 4;
        break;
    case 4:
        install_menu_work_ptr->result = 5;
        install_menu_work_ptr->message = 255;
        install_menu_work_ptr->state = 0;
        break;
    case 5:
        install_menu_work_ptr->result = 8;
        install_menu_work_ptr->message = 107;
        install_menu_work_ptr->state = 0;
        break;
    default:
        install_menu_work_ptr->state = 0;
        break;
    }
}
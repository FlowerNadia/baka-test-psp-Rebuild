typedef struct {u8 p0[8];s32 unk8;u8 pC[32];s32 unk2C;u8 p30[2100];u8 unk864,unk865,unk866,p867[3],unk86A,p86B,unk86C,unk86D,p86E[7],unk875;} State2;
extern State2 savedata_work;
typedef struct {u8 p0[0x15FC];u8 unk15FC;u8 p15FD[2];u8 unk15FF;} Data2;
extern Data2 system_save_live;
typedef struct {u8 p[0x4A];u8 unk4A;} Data3;
extern Data3 game_runtime_flags;
typedef struct {void (*p0[5])(void);void (*unk14)(s32);void (*p18[10])(void);void (*unk40)(s32);s32 (*unk44)(void),(*unk48)(void),(*unk4C)(void);} Call2;
extern Call2 scene_api;
typedef struct {void(*p0[4])(void);void (*unk10)(s32);void (*p14[2])(void);void (*unk1C)(void);s32 (*unk20)(s32),(*unk24)(s32);} Call3;
extern Call3 fade_api;
extern s32 D_0895B478;
extern u8 D_80110321;
extern void system_save_reset_live(s32),system_save_apply_options(s32,u8),scenario_reset_session(s32),savedata_clear_load_return(void);
extern s32 savedata_get_load_return(void);
extern void install_suspend_bindings(s32),install_resume_bindings(u8);
extern s32 save_checksum_mismatch(s32,s32);
extern void save_reset_image_wrapper(void),save_resume_scene(void),save_merge_system_data(void*,s32,s32,s32);
extern s32 savedata_read_files_tick(s32),save_restore_first_slot_if_requested(s32);
extern void savedata_draw_backdrop(void);
extern s32 savedata_prepare_buffers_tick(s32);
extern void save_menu_draw_prompt(u8);
extern s32 savedata_message_tick(s32),savedata_list_files_tick(s32),savedata_check_files_and_space_tick(s32),sprite_dialog_poll(void);
extern void *libc_copy_bytes(void*,const void*,s32);

void savedata_load_flow_tick(void) {
    s32 var_16;
    s32 temp_17;
    s32 temp_17_2;
    s32 temp_18;
    u32 temp_20;
    u32 mode;
    u8 var_17;

    mode = savedata_work.unk864;
    temp_20 = (mode != 2);
    switch (savedata_work.unk865) {
    case 0:
        if (savedata_prepare_buffers_tick(1) != 0) {
            install_suspend_bindings(1);
            savedata_work.unk865 = 1;
        }
        goto block_108;
    case 1:
        if (temp_20 != 0) {
            if (fade_api.unk20(0x10) != 0) {
                game_runtime_flags.unk4A = 0;
                savedata_work.unk865 = 2;
            }
        } else {
            fade_api.unk10(0);
            savedata_work.unk865 = 2;
        }
        goto block_108;
    case 2:
        if (temp_20 == 0) {
            temp_20 = 1;
        } else if (savedata_work.unk875 != 0xD) {
            savedata_work.unk875 = 0xD;
            temp_20 = 0;
        } else {
            temp_20 = sprite_dialog_poll();
        }
        if (temp_20 == 1) {
            savedata_work.unk875 = 6;
            savedata_work.unk865 = 3;
        } else if (temp_20 == 2) {
            if (D_0895B478 != 0) {
                savedata_work.unk875 = 0x1C;
                savedata_work.unk865 = 9;
            } else {
                savedata_work.unk875 = 0xFF;
                savedata_work.unk865 = 0xC;
            }
        }
        goto block_108;
    case 3:
        var_16 = savedata_list_files_tick(mode);
        switch (var_16) {
        case 2:
            if ((temp_20 != 0) && (D_0895B478 != 0)) {
                savedata_work.unk875 = 0x1B;
                savedata_work.unk865 = 9;
            } else {
                savedata_work.unk875 = 0xFF;
                savedata_work.unk865 = 0xC;
            }
            break;
        case 3:
            save_reset_image_wrapper();
            savedata_work.unk865 = 4;
            break;
        case -1:
            savedata_work.unk2C = 0x67;
            /* fallthrough */
        case -99:
            savedata_work.unk875 = 0xFF;
            savedata_work.unk865 = 0xB;
            savedata_work.unk866 = 8;
            break;
        }
        goto block_108;
    case 4:
        var_16 = savedata_check_files_and_space_tick(mode);
        switch(var_16) {
        case -3:case 1:savedata_work.unk875=11;savedata_work.unk865=5;break;
        case -99: savedata_work.unk875=255;savedata_work.unk865=11;savedata_work.unk866=8;break;
        case -2:savedata_work.unk875=255;savedata_work.unk865=11;savedata_work.unk866=8;savedata_work.unk2C=102;break;
        case -4:savedata_work.unk875=15;savedata_work.unk865=7;savedata_work.unk866=8;break;
        case -1:case 0:break;
        }
        goto block_108;
    case 5:
        temp_20 = savedata_read_files_tick(temp_20);
        if(temp_20 == 1){savedata_work.unk865=6;}
        else if(temp_20 == -1 || temp_20 == -99){savedata_work.unk875=255;savedata_work.unk865=11;savedata_work.unk866=8;}
        goto block_108;
    case 6:
        temp_17 = save_restore_first_slot_if_requested(temp_20);
        if ((temp_17 + save_checksum_mismatch(savedata_work.unk8, 0x1FFE)) == 0) {
            temp_17_2 = scene_api.unk4C();
            if ((savedata_get_load_return() != 0) && ((temp_17_2 == 0xC) || (temp_17_2 == 8))) {
                save_merge_system_data(&system_save_live, savedata_work.unk8, 0, 0);
            } else {
                if (temp_20 == 0) {
                    if(scene_api.unk44() == 0xF) save_merge_system_data(&system_save_live, savedata_work.unk8, 0, 0);
                    else save_merge_system_data(&system_save_live, savedata_work.unk8, 1, 1);
                } else save_merge_system_data(&system_save_live, savedata_work.unk8, 1, 0);
                if (temp_20 == 0) {
                    system_save_apply_options(0, 0U);
                } else {
                    system_save_apply_options(1, savedata_work.unk86C);
                    system_save_live.unk15FC = savedata_work.unk86D;
                }
            }
            if (temp_20 != 0) {
                game_runtime_flags.unk4A = 1;
            }
            savedata_work.unk865 = 0xC;
        } else {
            savedata_work.unk875 = 0x10;
            savedata_work.unk865 = 7;
            savedata_work.unk866 = 8;
        }
        goto block_108;
    case 7:
        var_16 = sprite_dialog_poll();
        if (var_16 == 1) {
            savedata_work.unk875 = 0xFF;
            savedata_work.unk865 = savedata_work.unk866;
        } else if (var_16 == 2) {
            savedata_work.unk875 = 6;
            savedata_work.unk865 = 3;
        }
        goto block_108;
    case 8:
        if (savedata_work.unk875 != 0x15) {
            savedata_work.unk875 = 0x15;
            var_16 = 0;
        } else {
            var_16 = sprite_dialog_poll();
        }
        if (var_16 == 1) {
            savedata_work.unk875 = 0xFF;
            savedata_work.unk865 = 0xC;
        } else if (var_16 == 2) {
            savedata_work.unk875 = 6;
            savedata_work.unk865 = 3;
        }
        goto block_108;
    case 9:
        var_16 = sprite_dialog_poll();
        if (var_16 == 1) {
            libc_copy_bytes(&game_runtime_flags.p[0x18], &system_save_live.p0[0x15F4], 0x28);
            system_save_reset_live(0);
            scenario_reset_session(0);
            libc_copy_bytes(&system_save_live.p0[0x15F4], &game_runtime_flags.p[0x18], 0x28);
            savedata_work.unk86A = 1;
            savedata_work.unk875 = 0xFF;
            savedata_work.unk865 = 0xC;
        } else if (var_16 == 2) {
            savedata_work.unk875 = 0x14;
            savedata_work.unk865 = 0xA;
        }
        goto block_108;
    case 10:
        var_16 = sprite_dialog_poll();
        if (var_16 == 1) {
            savedata_work.unk875 = 0xFF;
            savedata_work.unk865 = 0xC;
        } else if (var_16 == 2) {
            savedata_work.unk875 = 0xFF;
            savedata_work.unk865 = 2;
        }
        goto block_108;
    case 11:
        if (savedata_message_tick(savedata_work.unk2C) != 0) {
            savedata_work.unk865 = savedata_work.unk866;
            if (savedata_work.unk2C == (s32)&D_80110321) {
                var_17 = 0x13;
                if (scene_api.unk4C() == 2) {
                    var_17 = 0x15;
                }
                savedata_work.unk875 = var_17;
                savedata_work.unk865 = 7;
                savedata_work.unk866 = 0xC;
            }
        }
        goto block_108;
    case 12:
        if (temp_20 != 0) {
            if (fade_api.unk24(0x10) != 0) {
                savedata_work.unk865 = 0xD;
            }
        } else {
            fade_api.unk1C();
            savedata_work.unk865 = 0xD;
        }
        goto block_108;
    case 13:
        install_resume_bindings(1);
        var_16 = scene_api.unk44();
        temp_18 = scene_api.unk4C();
        if (scene_api.unk48() == 9) {
            if (temp_18 == 2) {
                scene_api.unk40(2);
            } else if (temp_18 == 1) {
                var_16 = 2;
            } else if ((savedata_get_load_return() != 0) && ((temp_18 == 0xC) || (temp_18 == 8))) {
                var_16 = temp_18;
                savedata_clear_load_return();
            }
            scene_api.unk14(var_16);
            goto done;
        }
        system_save_live.unk15FF = 0;
        save_resume_scene();
        goto done;
    }
block_108:
        if (0 < savedata_work.unk865) {
            savedata_draw_backdrop();
        }
        if ((s32) savedata_work.unk875 < 0x25) {
            save_menu_draw_prompt(savedata_work.unk875);
        }

done:;
}

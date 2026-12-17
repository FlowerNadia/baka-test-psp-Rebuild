typedef struct MenuState {u8 f0;u8 f1;u8 pad2[3];u8 f5;u8 f6;u8 f7;u8 pad8[2];s16 fA;u8 pad12[2];u8 fE;u8 pad15[2];u8 f11;u8 pad18[2];s16 f14;u8 pad22[6];u8 f1C;u8 pad29[3];u8 f20;u8 pad33[3];u8 f24;u8 f25;u8 pad38[486];u8 f20C;u8 pad525[7];u8 f214;u8 pad533[7];s16 f21C;s16 f21E;u8 pad544[20];u8* f234;u8 pad568[16];u8 f248;u8 pad585[7];u8 f250;u8 pad593[7];s16 f258;s16 f25A;u8 pad604[20];u8* f270;u8 pad628[26];s16 f28E;s16 f290;s16 f292;u8 pad660[5];u8 f299;u8 f29A;}MenuState;
extern char D_000FA800[];
extern MenuState D_08B0FEF8;extern u8 board_player_table[];extern s32 board_scene_state;extern void *game_heap_api[];
#define FIELD(T,O) (*(T*)(D_08B0FEF8+(O)))
extern s32 battle_step_pulse_phase();
extern s32 battle_step_portrait_crossfade();
extern s32 battle_tick_damage_display();
extern s32 board_load_paired_character_textures_step();
extern s32 board_load_sprite_pack14_step();
extern s32 battle_init_entrances();
extern s32 battle_fade_in_step();
extern s32 board_play_voice_unless_skipping();
extern s32 battle_init_strip_particles();
extern s32 battle_step_fighter_entrance();
extern s32 battle_step_intro_reveal();
extern s32 battle_set_pose_pair();
extern s32 battle_step_intro_fade();
extern s32 battle_roll_attacker();
extern u8* battle_get_fighter();
extern u8* items_get_or_default();
extern s32 battle_step_displayed_points();
extern s32 battle_step_popup_scale();
extern s32 battle_step_non_damage_banner();
extern s32 battle_step_strip_particles();
extern s32 battle_step_pose_animation();
extern s32 battle_fade_particle_strip();
extern s32 battle_step_sway();
extern s32 board_finish_voice_if_ready();
extern s32 battle_begin_outcome();
extern s32 battle_resolve_attack();
extern s32 battle_step_defender_arc();
extern s32 battle_step_hit_motion();
extern s32 battle_step_outcome4_motion();
extern s32 battle_start_portrait_crossfade();
extern s32 battle_recenter_fighters();
extern s32 battle_select_next_attacker();
extern s32 battle_step_knockout_motion();
extern s32 battle_get_result();
extern s32 battle_step_result_layout();
extern s32 battle_fade_out_step();
extern s32 board_player_set_battle_points();
extern s32 battle_clear_state();
s32 battle_step(void) {
    s16 temp_4_4;
    s16 temp_4_5;
    s16 temp_4_6;
    s16 temp_4_7;
    s16 temp_5_2;
    s16 temp_5_3;
    s32 temp_16;
    s32 temp_18_2;
    s32 temp_18_4;
    s32 temp_18_5;
    s32 temp_2;
    s32 temp_2_2;
    s32 temp_2_3;
    s32 temp_2_4;
    s32 temp_4;
    s32 temp_4_3;
    s32 temp_5;
    s32 var_18;
    s32 var_18_2;
    s32 var_18_3;
    s32 var_4_2;
    s32 var_4_3;
    s32 var_4_4;
    s32 var_4_5;
    s32 var_4_6;
    s32 var_4_7;
    s32 var_4_8;
    s32 var_4_9;
    s32 var_5;
    s32 var_5_2;
    u8 temp_18;
    u8 temp_18_3;
    s32 temp_4_2;
    u8 temp_6;
    s32 var_4;

    u8 nextState;
    switch (D_08B0FEF8.f0) {                  /* switch 1 */
        case 0:                                     /* switch 1 */
            nextState=1;
            board_scene_state = ((s32(*)(u32,s32))game_heap_api[1])((u32)D_000FA800,1);
            D_08B0FEF8.f0 = nextState;
            goto block_100;
        case 1:                                     /* switch 1 */
            if (board_load_paired_character_textures_step(D_08B0FEF8.f20C, D_08B0FEF8.f248) != 0) {
                D_08B0FEF8.f0 = 2;
            }
            goto block_100;
        case 2:                                     /* switch 1 */
            if (board_load_sprite_pack14_step() != 0) {
                D_08B0FEF8.f0 = 3;
            }
            goto block_100;
        case 3:                                     /* switch 1 */
            D_08B0FEF8.f1 = 1;
            battle_init_entrances();
            D_08B0FEF8.f0 = 4;
            goto block_100;
        case 4:                                     /* switch 1 */
            if (battle_fade_in_step() != 0) {
                board_play_voice_unless_skipping(0x32, D_08B0FEF8.f234[9]);
                battle_init_strip_particles();
                D_08B0FEF8.fE = 1;
                D_08B0FEF8.f214 = 1;
                D_08B0FEF8.f0 = 6;
            }
            goto block_100;
        case 6:                                     /* switch 1 */
            if (battle_step_fighter_entrance(0) != 0) {
                D_08B0FEF8.f214 = 0;
                D_08B0FEF8.f250 = 1;
                D_08B0FEF8.f0 = 7;
            }
            goto block_100;
        case 7:                                     /* switch 1 */
            if (battle_step_fighter_entrance(1) != 0) {
                D_08B0FEF8.f250 = 0;
                D_08B0FEF8.f0 = 8;
            }
            goto block_100;
        case 8:                                     /* switch 1 */
            temp_2 = battle_step_intro_reveal();
            temp_5_2 = ++D_08B0FEF8.fA;
            var_4_2 = temp_2 & 0xFF;
            if (temp_5_2 >= 0x46) {
                D_08B0FEF8.fA = 0x46;
                var_4_2 = (var_4_2 + 1) & 0xFF;
            }
            if (var_4_2 >= 2) {
                D_08B0FEF8.fA = 0;
                battle_set_pose_pair(0x18E, 0x18E);
                D_08B0FEF8.f0 = 9;
            }
            goto block_100;
        case 9:                                     /* switch 1 */
            temp_2_2 = battle_step_intro_fade();
            temp_5_3 = ++D_08B0FEF8.fA;
            var_5 = temp_5_3 < 0x46;
            var_4_3 = temp_2_2 & 0xFF;
            if (var_5 == 0) {
                var_5 = 0x46;
                D_08B0FEF8.fA = 0x46;
                var_4_3 = (var_4_3 + 1) & 0xFF;
            }
            if (var_4_3 >= 2) {
                D_08B0FEF8.f290 = 0xFF;
                D_08B0FEF8.f28E = 0;
                D_08B0FEF8.fA = 0;
                D_08B0FEF8.f25 = 1;
                D_08B0FEF8.f24 = 1;
                D_08B0FEF8.f5 = battle_roll_attacker();
                D_08B0FEF8.f20 = (u8) D_08B0FEF8.f20C;
                temp_18 = D_08B0FEF8.f20;
                temp_6 = *battle_get_fighter(D_08B0FEF8.f5);
                if (temp_18 == temp_6) {
                    board_play_voice_unless_skipping(0x34, items_get_or_default(board_player_table, D_08B0FEF8.f20)[9]);
                } else {
                    board_play_voice_unless_skipping(0x35, items_get_or_default(board_player_table, D_08B0FEF8.f20)[9]);
                }
                D_08B0FEF8.f0 = 0xA;
            }
            goto block_100;
        case 10:                                    /* switch 1 */
            battle_step_displayed_points();
            battle_step_popup_scale();
            battle_step_non_damage_banner();
            battle_step_strip_particles();
            battle_step_pose_animation();
            battle_fade_particle_strip(1);
            D_08B0FEF8.f11 = (u8) (D_08B0FEF8.f11 + battle_step_sway());
            temp_4_3 = (s32) D_08B0FEF8.f11 < 6;
            if ((temp_4_3 == 0) && (board_finish_voice_if_ready() != 0)) {
                D_08B0FEF8.f11 = 0U;
                D_08B0FEF8.f0 = battle_begin_outcome(battle_resolve_attack());
            }
            goto block_100;
        case 11:                                    /* switch 1 */
            temp_4_4 = ++D_08B0FEF8.fA;
            var_4_4 = temp_4_4 < 0x32;
            var_18 = 0;
            if (var_4_4 == 0) {
                var_4_4 = 0x32;
                D_08B0FEF8.fA = 0x32;
                var_18 = 1;
            }
            if (((var_18 + board_finish_voice_if_ready()) & 0xFF) >= 2) {
                D_08B0FEF8.fA = 0;
                D_08B0FEF8.f25 = 1;
                D_08B0FEF8.f0 = 0x10;
            }
            battle_step_non_damage_banner();
            battle_step_popup_scale();
            battle_fade_particle_strip(0);
            goto block_100;
        case 12:                                    /* switch 1 */
            var_18_2 = 0;
            if (battle_step_defender_arc() != 0) {
                var_18_2 = 1;
            }
            temp_4_5 = ++D_08B0FEF8.fA;
            if (temp_4_5 >= 0x32) {
                D_08B0FEF8.fA = 0x32;
                var_18_2 = (var_18_2 + 1) & 0xFF;
            }
            var_4_5 = ((var_18_2 + board_finish_voice_if_ready()) & 0xFF) < 3;
            if (var_4_5 == 0) {
                D_08B0FEF8.f292 = 0;
                var_4_5 = 1;
                D_08B0FEF8.fA = 0;
                D_08B0FEF8.f25 = 1;
                D_08B0FEF8.f0 = 0x10;
            }
            battle_step_non_damage_banner();
            battle_step_popup_scale();
            battle_fade_particle_strip(0);
            goto block_100;
        case 13:                                    /* switch 1 */
            if ((battle_step_hit_motion() != 0) && (board_finish_voice_if_ready() != 0)) {
                D_08B0FEF8.f1C = 0;
                D_08B0FEF8.f0 = 0xF;
            }
            battle_step_strip_particles();
            battle_step_sway();
            battle_step_displayed_points();
            battle_step_pose_animation();
            battle_fade_particle_strip(0);
            goto block_100;
        case 14:                                    /* switch 1 */
            if ((battle_step_outcome4_motion() != 0) && (board_finish_voice_if_ready() != 0)) {
                D_08B0FEF8.f1C = 0;
                battle_start_portrait_crossfade(1, 1);
                D_08B0FEF8.f0 = 0xF;
            }
            battle_step_strip_particles();
            battle_step_sway();
            battle_step_displayed_points();
            battle_step_pose_animation();
            battle_fade_particle_strip(0);
            goto block_100;
        case 15:                                    /* switch 1 */
            temp_18_2 = battle_recenter_fighters() & 0xFF;
            if (((temp_18_2 + battle_step_displayed_points()) & 0xFF) >= 2) {
                D_08B0FEF8.f0 = 0x10;
            }
            battle_step_strip_particles();
            battle_step_sway();
            battle_step_pose_animation();
            goto block_100;
        case 16:                                    /* switch 1 */
            if (D_08B0FEF8.f25A == 0 || D_08B0FEF8.f21E == 0) { D_08B0FEF8.f0=0x12; } else {
                    if ((s32) D_08B0FEF8.f7 >= (s32) D_08B0FEF8.f6) {
                        D_08B0FEF8.f25 = 0;
                        D_08B0FEF8.f0 = 0x11;
                    } else {
                        battle_select_next_attacker();
                        temp_18_3 = D_08B0FEF8.f20;
                        if (temp_18_3 == *battle_get_fighter(D_08B0FEF8.f5)) {
                            board_play_voice_unless_skipping(0x34, items_get_or_default(board_player_table, D_08B0FEF8.f20)[9]);
                        } else {
                            board_play_voice_unless_skipping(0x35, items_get_or_default(board_player_table, D_08B0FEF8.f20)[9]);
                        }
                        D_08B0FEF8.f7 = (u8) (D_08B0FEF8.f7 + 1);
                        D_08B0FEF8.f24 = 1;
                        D_08B0FEF8.f25 = 1;
                        D_08B0FEF8.f0 = 0xA;
                        battle_set_pose_pair(0x18E, 0x18E);
                    }
            }
            battle_init_strip_particles();
            battle_step_displayed_points();
            battle_step_popup_scale();
            battle_step_strip_particles();
            battle_step_pose_animation();
            goto block_100;
        case 17:                                    /* switch 1 */
            temp_18_4 = battle_recenter_fighters() & 0xFF;
            var_4_6 = ((temp_18_4 + battle_step_displayed_points()) & 0xFF) < 2;
            if (var_4_6 == 0) {
                D_08B0FEF8.f14 = 0;
                battle_set_pose_pair(0x192, 0x192);
                var_4_6 = 0x13;
                D_08B0FEF8.f0 = 0x13;
            }
            battle_step_popup_scale();
            battle_step_strip_particles();
            battle_step_pose_animation();
            goto block_100;
        case 18:                                    /* switch 1 */
            temp_18_5 = battle_step_knockout_motion() & 0xFF;
            var_4_7 = ((temp_18_5 + battle_step_displayed_points()) & 0xFF) < 2;
            if (var_4_7 == 0) {
                D_08B0FEF8.f25 = 0;
                var_4_7 = 0x13;
                D_08B0FEF8.f14 = 0;
                D_08B0FEF8.f0 = 0x13;
            }
            battle_step_popup_scale();
            battle_step_non_damage_banner();
            goto block_100;
        case 19:                                    /* switch 1 */
            temp_4_6 = ++D_08B0FEF8.fA;
            var_4_8 = temp_4_6 < 0x3C;
            if (var_4_8 == 0) {
                D_08B0FEF8.fA = 0;
                temp_2_3 = battle_get_result();
                if (temp_2_3 == 1) {
                    battle_start_portrait_crossfade(4, 5);
                    battle_set_pose_pair(0x191, 0x193);
                } else if (temp_2_3 == 2) {
                    battle_start_portrait_crossfade(5, 4);
                    battle_set_pose_pair(0x193, 0x191);
                } else {
                    battle_start_portrait_crossfade(0, 0);
                    battle_set_pose_pair(0x192, 0x192);
                }
                var_4_8 = 1;
                var_5_2 = 0x14;
                D_08B0FEF8.f299 = 1U;
                D_08B0FEF8.f0 = 0x14;
            }
            battle_step_displayed_points();
            battle_step_popup_scale();
            battle_step_strip_particles();
            battle_step_pose_animation();
            battle_step_non_damage_banner();
            goto block_100;
        case 20:                                    /* switch 1 */
            if (battle_step_result_layout() != 0) {
                temp_2_4 = battle_get_result();
                switch (temp_2_4) {                 /* switch 2; irregular */
                case 1:                             /* switch 2 */
                    board_play_voice_unless_skipping(0x3D, D_08B0FEF8.f234[9]);
                    break;
                case 3:                             /* switch 2 */
                    board_play_voice_unless_skipping(0x3F, D_08B0FEF8.f234[9]);
                    break;
                case 2:                             /* switch 2 */
                    board_play_voice_unless_skipping(0x3E, D_08B0FEF8.f234[9]);
                    break;
                }
                D_08B0FEF8.f0 = 0x15;
            }
            goto block_100;
        case 21:                                    /* switch 1 */
            temp_4_7 = ++D_08B0FEF8.fA;
            var_4_9 = temp_4_7 < 0xB4;
            var_18_3 = 0;
            if (var_4_9 == 0) {
                var_4_9 = 0xB4;
                D_08B0FEF8.fA = 0xB4;
                var_18_3 = 1;
            }
            if (((var_18_3 + board_finish_voice_if_ready()) & 0xFF) >= 2) {
                D_08B0FEF8.f0 = 0x16;
            }
            goto block_100;
        case 22:                                    /* switch 1 */
            if (battle_fade_out_step() != 0) {
                D_08B0FEF8.f0 = 0x17;
            }
            goto block_100;
    default:
    case 5:                                         /* switch 1 */
        if (board_scene_state != 0) {
            ((void(*)(s32))game_heap_api[3])(board_scene_state);
            board_scene_state = 0;
        }
        board_player_set_battle_points(D_08B0FEF8.f234, D_08B0FEF8.f21C & 0xFFFF);
        board_player_set_battle_points(D_08B0FEF8.f270, D_08B0FEF8.f258 & 0xFFFF);
        temp_16 = battle_get_result();
        battle_clear_state();
        return temp_16;
    }
block_100:
            battle_step_pulse_phase();
            battle_step_portrait_crossfade();
            var_4 = D_08B0FEF8.f299;
            if (var_4 != 0) {
                temp_4_2 = D_08B0FEF8.f29A + 4;
                D_08B0FEF8.f29A = temp_4_2;
                var_4 = (temp_4_2 & 0xFF) < 0x80;
                if (var_4 == 0) {
                    var_4 = D_08B0FEF8.f29A - 0x80;
                    D_08B0FEF8.f29A = var_4;
                }
            }
            battle_tick_damage_display();
            return 0;

}

typedef struct {s32 a;u8 b[4];u8 c[4];s32 d,e;f32 f,g;s32 h,i,j;} R47;
extern u8 board_scene_state[],board_player_table[];
extern R47*items_get_or_default(void*,u8);
extern s32 board_cpu_delay_elapsed(s32),board_tile_menu_poll_input(s32),board_can_buy_out_tile(void),board_can_challenge_owner(void),board_cpu_choose_opponent_tile_action(R47*);
extern void sound_play_rotating_effect(u8);
u8 board_opponent_tile_choice_tick(void) {
u8 id=board_scene_state[0x46];u8 *p=board_scene_state+0x88;R47 r=*items_get_or_default(board_player_table,id);
if(r.c[0]==1) {
if(board_cpu_delay_elapsed(30)) {
s32 v=board_cpu_choose_opponent_tile_action(&r);
if(v==0){p[2]=0;sound_play_rotating_effect(0);return 1;}
if(v==1){p[2]=1;sound_play_rotating_effect(0);return 1;}
p[2]=2;sound_play_rotating_effect(1);return 1;
}
goto fail;
}
if(board_tile_menu_poll_input(3)) {
u8 v=p[2];
if(v==0){if(board_can_buy_out_tile()){sound_play_rotating_effect(0);return 1;}sound_play_rotating_effect(3);return 0;}
else if(v==1){if(board_can_challenge_owner()){sound_play_rotating_effect(0);return 1;}sound_play_rotating_effect(3);return 0;}
else if(v==2){sound_play_rotating_effect(1);return 1;}
else if(v==0xf0){sound_play_rotating_effect(0);return 1;}
}
fail:return 0;
}
typedef struct {s32 a,b; u8 mode; u8 pad[11]; f32 x,y; s32 c,d,e;} Rec38;
extern u8 board_player_table[],board_scene_state[],board_card_target_state[];
extern s32 (*pad_api[])(s32);
Rec38 *items_get_or_default(void*,u8);
u8 *board_get_turn_info(void);
void board_motion_step(void*);
s32 board_cpu_delay_elapsed(s32);
void sound_play_rotating_effect(s32);
void board_card_target_cycle(s32);
s32 board_player_has_any_flags(void*,s32);
void board_camera_pan_to(s32,s16,s16);
s32 board_card_target_handle_input(void) {
 u8 *state=board_get_turn_info();
 Rec38 r=*items_get_or_default(board_player_table,state[2]);
 s32 a=pad_api[4](0), b=pad_api[3](0), result=0;
 board_motion_step(board_scene_state+0xA8);
 if(r.mode==1) {
 if(board_cpu_delay_elapsed(60)) {
 if(board_card_target_state[5]==board_card_target_state[6]) {sound_play_rotating_effect(0); result=1;}
 else board_card_target_cycle(1);
 }
 } else if(b&16) board_card_target_cycle(-1);
 else if(b&64) board_card_target_cycle(1);
 else if(a&0x2000) {
 if(board_player_has_any_flags(items_get_or_default(board_player_table,board_card_target_state[5]),1)) {sound_play_rotating_effect(0);result=1;}
 else sound_play_rotating_effect(3);
 } else if(a&0x4000) {sound_play_rotating_effect(1);result=2;board_camera_pan_to(30,(s16)r.x,(s16)r.y);}
 return result;
}
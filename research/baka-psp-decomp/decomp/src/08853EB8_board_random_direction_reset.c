/* identical to board_card_target_clear (matched), with its names changed by decompdecomp */
extern u8 board_random_direction_state[],board_scene_state[],board_player_table[],board_group_change_state[];
extern void memset(void*,s32,s32),sound_play_rotating_effect(s32),board_camera_pan_to_player(s32),cursor_step_wrap(void*,s8,u8,s32);
extern s32 items_get_or_default(void*,u8),board_find_group_owner(s32);
void board_random_direction_reset(void){memset(board_random_direction_state,0,8);}
void board_card_target_set_auto_goal(s32 a){board_random_direction_state[6]=(u8)(a&255);}
void board_card_target_cycle(s8 a){sound_play_rotating_effect(2);cursor_step_wrap(board_random_direction_state+5,a,board_scene_state[0x44],1);board_camera_pan_to_player(items_get_or_default(board_player_table,board_random_direction_state[5]));}
void board_detect_group_changes(void){s32 i=0;u8 *p=board_group_change_state;do{p[0x14]=0;if(p[0xC]==0 && board_find_group_owner(i&255)!=255)p[0x14]=1;else if(p[0xC]!=0 && board_find_group_owner(i&255)==255)p[0x14]=2;i++;p=board_group_change_state+i;}while(i<7);}

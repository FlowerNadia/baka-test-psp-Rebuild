extern u8 board_scene_state[];
extern s32 board_select_music_id(void),sprite_dialog_poll(void),audio_channel0_transition_step_default(s32,s32,s32),screenshot_tick_wrapper(void);
extern void game_set_next_scene(u16,u16,u16,u16),board_save_to_scenario_session(void),sprite_dialog_open(s32,s32,s32,s32),blc_release(void),board_reset_scene(void),screenshot_reset(void),screenshot_clear_state(void);
void board_options_dispatch(void){
 s32 r;
 switch(board_scene_state[0x1f]){
 case 0: game_set_next_scene(board_select_music_id(),65535,65535,65535); board_scene_state[0x2c]=7;break;
 case 1:board_save_to_scenario_session();board_scene_state[0x2c]=4;break;
 case 2:board_scene_state[0x1a]=1;board_scene_state[0x2c]=5;break;
 case 3:
 if(board_scene_state[0x26]){
 r=sprite_dialog_poll();
 if(r==1){board_scene_state[0x2c]=2;board_scene_state[0x26]=0;board_scene_state[0x2f]=0;}
 else if(r==2){board_scene_state[0x2c]=25;board_scene_state[0x26]=0;board_scene_state[0x2f]=0;}
 }else{board_scene_state[0x26]=1;sprite_dialog_open(0,2,255,14);}
 break;
 case 4:
 if(board_scene_state[0x26]){
 r=sprite_dialog_poll();
 if(r==1){board_scene_state[0x26]=0;board_scene_state[0x32]=1;}
 else if(r==2){board_scene_state[0x2c]=25;board_scene_state[0x26]=0;board_scene_state[0x2f]=0;}
 }else if(board_scene_state[0x32]){
 if(audio_channel0_transition_step_default(65535,1,255)){
 board_scene_state[0x13]=0;blc_release();board_scene_state[0x32]=0;board_reset_scene();
 }
 }else {board_scene_state[0x26]=1;sprite_dialog_open(49,2,255,14);}
 break;
 case 5:
 if(board_scene_state[0x31]){
 if(screenshot_tick_wrapper()){board_scene_state[0x31]=0;screenshot_reset();board_scene_state[0x2f]=0;}
 }else{screenshot_clear_state();board_scene_state[0x31]=1;}
 break;
 default:board_scene_state[0x2c]=25;break;
 }
}
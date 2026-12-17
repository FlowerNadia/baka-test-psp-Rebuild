typedef struct {s32 a,b;u8 type,pad[3];s32 c,d;f32 x,y;s32 e,f,g;} RecFD;
extern u8 board_scene_state[],board_player_table[];
extern RecFD *items_get_or_default(void*,u8);
extern s32 board_cpu_delay_elapsed(s32),board_tile_menu_poll_input(s32),board_cpu_should_acquire_equipment(u8);
extern void sound_play_rotating_effect(u8);
u8 board_equipment_choice_tick(void){
 u8 id=board_scene_state[0x46];RecFD r;u8 *p=board_scene_state+0x88;
 r=*items_get_or_default(board_player_table,id);
 if(r.type==1){
 if(board_cpu_delay_elapsed(30)){
 if(board_cpu_should_acquire_equipment(board_scene_state[0x46])==1){p[2]=0;sound_play_rotating_effect(0);return 1;}
 p[2]=1;sound_play_rotating_effect(1);return 1;
 }
 }else if(board_tile_menu_poll_input(2)){
 {u8 v=p[2]; if(v==0)sound_play_rotating_effect(0); else if(v==1)sound_play_rotating_effect(1);else if(v==240)sound_play_rotating_effect(0);}
 return 1;
 }
 return 0;
}

extern void (*pad_api[])(s32);
extern u8 setup_scene_state[];
extern s32 setup_player_count_input_tick(void),setup_character_input_tick(void),setup_stage_input_tick(void),setup_end_condition_input_tick(void),setup_turn_order_tick(void),setup_transition_panels_tick(void),sprite_dialog_poll(void);
extern void sprite_dialog_open(s32,s32,s32,s32),setup_undo_character(void),setup_commit_selections(void);
void setup_step_panels(void){
 s32 state,r;u8 next;
 pad_api[4](0);pad_api[3](0);pad_api[5](0);
 state=setup_scene_state[1];
 switch(state){
 case 1:if(setup_player_count_input_tick()){setup_scene_state[9]=setup_scene_state[1];setup_scene_state[1]++;}break;
 case 3:if(setup_character_input_tick()){setup_scene_state[9]=setup_scene_state[1];setup_scene_state[1]++;}break;
 case 5:setup_scene_state[1]++;break;
 case 6:if(setup_stage_input_tick())setup_scene_state[1]++;break;
 case 8:if(setup_end_condition_input_tick())setup_scene_state[1]=10;break;
 case 13:if(setup_turn_order_tick())setup_scene_state[1]++;break;
 case 0:case 2:case 4:case 7:case 9:case 12:
 if(setup_transition_panels_tick()){if(setup_scene_state[3]==1)next=setup_scene_state[1]-1;else next=setup_scene_state[1]+1;setup_scene_state[1]=next;setup_scene_state[3]=0;}break;
 case 10:sprite_dialog_open(5,2,255,10);setup_scene_state[1]++;break;
 case 11:r=sprite_dialog_poll();if(r==1){if(setup_scene_state[4]==0)setup_scene_state[1]=14;else if(setup_scene_state[4]==1)setup_scene_state[1]++;}else if(r==2){if(setup_scene_state[4]==0){setup_scene_state[1]=3;setup_undo_character();}else if(setup_scene_state[4]==1)setup_scene_state[1]=8;}break;
 case 14:setup_commit_selections();setup_scene_state[1]++;break;
 default:setup_scene_state[0]=4;setup_scene_state[1]=0;break;
 }
}
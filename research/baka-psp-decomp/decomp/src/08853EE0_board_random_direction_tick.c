typedef struct {u8 a,b,id;} Current;
typedef struct {u8 state,active,pad[2];s8 count,timer;u8 fade,pad7;} Work;
typedef struct {u8 pad[0x14];s32 (*set)(s32);s32 (*random)(s32);u8 pad1C[0x34];s32 (*query)(void);} Api;
extern Api D_0893C00C;extern Work board_random_direction_state;extern u8 board_event_overlay_state[],board_player_table[];
extern Current *board_get_turn_info(void);extern void *items_get_or_default(void*,u8);
extern void board_player_set_visual_state(void*,s32),sound_play_effect_slot7(s32),board_random_direction_reset(void),board_pick_neighbor_slot(u8,u8),board_player_set_direction_pose(void*),sound_play_rotating_effect(s32);
extern s32 blc_entry_has_anim_result(u8),board_collect_entity_neighbors(void*);
s32 board_random_direction_tick(void){
 Current *current=board_get_turn_info();void *item=items_get_or_default(board_player_table,current->id);
 switch((s32)board_random_direction_state.state){
 case 0:board_event_overlay_state[1]=1;board_player_set_visual_state(item,4);board_random_direction_state.count=D_0893C00C.random(8)+3;sound_play_effect_slot7(28);board_random_direction_state.state=1;break;
 case 1:if(blc_entry_has_anim_result(board_get_turn_info()->id)){board_random_direction_state.state=2;board_random_direction_state.timer=20;}break;
 case 2:if(++board_random_direction_state.timer>=20){s32 n=board_collect_entity_neighbors(item);u8 id;board_pick_neighbor_slot(board_get_turn_info()->id,(u8)(board_random_direction_state.count%n));board_random_direction_state.active=1;board_random_direction_state.timer=0;board_player_set_direction_pose(item);if(--board_random_direction_state.count<=0){D_0893C00C.set(D_0893C00C.query());id=board_get_turn_info()->id;board_pick_neighbor_slot(id,(u8)D_0893C00C.random(n));sound_play_rotating_effect(0);board_random_direction_state.state=3;}else sound_play_rotating_effect(2);}break;
 case 3:board_random_direction_state.fade+=4;if(board_random_direction_state.fade>=64){board_random_direction_state.fade=64;board_random_direction_state.state=4;}break;
 default:board_player_set_visual_state(item,0);board_event_overlay_state[1]=0;board_random_direction_reset();return 1;
 }return 0;
}

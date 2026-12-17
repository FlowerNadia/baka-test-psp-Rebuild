extern s16 board_cpu_matchup_modifiers[][12];
extern u8 board_player_table[],board_cpu_state[];
typedef struct {u8 pad0[0x28];u8 flag;u8 pad29[0x3c-0x29];u16 counter;u8 pad3e[7];u8 index;u8 pad46[6];s32 handle;} State;
extern State board_scene_state;
extern s32 (*pad_api[])(s32);
extern u8 *board_get_turn_info(void),*items_get_or_default(void*,u8);
extern void board_cpu_card_plan_init(s32,s32),board_cpu_prediction_reset(void*),board_player_set_cpu_control(void*,s32);
s32 board_cpu_matchup_modifier(s32 a,s32 b){s32 x=a&255,y=b&255;if(x<9&&y<9)return board_cpu_matchup_modifiers[y][x];return 0;}
s32 board_current_player_is_cpu(void){u8 *p=board_get_turn_info();p=items_get_or_default(board_player_table,p[2]);if(p[8]==1)return 1;return 0;}
void board_cpu_turn_init(s32 a){a&=255;board_cpu_state[0]=0;board_cpu_state[1]=0;board_cpu_state[2]=0;board_cpu_state[3]=255;board_cpu_state[4]=0;board_cpu_card_plan_init(board_scene_state.handle,a);board_cpu_prediction_reset(board_cpu_state+12);}
void board_delegation_cancel_tick(void){s32 keys=pad_api[4](0);u8 *p=items_get_or_default(board_player_table,board_scene_state.index);if(p[8]==1){s32 t=board_scene_state.counter+1;s32 n=t&65535;board_scene_state.counter=t;if(n>=151)board_scene_state.counter=0;if(keys&8){board_player_set_cpu_control(p,0);board_scene_state.counter=0;board_scene_state.flag=0;}}}
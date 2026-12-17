typedef struct {u8 pad0[0x2c8];u8 state;u8 pad2c9[7];u8 id;u8 pad2d1[5];u16 item;u8 pad2d8[0x294];u8 text[0x6c];u8 mode;u8 pad5d9[0x2b];u8 flag;u8 pad605[0x43];} G7;
typedef struct {u8 pad[12];s16 state;u8 rest[98];} H7;
extern G7 extras_menu_state;
extern H7 game_runtime_flags;
extern s32 input_map_poll(void*,s32),extras_ending_get_scenario_id(u8,u8),extras_ending_get_launch_arg(u8,u8),extras_scroll_tick(void);
extern void extras_return_to_carousel(void);
void extras_ending_input_tick(void){
 s32 x;
 switch(extras_menu_state.state){
 case 0:
 switch(input_map_poll(extras_menu_state.text,0)){
 case -2:extras_return_to_carousel();break;
 case -1:extras_menu_state.state=1;break;
 default:if(extras_menu_state.flag)extras_menu_state.state=2;break;
 }break;
 case 1:
 extras_menu_state.mode=7;
 x=extras_ending_get_scenario_id(extras_menu_state.id,(u8)extras_menu_state.item);
 scenario_set_launch_parameters(x,0,extras_ending_get_launch_arg(extras_menu_state.id,(u8)extras_menu_state.item),0);
 extras_menu_state.state=0;
 game_runtime_flags.state=2;
 break;
 case 2:if(extras_scroll_tick())extras_menu_state.state=0;break;
 }
}
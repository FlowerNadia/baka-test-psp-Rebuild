typedef struct {u8 p0[0x174];u8 state;u8 p175[11];u16 selected;u16 index;u8 p184[0x118];u8 a,b,c,d,e;u8 p2a1;u16 f,g;u8 p2a6[0x2c6];u8 text[0x98];u8 flag;} S;
extern S extras_menu_state;
extern s32 input_map_poll(void*,s32),extras_scroll_tick(void),audio_channel0_transition_step_default(u16,s32,s32);
extern u16 get_track_slot_value(u8);
extern void audio_stop_channel(s32),extras_return_to_carousel(void),render_track_title_rows(void),anim_counter_load_preset(void*,s32,s32);
void extras_track_input_tick(void){
u16 id=0;
switch(extras_menu_state.state){
case 0:
switch(input_map_poll(extras_menu_state.text,0)){
case -2:
audio_stop_channel(0);extras_menu_state.selected=65535;extras_menu_state.a=0;extras_menu_state.b=0;extras_menu_state.c=0;extras_menu_state.d=1;extras_menu_state.e=0;extras_return_to_carousel();break;
case -1:
id=get_track_slot_value((u8)extras_menu_state.index);
if(extras_menu_state.selected==id){
anim_counter_load_preset((u8*)&extras_menu_state+0x288,10,0);
extras_menu_state.a=0;extras_menu_state.b=1;extras_menu_state.c=0;extras_menu_state.d=0;extras_menu_state.e=0;extras_menu_state.f=0;extras_menu_state.selected=65535;
}else{
if(extras_menu_state.selected>=10){extras_menu_state.a=1;extras_menu_state.b=0;extras_menu_state.c=0;extras_menu_state.d=0;extras_menu_state.e=0;}
extras_menu_state.f=0;extras_menu_state.g=0;extras_menu_state.selected=id;
}
render_track_title_rows();extras_menu_state.state=1;break;
default:if(extras_menu_state.flag)extras_menu_state.state=2;break;
}break;
case 1:if(audio_channel0_transition_step_default(extras_menu_state.selected,0,255))extras_menu_state.state=0;break;
case 2:if(extras_scroll_tick())extras_menu_state.state=0;break;
}
}
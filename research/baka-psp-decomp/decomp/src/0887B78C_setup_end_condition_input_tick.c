typedef struct {u8 p0; s8 mode,p2,flag;u8 p4[0x40];u8 sound;u8 p45[0x5c7];u8 state,sel2,sel1;s8 phase;u8 p610[0x28];u8 anim[1];} Obj;
typedef struct {u8 pad[0x10];u32(*input)(s32);} Input;
extern Input pad_api;extern Obj setup_scene_state;
void voice_play_group_for_character(u8,u8);void sound_play_rotating_effect(s32);void setup_decode_end_values(void);void setup_handle_digit_input(void*,s32,s32);void setup_reset_digit_arrows(void);void ui_counter_step_wrap_or_bounce(void*);
s32 setup_end_condition_input_tick(void){u32 keys=pad_api.input(0);
switch(setup_scene_state.state){
case 0:setup_scene_state.state=1;setup_scene_state.phase=0;voice_play_group_for_character(0x4b,setup_scene_state.sound);break;
case 1:
ui_counter_step_wrap_or_bounce(setup_scene_state.anim);
if(keys&0x2000){sound_play_rotating_effect(0);setup_reset_digit_arrows();setup_scene_state.state=2;setup_scene_state.phase=1;}
else if(keys&0x4000){sound_play_rotating_effect(1);setup_scene_state.mode=7;setup_scene_state.state=0;setup_scene_state.flag=1;}
else setup_handle_digit_input(&setup_scene_state.sel1,0,2);break;
case 2:
ui_counter_step_wrap_or_bounce(setup_scene_state.anim);
if(keys&0x2000){sound_play_rotating_effect(0);setup_reset_digit_arrows();setup_scene_state.state=3;setup_scene_state.phase=2;}
else if(keys&0x4000){sound_play_rotating_effect(1);setup_reset_digit_arrows();setup_scene_state.state=1;setup_scene_state.phase=0;}
else setup_handle_digit_input(&setup_scene_state.sel2,1,2);break;
case 3:setup_scene_state.state=4;break;
default:setup_scene_state.state=0;setup_decode_end_values();return 1;
}return 0;
}
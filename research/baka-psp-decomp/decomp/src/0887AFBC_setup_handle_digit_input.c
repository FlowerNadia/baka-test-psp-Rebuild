typedef struct {char pad[12];s32(*keys)(s32);s32(*other)(s32);s32(*repeat)(s32);} Input;
extern Input pad_api;
extern void sound_play_rotating_effect(s32),setup_step_digit_cursor(s32,s32,s32,s32),setup_adjust_end_value(s32,s32);
void setup_handle_digit_input(s32 arg0,s32 arg1,s32 arg2){
s32 mode=arg1&255; s32 flag=arg2&255; s32 keys,repeat;
keys=pad_api.keys(0);repeat=pad_api.repeat(0);
if(arg0 && mode<2){
if(repeat&16){if(keys&16){sound_play_rotating_effect(2);setup_adjust_end_value(mode,1);}}
else if(repeat&64){if(keys&64){sound_play_rotating_effect(2);setup_adjust_end_value(mode,-1);}}
else if(repeat&128){if(keys&128){sound_play_rotating_effect(2);setup_step_digit_cursor(arg0,1,flag,0);}}
else if((repeat&32)&&(keys&32)){sound_play_rotating_effect(2);setup_step_digit_cursor(arg0,-1,flag,0);}
}
}
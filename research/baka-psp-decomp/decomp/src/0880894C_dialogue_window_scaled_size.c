extern s32 msg_delayed_fade_in_step(void);extern void screen_effect_clear(void);
extern u8 scenario_session[];extern struct{u8 p[0x1f9];u8 flag;u8 p2[0xb6];s16 height;}dialogue_script_state;
extern struct{void* pad[3];f32(*scale)(u8);void*pad2[14];s32(*up)(void*,s32,s32);s32(*down)(void*,s32,s32);} D_0893C00C;
s32 msg_fade_in_or_bypass(s32 a){if((u8)a)return 1;if(msg_delayed_fade_in_step()==1)return 1;return 0;}
void dialogue_window_scaled_size(s16*a,s16*b){f32 t=D_0893C00C.scale(scenario_session[0x145]);*a=(u32)(t*480.f);*b=(s32)((f32)dialogue_script_state.height*t);}
s32 screen_effect_end_horizontal_echo_step(s32 a){if((u8)a==0){if(dialogue_script_state.flag==0){screen_effect_clear();return 1;}}else{dialogue_script_state.flag=0;screen_effect_clear();return 1;}return 0;}
s32 scenario_step_grid_intensity(s32 a){u8*p=(u8*)&dialogue_script_state+0x1da;if((u8)a){a=D_0893C00C.up(p,16,255);return a!=0;}else{a=D_0893C00C.down(p,16,0);return a!=0;}}
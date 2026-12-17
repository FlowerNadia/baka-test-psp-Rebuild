extern s32 msg_delayed_fade_in_step(void);extern void screen_effect_clear(void);
extern u8 dialogue_script_state[],scenario_session[];
extern struct{void* pad[3];f32(*scale)(u8);void*pad2[14];s32(*up)(void*,s32,s32);s32(*down)(void*,s32,s32);} D_0893C00C;
s32 msg_fade_in_or_bypass(s32 a){if((u8)a||msg_delayed_fade_in_step()==1)return 1;return 0;}
void dialogue_window_scaled_size(s16*a,s16*b){f32 t=D_0893C00C.scale(scenario_session[0x145]);*a=(u32)(t*480.f);*b=(s32)((f32)*(s16*)(dialogue_script_state+0x2b0)*t);}
s32 screen_effect_end_horizontal_echo_step(s32 a){if((u8)a==0){if(dialogue_script_state[0x1f9]==0){screen_effect_clear();return 1;}}else{dialogue_script_state[0x1f9]=0;screen_effect_clear();return 1;}return 0;}
s32 scenario_step_grid_intensity(s32 a){u8*p=dialogue_script_state+0x1da;if((u8)a){s32 r=D_0893C00C.up(p,16,255);return r!=0;}else{s32 r=D_0893C00C.down(p,16,0);return r!=0;}}
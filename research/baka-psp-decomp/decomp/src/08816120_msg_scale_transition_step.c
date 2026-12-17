extern void memset(void*,s32,s32);
extern void system_save_set_option_defaults(s32);
extern u8 system_save_live[],game_runtime_flags[];
extern s32 msg_check_read_skip(void),msg_is_fast_forward(void);
void system_save_reset_live(s32 a){u8 b=a;memset(system_save_live,0,0x1630);if(b)memset(game_runtime_flags,0,0x6C);system_save_set_option_defaults(1);}
s32 msg_select_transition_step(s32 a,s32 b){if(msg_check_read_skip()!=0)return b&255;if(b<a)a=b;if(msg_is_fast_forward()!=0)a=b;return a&255;}
s32 msg_scale_transition_step(s32 a,f32 f){s32 b=(s32)((f32)a*f);if(b>=257)b=256;if(msg_check_read_skip()!=0)return b&65535;if(msg_is_fast_forward()!=0)a=b;return a&65535;}
s32 msg_scaled_step(s32 a){s32 b;if(msg_check_read_skip()==0){if(a<257)goto slow;a=256;goto slow;}return 256;slow:b=256;if(msg_is_fast_forward()==0)b=a&65535;return b;}
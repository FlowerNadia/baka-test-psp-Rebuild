s32 u16_add_to_limit(u16*a,u16 b,s32 c){s32 lim=c&65535;*a+=b;if((s32)*a>=lim){*a=lim;return 1;}return 0;}
s32 u16_sub_to_limit(volatile u16*a,u16 b,s32 c){s32 step=b;s32 lim=c&65535;u16 v;*a-=step;v=*a;if(!lim){if((s32)v>=65535-step){*a=lim;return 1;}}else if((s32)lim>=(s32)v){*a=lim;return 1;}return 0;}
void nested_counter_reset(s8*,s32);
s32 nested_counter_tick(s8*a,u8 b,u8 c){s8 x=++a[0];if(c<x){s8 y;a[0]=0;y=++a[1];if(b<y){nested_counter_reset(a,a[2]);return 1;}}return 0;}
typedef struct {u8 pad[64];u16 a,b;} Input;extern Input game_runtime_flags;
u8 audio_channel0_transition_step_default(u16,s32,s32);u8 audio_channel1_transition_step(u16,s32);
u8 audio_transition_to_runtime_ids(u8 a){if(!audio_channel1_transition_step(game_runtime_flags.b,0))return 0;if(!audio_channel0_transition_step_default(game_runtime_flags.a,a,255))return 0;return 1;}

extern void sound_play_rotating_effect(s32),voice_play_dialogue_id(s32);
s32 script_play_sound_effect(u16 a){if(a<38)sound_play_rotating_effect(a);return 1;}
extern s32 script_valid_stat_index(s32),audio_channel1_transition_step(u16,u8);
typedef struct{u8 pad[0x12];u8 current;u8 pad2[0x7f1];s16 values[256];} Input;
extern Input scenario_session;
s32 script_stat_is_nonzero(s32 a){a&=65535;s32 n=a&0xfff&255;if(a&128){n=n&0xfff&255;if(script_valid_stat_index(n)&&n==scenario_session.current&&scenario_session.values[n])return 1;goto fail;}if(script_valid_stat_index(n)&&scenario_session.values[n])return 1;fail:return 0;}
typedef struct{u8 pad[0x4e];u16 mode;u8 pad2[0x12a];u16 value;u8 pad3[0xa];u8 selected,p187,active,p189,a,b;u8 pad4[0x90];u8 blocked;} State;
typedef struct{u8 pad[0x15f6];u8 enabled,pad1,mode;u8 pad2[7];u8 flags[256];} Other;
extern State dialogue_script_state;extern Other system_save_live;
s32 script_transition_track_b_step(u16 a,u8 b){u16 n=65535;if(a<1)n=a;if(audio_channel1_transition_step(n,b)){dialogue_script_state.value=n;return 1;}return 0;}
s32 msg_play_voice_if_enabled(s32 a){s32 n;u8 yes=1;dialogue_script_state.a=0;n=a&65535;dialogue_script_state.b=0;if(dialogue_script_state.mode!=2&&n<0xac3&&dialogue_script_state.selected<13&&system_save_live.enabled&&system_save_live.mode!=1&&(system_save_live.mode!=2||system_save_live.flags[dialogue_script_state.selected])&&!dialogue_script_state.blocked){voice_play_dialogue_id(n);dialogue_script_state.a=yes;dialogue_script_state.active=yes;dialogue_script_state.b=yes;}return yes;}
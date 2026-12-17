typedef struct{u8 pad[0xa0];u16 n;} In;extern In scenario_session;
typedef struct{u8 pad[0x178];u16 a,b,c,d;u8 skip[4];u16 f;u8 gap[2];u8 state,x,y,z;u16 value;u8 gap2[0xaf6];u16*data;} St;
extern St dialogue_script_state;extern u8 D_08930AF8[];
extern s32 audio_channel0_transition_step_default(u16,s32,s32),libc_memcmp(const void*,const void*,s32);
extern void voice_stop_channel3_cue(void),voice_stop_dialogue(void),dialogue_reset_noop(void),dialogue_init_noop(void);
s32 script_transition_track_a_step(u16 a){if(audio_channel0_transition_step_default(a,0,255)){dialogue_script_state.a=a;return 1;}return 0;}
s32 scenario_restore_track_a_step(void){if(scenario_session.n<10){if(!script_transition_track_a_step(scenario_session.n))return 0;}return 1;}
void dialogue_init_audio_state(void){u16 v;dialogue_script_state.a=65535;dialogue_script_state.b=65535;dialogue_script_state.c=65535;dialogue_script_state.d=65535;dialogue_script_state.f=65535;dialogue_script_state.state=2;dialogue_script_state.x=0;dialogue_script_state.y=0;dialogue_script_state.z=0;v=65535;if(libc_memcmp(D_08930AF8,dialogue_script_state.data,16))v=*dialogue_script_state.data;dialogue_script_state.value=v;}
void dialogue_reset_after_scenario(void){dialogue_script_state.c=65535;dialogue_script_state.d=65535;dialogue_script_state.f=65535;dialogue_script_state.state=2;dialogue_script_state.x=0;dialogue_script_state.y=0;dialogue_script_state.z=0;voice_stop_channel3_cue();voice_stop_dialogue();dialogue_reset_noop();dialogue_init_noop();}
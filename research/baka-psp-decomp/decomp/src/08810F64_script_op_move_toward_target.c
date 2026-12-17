typedef struct {u8 p[0x1a0];u8 state;u8 p1[15];u8 busy,flag;s16 current;} StateF64;
extern StateF64 dialogue_script_state;
extern void scenario_reset_wave(void),scenario_begin_wave(void);
extern s32 scenario_step_wave_position(s32,s32,s32);
s32 script_op_move_toward_target(u8 a,u8 b){if(dialogue_script_state.busy==0){if(dialogue_script_state.state==3){s32 direction=1;if(a<dialogue_script_state.current)direction=-1;return scenario_step_wave_position(a,direction,b);}}scenario_begin_wave();if(dialogue_script_state.state!=3){dialogue_script_state.busy=0;scenario_reset_wave();return 0;}dialogue_script_state.flag=0;return scenario_step_wave_position(a,1,b);}
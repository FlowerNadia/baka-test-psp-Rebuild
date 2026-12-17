typedef struct {u8 p0[0x19c];s16 a,b;u8 state;u8 p1[7];u8 x,y;s16 timer,value,target;u8 p2[0xac8];u16 saved;} State;
extern State dialogue_script_state;
typedef struct {u8 p0[0x64];u16 cur;u8 p1[0x3e];u16 flag;u8 p2[10];u16 end;} Global;
extern Global scenario_session;
extern s32 script_transition_track_b_step(u16,s32);
void script_slot1_reset(void){dialogue_script_state.saved=65535;dialogue_script_state.a=0;dialogue_script_state.b=0;dialogue_script_state.state=0;dialogue_script_state.x=0;dialogue_script_state.y=0;dialogue_script_state.timer=0;dialogue_script_state.value=0;dialogue_script_state.target=0;}
void script_init_slot1_slide(u16 x,u16 y,s16 z){s16 v;if(dialogue_script_state.state!=2)dialogue_script_state.saved=scenario_session.cur;dialogue_script_state.a=0;dialogue_script_state.b=0;dialogue_script_state.state=2;dialogue_script_state.x=x;dialogue_script_state.y=y;dialogue_script_state.timer=0;dialogue_script_state.target=z;if(x<2){v=480;if(z!=480)v=z;dialogue_script_state.value=v;return;}v=272;if(z!=272)v=z;dialogue_script_state.value=v;}
s32 script_op_slot1_wait_reset(u8 force){if(dialogue_script_state.state==2){if(force||dialogue_script_state.timer==0){script_slot1_reset();scenario_session.end=65535;return 1;}return 0;}return 1;}
s32 scenario_restore_track_b_step(void){s32 f=scenario_session.flag;if(f>=1||script_transition_track_b_step(f,0)!=0)return 1;return 0;}
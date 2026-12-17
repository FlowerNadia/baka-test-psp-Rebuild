typedef struct {u32 unused;u16 *pc;u8 pad[4];u8 active,padD,flag;u8 gap[0xc68-15];u16 wait;} Script3;
typedef struct {u8 pad[0x4c];s16 value[8];} Values3;
extern Script3 dialogue_script_state;extern Values3 scenario_session;
extern void group7_anim_configure(u16,s32,s32,s32);extern s32 group7_anim_play_step(s32);
void script_update_register(u16 a,u16 b){u16 mode; s16 n;if(a<8){mode=b&0xc000;n=b&0x3fff;if(n>10000)n=10000;if(mode==0)scenario_session.value[a]=n;else if(mode==0x8000)scenario_session.value[a]-=n;else if(mode==0x4000)scenario_session.value[a]+=n;if(scenario_session.value[a]>10000)scenario_session.value[a]=10000;if(scenario_session.value[a]<0)scenario_session.value[a]=0;}}
void script_register_command(void){dialogue_script_state.active=1;dialogue_script_state.flag=0;script_update_register(dialogue_script_state.pc[1],dialogue_script_state.pc[2]);dialogue_script_state.pc+=3;}
void script_op_media_start(void){dialogue_script_state.active=0;dialogue_script_state.flag=0;dialogue_script_state.wait=dialogue_script_state.pc[1];group7_anim_configure(dialogue_script_state.pc[1],0x2008,0,0);dialogue_script_state.pc+=2;}
void script_op_media_wait(void){dialogue_script_state.active=0;dialogue_script_state.flag=0;if(dialogue_script_state.wait<5){if(group7_anim_play_step(0)==1){dialogue_script_state.wait=0;dialogue_script_state.pc++;}}else dialogue_script_state.pc++;}
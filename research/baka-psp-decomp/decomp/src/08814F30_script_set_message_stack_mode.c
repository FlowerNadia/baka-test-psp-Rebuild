typedef struct{u16 op,value;} Command4;
typedef struct{u32 unk;Command4*pc;u8 pad8[4];u8 flagC,flagD,flagE;u8 padF[0xCA1];s32 objects[3];} ScriptState4;
typedef struct{u8 pad[0x144];u8 mode,a,b,c;u16 count;} ScriptMode4;
extern ScriptState4 dialogue_script_state;extern ScriptMode4 scenario_session;
extern void msg_fade_in_step(s32),dialogue_clear_page(s32,s32);
void script_set_message_stack_mode(void){s32 i;Command4 *p;
dialogue_script_state.flagC=0;dialogue_script_state.flagE=0;scenario_session.mode=dialogue_script_state.pc->value;scenario_session.count=0;
if(scenario_session.mode==1){for(i=0;i<3;i++)dialogue_clear_page(dialogue_script_state.objects[i],(i+5)&255);
scenario_session.c=0;scenario_session.b=2;scenario_session.a=0;msg_fade_in_step(255);p=dialogue_script_state.pc+1;
}else{if(scenario_session.mode==3){p=dialogue_script_state.pc+1;scenario_session.a=64;}else{p=dialogue_script_state.pc+1;scenario_session.mode=0;scenario_session.a=0;}}
dialogue_script_state.pc=p;}
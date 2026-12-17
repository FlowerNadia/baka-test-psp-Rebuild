typedef struct {s32 a;u16 *pc;s32 b;u8 state,d,flag;} Script;
extern Script dialogue_script_state;
void script_else(void){u16 *p;u32 id,term;dialogue_script_state.state=1;dialogue_script_state.flag=0;p=dialogue_script_state.pc+1;id=*p;dialogue_script_state.pc=p;term=0xffdb;for(++p;;++p){dialogue_script_state.pc=p;if(*p==term){if(p[1]==id)break;}}}